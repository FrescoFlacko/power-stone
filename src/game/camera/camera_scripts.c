/* @unit 0c0d9288-0c0dbe30 -extra=a=400 -macsave=1 */
/* Follow camera: moves a record toward its key, runs keyframe scripts, simple modes. */
typedef struct {
    float x, y, z;
} Vec3;
typedef struct {
    short
        frames; /* 0x00 frames this key lasts; -1 ends a script, -2 jumps (flags = target index), -3 stops */
    short
        flags; /* 0x02 0xF000 kind (0 orbit, 0x1000 point); 0x100 save / 0x200 restore the saved slot;
                                   0x30 blend the distance from the start of the key; 0x0F blend mode (1 = snap) */
    short
        select; /* 0x04 0x00F look-at source, 0x0F0 eye or yaw source, 0x100 pitch/elevation from the start,
                                   0xF00 end the key early once near the goal */
    short roll; /* 0x06 */
    union {
        struct { /* orbit key: around the look-at point */
            short pitch; /* 0x08 */
            short elev; /* 0x0A */
            short yaw; /* 0x0C */
            short dist; /* 0x0E -1: far enough to show both fighters */
            short dist_div; /* 0x10 */
            short look_div; /* 0x12 */
            short pitch_div; /* 0x14 */
            short elev_div; /* 0x16 */
            short yaw_div; /* 0x18 */
        } orbit;
        struct { /* point key: eye and look-at from offsets */
            short look[3]; /* 0x08 */
            short eye[3]; /* 0x0E */
            short look_div[3]; /* 0x14 */
            short eye_div[3]; /* 0x1A */
        } point;
        short arg[22];
    } u;
} CamKey;
enum {
    CAM_GOAL,
    CAM_CUR,
    CAM_START,
    CAM_SAVED
};
typedef struct {
    signed char index; /* 0x000 */
    char _001;
    signed char mode; /* 0x002 0..28 */
    signed char arg; /* 0x003 argument of the mode request */
    signed char step; /* 0x004 state of the mode handler */
    signed char key_step; /* 0x005 state of the keyframe script */
    signed char
        key_sub; /* 0x006 0 when a key starts (cam_compute_follow sets up its start slots) */
    signed char script; /* 0x007 */
    char _008[4];
    int counter; /* 0x00C */
    int key_frames; /* 0x010 frames left of the current key */
    signed char side; /* 0x014 1 when fighter 0 is right of fighter 1 on screen */
    char _015[3];
    float screen_w; /* 0x018 640 */
    float view_w; /* 0x01C 640 */
    float view_h; /* 0x020 480 */
    float center_x; /* 0x024 320 */
    float center_y; /* 0x028 240 */
    float matrix[16]; /* 0x02C view matrix */
    float inv_matrix[16]; /* 0x06C its inverse */
    unsigned char priority; /* 0x0AC of the running mode */
    char _0AD[3];
    Vec3 eye[4]; /* 0x0B0 */
    Vec3 look[4]; /* 0x0E0 */
    int yaw[4]; /* 0x110 0x10000 = 360 degrees */
    int roll[4]; /* 0x120 */
    float dist[4]; /* 0x130 eye to look-at */
    int pitch[4]; /* 0x140 */
    int elev[4]; /* 0x150 */
    char _160[0x10];
    float shake; /* 0x170 vertical offset this frame */
    int shake_amp; /* 0x174 */
    int shake_count; /* 0x178 frames left */
    int shake_kind; /* 0x17C 0 fading, 1 steady, 2 random, 99 off */
    int shake_rand; /* 0x180 range of the random amplitude */
    signed char target; /* 0x184 fighter slot the camera follows */
    char _185[3];
    Vec3 point_a; /* 0x188 */
    Vec3 point_b; /* 0x194 */
    Vec3 *target_a; /* 0x1A0 usually the target fighter's position */
    Vec3 *target_b; /* 0x1A4 usually the other fighter's position */
    CamKey key; /* 0x1A8 the record's own follow key */
    CamKey *key_ptr; /* 0x1DC current key of the script */
    Vec3 fighter_dir; /* 0x1E0 from the target fighter to the other, normalised */
    int heading; /* 0x1EC yaw & 0xFFFF, published for the controls */
    Vec3 heading_dir; /* 0x1F0 sin and cos of the heading (x, z) */
} CamRecord;
typedef struct {
    char matrix[0xB0];
} Joint;
typedef struct {
    Joint joint[20];
} JointSet;
typedef struct {
    signed char active;
    char p01[2];
    signed char slot; /* 0x0003 */
    signed char chara; /* 0x0004 */
    char p05[4];
    signed char ctrl; /* 0x0009 */
    char p0a[0x20 - 0xA];
    Vec3 pos; /* 0x0020 */
    int pitch; /* 0x002C */
    int yaw; /* 0x0030 */
    char p34[0x10B - 0x34];
    signed char hitstop; /* 0x010B */
    char p10c[0x2D4 - 0x10C];
    float ground_height; /* 0x02D4 */
    char p2d8[0x300 - 0x2D8];
    JointSet form[8]; /* 0x0300 */
    char p7100[0x71BA - 0x7100];
    signed char state_id; /* 0x71BA */
    char p71bb[0x71F1 - 0x71BB];
    signed char power_form; /* 0x71F1 */
    char p71f2[0x72D0 - 0x71F2];
} Fighter;
#define DEG(v) (int)((float)(v)*65536.0f / 360.0f)
#define SQ(v) ((v) * (v))
#define ABSD(a, b) (0.0f > (a) - (b) ? (b) - (a) : (a) - (b))
typedef struct {
    unsigned int bits; /* 0x00 */
    int f4;
    int kind; /* 0x08 4 for an arcade stick */
    char p0c[0x24 - 0xC];
} PadButtons;
typedef struct {
    signed char a[4], step, sub;
} CamStep;
/* the state bytes after the index: [3] step, [4] key_step, [5] key_sub */
typedef struct {
    signed char index, st[7];
} CamState;
#define CAM_ST(c) (((CamState *)(c))->st)
/* copies slot s of every tracked value to slot d */
#define CAM_COPY_SLOT(c, d, s)         \
    do {                               \
        (c)->eye[d] = (c)->eye[s];     \
        (c)->look[d] = (c)->look[s];   \
        (c)->yaw[d] = (c)->yaw[s];     \
        (c)->roll[d] = (c)->roll[s];   \
        (c)->dist[d] = (c)->dist[s];   \
        (c)->pitch[d] = (c)->pitch[s]; \
        (c)->elev[d] = (c)->elev[s];   \
    } while (0)
extern CamRecord g_cam_records[2];
extern Fighter g_players[2];
extern CamKey g_cam_key_default;
extern CamKey g_cam_key_mode28;
extern CamKey g_cam_key_mode16;
extern CamKey *g_cam_key_mode06[];
extern CamKey *g_cam_scripts_mode01[];
extern CamKey *g_cam_scripts_mode02[];
extern CamKey *g_cam_scripts_mode05[];
extern CamKey *g_cam_scripts_mode06[];
extern unsigned char g_cam_focus_player;
extern PadButtons g_pad_buttons[2];
extern int math_atan2_angle16(float x, float z);
extern float math_signed_sqrt(float v);
extern float math_sin_angle16(int a);
extern float math_cos_angle16(int a);
extern float math_tan_angle16(short a);
extern void thunk_math_mat_get_translate(Joint *joint, Vec3 *pos);
extern int cam_near_goal(CamRecord *c, int d);
extern void cam_force_mode(int mode, int target, int priority);
extern signed char cam_request_mode(int mode, int target, int priority);
typedef struct {
    char p0[8];
    unsigned short hold;
    char p0a[10];
} PadState;
extern PadState g_pad_state[4];
typedef struct {
    char p0[37];
    signed char stage;
} GameState;
extern GameState g_game_state;
typedef struct {
    short v[10][2];
} CamStageViews;
extern CamStageViews g_cam_stage_view;
extern CamKey g_cam_script_mode24;
extern signed char g_cam_debug_free_on[];
extern signed char g_cam_mode10_arg[];
extern Vec3 g_cam_debug_point_a, g_cam_debug_point_b;
extern signed char g_cam_special_args[][4][4];
extern CamKey g_cam_key_spin[], g_cam_key_mode17[], g_cam_key_debug_free[], g_cam_key_mode15;
extern float math_rand_float(void);
extern void math_vec3_normalize_fast(Vec3 *v);
extern void cam_reset_to_default(void);
extern signed char cam_request_mode_with_args(int mode, int priority, Vec3 *a, Vec3 *b);
extern CamKey *g_cam_scripts_mode07[];
extern CamKey *g_cam_scripts_mode18[];
extern CamKey *g_cam_scripts_mode03[];
extern CamKey *g_cam_scripts_mode04[];
extern CamKey *g_cam_scripts_mode10[];
extern CamKey *g_cam_scripts_mode23[];
extern CamKey *g_cam_scripts_mode25[];
extern CamKey g_cam_script_mode13[];
extern CamKey g_cam_script_mode14[];
extern CamKey g_cam_script_mode20[];
extern CamKey g_cam_script_mode17[];
extern CamKey g_cam_script_mode08[];
extern CamKey g_cam_script_mode21[];
extern CamKey g_cam_script_mode22[];
extern CamKey g_cam_script_mode26[];

/* moves the record one frame toward the goals of key k */
void cam_compute_follow(CamRecord *c, CamKey *k)
{
    Vec3 v;
    int b;
    Fighter *pl;
    float h2;
    float snap;
    int r6;
    float flat;
    float h;
    float z;
    int a;

    switch (c->key_sub) {
    case 0:
        c->key_sub++;
        c->eye[CAM_START] = c->eye[CAM_CUR];
        c->look[CAM_START] = c->look[CAM_CUR];
        c->yaw[CAM_START] = c->yaw[CAM_CUR];
        c->roll[CAM_START] = c->roll[CAM_CUR];
        c->dist[CAM_START] = c->dist[CAM_CUR];
        c->pitch[CAM_START] = c->pitch[CAM_CUR];
        c->elev[CAM_START] = c->elev[CAM_CUR];
    }
    switch (k->flags & 0xF000) {
    case 0x1000:
        switch (k->select & 15) {
        case 0:
        default:
            c->look[CAM_GOAL].x = (float)k->u.point.look[0];
            c->look[CAM_GOAL].y = (float)k->u.point.look[1];
            c->look[CAM_GOAL].z = (float)k->u.point.look[2];
            break;
        case 1:
            c->look[CAM_GOAL].x = c->target_a->x + (float)k->u.point.look[0];
            c->look[CAM_GOAL].y = c->target_a->y + (float)k->u.point.look[1];
            c->look[CAM_GOAL].z = c->target_a->z + (float)k->u.point.look[2];
            break;
        case 2:
            c->look[CAM_GOAL].x = c->target_b->x + (float)k->u.point.look[0];
            c->look[CAM_GOAL].y = c->target_b->y + (float)k->u.point.look[1];
            c->look[CAM_GOAL].z = c->target_b->z + (float)k->u.point.look[2];
            break;
        case 3: /* the original stores the y midpoint over x too and leaves +0xE4 as it was */
            c->look[CAM_GOAL].x = (c->target_a->x + c->target_b->x) / 2.0f;
            c->look[CAM_GOAL].x = (c->target_a->y + c->target_b->y) / 2.0f;
            c->look[CAM_GOAL].z = (c->target_a->z + c->target_b->z) / 2.0f;
            break;
        case 4:
            c->look[CAM_GOAL].x = c->look[CAM_CUR].x;
            c->look[CAM_GOAL].y = c->look[CAM_CUR].y;
            c->look[CAM_GOAL].z = c->look[CAM_CUR].z;
            break;
        }
        switch (k->select & 0xF0) {
        case 0:
        default:
            c->eye[CAM_GOAL].x = (float)k->u.point.eye[0];
            c->eye[CAM_GOAL].y = (float)k->u.point.eye[1];
            c->eye[CAM_GOAL].z = (float)k->u.point.eye[2];
            break;
        case 16:
            c->eye[CAM_GOAL].x = c->target_a->x + (float)k->u.point.eye[0];
            c->eye[CAM_GOAL].y = c->target_a->y + (float)k->u.point.eye[1];
            c->eye[CAM_GOAL].z = c->target_a->z + (float)k->u.point.eye[2];
            break;
        case 32:
            c->eye[CAM_GOAL].x = c->target_b->x + (float)k->u.point.eye[0];
            c->eye[CAM_GOAL].y = c->target_b->y + (float)k->u.point.eye[1];
            c->eye[CAM_GOAL].z = c->target_b->z + (float)k->u.point.eye[2];
            break;
        case 3:
            c->eye[CAM_GOAL].x = (c->target_a->x + c->target_b->x) / 2.0f;
            c->eye[CAM_GOAL].x = (c->target_a->y + c->target_b->y) / 2.0f;
            c->eye[CAM_GOAL].z = (c->target_a->z + c->target_b->z) / 2.0f;
            break;
        case 64:
            c->eye[CAM_GOAL].x = c->eye[CAM_CUR].x;
            c->eye[CAM_GOAL].y = c->eye[CAM_CUR].y;
            c->eye[CAM_GOAL].z = c->eye[CAM_CUR].z;
            break;
        }
        c->roll[CAM_GOAL] = DEG(k->roll);
        switch (k->flags & 15) {
        case 0:
            c->look[CAM_CUR].x +=
                (c->look[CAM_GOAL].x - c->look[CAM_CUR].x) / (float)k->u.point.look_div[0];
            c->look[CAM_CUR].y +=
                (c->look[CAM_GOAL].y - c->look[CAM_CUR].y) / (float)k->u.point.look_div[1];
            c->look[CAM_CUR].z +=
                (c->look[CAM_GOAL].z - c->look[CAM_CUR].z) / (float)k->u.point.look_div[2];
            c->eye[CAM_CUR].x +=
                (c->eye[CAM_GOAL].x - c->eye[CAM_CUR].x) / (float)k->u.point.eye_div[0];
            c->eye[CAM_CUR].y +=
                (c->eye[CAM_GOAL].y - c->eye[CAM_CUR].y) / (float)k->u.point.eye_div[1];
            c->eye[CAM_CUR].z +=
                (c->eye[CAM_GOAL].z - c->eye[CAM_CUR].z) / (float)k->u.point.eye_div[2];
            c->roll[CAM_CUR] += (short)(c->roll[CAM_GOAL] - c->roll[CAM_CUR]) / 10;
            break;
        case 1:
            c->look[CAM_CUR].x = c->look[CAM_GOAL].x;
            c->look[CAM_CUR].y = c->look[CAM_GOAL].y;
            c->look[CAM_CUR].z = c->look[CAM_GOAL].z;
            c->eye[CAM_CUR].x = c->eye[CAM_GOAL].x;
            c->eye[CAM_CUR].y = c->eye[CAM_GOAL].y;
            c->eye[CAM_CUR].z = c->eye[CAM_GOAL].z;
            c->roll[CAM_CUR] = c->roll[CAM_GOAL];
            break;
        case 2:
            c->look[CAM_CUR].x +=
                (c->look[CAM_GOAL].x - c->look[CAM_START].x) / (float)k->u.point.look_div[0];
            c->look[CAM_CUR].y +=
                (c->look[CAM_GOAL].y - c->look[CAM_START].y) / (float)k->u.point.look_div[1];
            c->look[CAM_CUR].z +=
                (c->look[CAM_GOAL].z - c->look[CAM_START].z) / (float)k->u.point.look_div[2];
            c->eye[CAM_CUR].x +=
                (c->eye[CAM_GOAL].x - c->eye[CAM_START].x) / (float)k->u.point.eye_div[0];
            c->eye[CAM_CUR].y +=
                (c->eye[CAM_GOAL].y - c->eye[CAM_START].y) / (float)k->u.point.eye_div[1];
            c->eye[CAM_CUR].z +=
                (c->eye[CAM_GOAL].z - c->eye[CAM_START].z) / (float)k->u.point.eye_div[2];
            c->roll[CAM_CUR] += (short)(c->roll[CAM_GOAL] - c->roll[CAM_START]) / k->frames;
            break;
        }
        v.x = c->eye[CAM_CUR].x - c->look[CAM_CUR].x;
        v.z = c->eye[CAM_CUR].z - c->look[CAM_CUR].z;
        if (v.z == 0.0f)
            v.z = 9.99999997e-07f;
        c->yaw[CAM_CUR] = math_atan2_angle16(v.x, v.z);
        c->yaw[CAM_CUR] = (unsigned short)c->yaw[CAM_CUR];
        c->dist[CAM_CUR] = math_signed_sqrt(SQ(c->look[CAM_CUR].x - c->eye[CAM_CUR].x) +
                                            SQ(c->look[CAM_CUR].y - c->eye[CAM_CUR].y) +
                                            SQ(c->look[CAM_CUR].z - c->eye[CAM_CUR].z));
        h = math_signed_sqrt(SQ(c->look[CAM_CUR].x - c->eye[CAM_CUR].x) +
                             SQ(c->look[CAM_CUR].z - c->eye[CAM_CUR].z));
        if (h == 0.0f) {
            h = 9.99999997e-07f;
        }
        c->pitch[CAM_CUR] = math_atan2_angle16(c->look[CAM_CUR].y, h);
        c->elev[CAM_CUR] = math_atan2_angle16(c->eye[CAM_CUR].y - c->look[CAM_CUR].y, h);
        break;
    case 0:
        c->pitch[CAM_GOAL] = DEG(k->u.orbit.pitch);
        c->elev[CAM_GOAL] = DEG(k->u.orbit.elev);
        c->yaw[CAM_GOAL] = DEG(k->u.orbit.yaw);
        v.x = c->target_b->x - c->target_a->x;
        v.z = c->target_b->z - c->target_a->z;
        v.y = ABSD(c->target_a->y, c->target_b->y) + 170.0f;
        if (k->u.orbit.dist == -1) {
            c->dist[CAM_GOAL] = math_signed_sqrt(SQ(v.x) + SQ(v.z));
            z = c->dist[CAM_GOAL] * 0.100000024f / 1500.0f + 0.899999976f;
            if (z > 1.0f)
                z = 1.0f;
            c->dist[CAM_GOAL] = c->dist[CAM_GOAL] / 2.0f * c->screen_w / (c->view_w / 2.0f * z);
            z = v.y / 2.0f * c->screen_w / (c->view_h / 2.0f * 0.799999952f);
            if (z > c->dist[CAM_GOAL])
                c->dist[CAM_GOAL] = z;
            if (600.0f > c->dist[CAM_GOAL])
                c->dist[CAM_GOAL] = 600.0f;
        } else {
            c->dist[CAM_GOAL] = (float)k->u.orbit.dist;
        }
        if (k->flags & 0x30) {
            if (ABSD(c->dist[CAM_GOAL], c->dist[CAM_CUR]) >
                ABSD(c->dist[CAM_GOAL], c->dist[CAM_CUR]) / (float)(k->u.orbit.dist_div + 1))
                c->dist[CAM_CUR] +=
                    (c->dist[CAM_GOAL] - c->dist[CAM_START]) / (float)(k->u.orbit.dist_div + 1);
            else
                c->dist[CAM_CUR] = c->dist[CAM_GOAL];
        } else if (!(c->dist[CAM_CUR] == c->dist[CAM_GOAL])) {
            if (ABSD(c->dist[CAM_GOAL], c->dist[CAM_CUR]) >
                ABSD(c->dist[CAM_GOAL], c->dist[CAM_CUR]) / (float)(k->u.orbit.dist_div + 1))
                c->dist[CAM_CUR] +=
                    (c->dist[CAM_GOAL] - c->dist[CAM_CUR]) / (float)(k->u.orbit.dist_div + 1);
            else
                c->dist[CAM_CUR] = c->dist[CAM_GOAL];
        }
        switch (k->select & 0xF0) {
        case 0:
            c->yaw[CAM_GOAL] = c->yaw[CAM_START] + c->yaw[CAM_GOAL];
            break;
        case 32:
            if (v.z == 0.0f)
                v.z = 9.99999997e-07f;
            c->yaw[CAM_GOAL] += math_atan2_angle16(v.x, v.z);
            break;
        case 48:
            if (v.z == 0.0f)
                v.z = 9.99999997e-07f;
            b = a = math_atan2_angle16(v.x, v.z);
            b = c->yaw[CAM_CUR] - b;
            b = (unsigned short)b;
            if (b > 0x8000) {
                c->yaw[CAM_GOAL] = 0x10000 - c->yaw[CAM_GOAL];
            }
            c->yaw[CAM_GOAL] += a;
            break;
        case 144:
            if (v.z == 0.0f)
                v.z = 9.99999997e-07f;
            a = math_atan2_angle16(v.x, v.z);
            r6 = (unsigned short)(a - c->yaw[CAM_CUR] + 0x4000);
            if (r6 < 0x4000 || r6 > 0xC000) {
                r6 = a + 0x4000;
            } else {
                r6 = a + 0xC000;
            }
            c->yaw[CAM_GOAL] += r6;
            break;
        case 64:
            switch (k->select & 15) {
            case 1:
            case 4:
                c->yaw[CAM_GOAL] = (pl = &g_players[1 - c->target])->yaw + c->yaw[CAM_GOAL];
                break;
            default:
                c->yaw[CAM_GOAL] = g_players[c->target].yaw + c->yaw[CAM_GOAL];
                break;
            }
            break;
        case 16:
            break;
        }
        if (c->yaw[CAM_GOAL] - c->yaw[CAM_CUR] > 0x8000)
            c->yaw[CAM_GOAL] -= 0x10000;
        if (c->yaw[CAM_GOAL] - c->yaw[CAM_CUR] < -32768)
            c->yaw[CAM_GOAL] += 0x10000;
        if (k->flags & 16)
            c->yaw[CAM_CUR] += (short)(c->yaw[CAM_GOAL] - c->yaw[CAM_START]) / k->u.orbit.yaw_div;
        else
            c->yaw[CAM_CUR] += (short)(c->yaw[CAM_GOAL] - c->yaw[CAM_CUR]) / k->u.orbit.yaw_div;
        c->yaw[CAM_CUR] = (unsigned short)c->yaw[CAM_CUR];
        switch (k->select & 0xF00) {
        case 0x100:
            flat = c->dist[CAM_CUR] * math_cos_angle16(c->elev[CAM_CUR]);
            break;
        default:
            if (k->flags & 15) {
                flat = c->dist[CAM_GOAL] * math_cos_angle16(c->elev[CAM_GOAL]);
            } else {
                c->elev[CAM_CUR] +=
                    (short)(c->elev[CAM_GOAL] - c->elev[CAM_CUR]) / k->u.orbit.elev_div;
                flat = c->dist[CAM_CUR] * math_cos_angle16(c->elev[CAM_CUR]);
            }
            break;
        }
        switch (k->select & 15) {
        case 0:
            c->look[CAM_GOAL].x = c->target_a->x;
            c->look[CAM_GOAL].y = c->target_a->y;
            c->look[CAM_GOAL].z = c->target_a->z;
            c->look[CAM_GOAL].y += (float)k->u.orbit.pitch;
            break;
        case 1:;
            c->look[CAM_GOAL].x = c->target_b->x;
            c->look[CAM_GOAL].y = c->target_b->y;
            c->look[CAM_GOAL].z = c->target_b->z;
            c->look[CAM_GOAL].y += (float)k->u.orbit.pitch;
            break;
        case 2:
            c->look[CAM_GOAL].x = (c->target_a->x + c->target_b->x) / 2.0f;
            c->look[CAM_GOAL].y = (c->target_a->y + c->target_b->y) / 2.0f;
            c->look[CAM_GOAL].z = (c->target_a->z + c->target_b->z) / 2.0f;
            c->look[CAM_GOAL].y += (float)k->u.orbit.pitch;
            break;
        case 3:
            c->look[CAM_GOAL].x = c->target_a->x;
            c->look[CAM_GOAL].z = c->target_a->z;
            if (k->flags & 15) {
                c->look[CAM_GOAL].y = flat * math_tan_angle16(c->pitch[CAM_GOAL]);
            } else {
                c->pitch[CAM_CUR] +=
                    (short)(c->pitch[CAM_GOAL] - c->pitch[CAM_CUR]) / k->u.orbit.pitch_div;
                c->look[CAM_GOAL].y = flat * math_tan_angle16(c->pitch[CAM_CUR]);
            }
            break;
        case 4:
            c->look[CAM_GOAL].x = c->target_b->x;
            c->look[CAM_GOAL].z = c->target_b->z;
            if (k->flags & 15) {
                c->look[CAM_GOAL].y = flat * math_tan_angle16(c->pitch[CAM_GOAL]);
            } else {
                c->pitch[CAM_CUR] +=
                    (short)(c->pitch[CAM_GOAL] - c->pitch[CAM_CUR]) / k->u.orbit.pitch_div;
                c->look[CAM_GOAL].y = flat * math_tan_angle16(c->pitch[CAM_CUR]);
            }
            break;
        case 5:
            c->look[CAM_GOAL].x = (c->target_a->x + c->target_b->x) / 2.0f;
            c->look[CAM_GOAL].z = (c->target_a->z + c->target_b->z) / 2.0f;
            if (k->flags & 15) {
                c->look[CAM_GOAL].y = flat * math_tan_angle16(c->pitch[CAM_GOAL]);
            } else {
                c->pitch[CAM_CUR] +=
                    (short)(c->pitch[CAM_GOAL] - c->pitch[CAM_CUR]) / k->u.orbit.pitch_div;
                c->look[CAM_GOAL].y = flat * math_tan_angle16(c->pitch[CAM_CUR]);
            }
            break;
        case 7:
            thunk_math_mat_get_translate(
                &(pl = &g_players[c->target])->form[pl->power_form].joint[k->u.orbit.pitch],
                &c->look[CAM_GOAL]);
            break;
        case 8:
            thunk_math_mat_get_translate(
                &(pl = &g_players[1 - c->target])->form[pl->power_form].joint[k->u.orbit.pitch],
                &c->look[CAM_GOAL]);
            break;
        case 6:
            c->look[CAM_GOAL] = c->look[CAM_CUR];
            break;
        }
        c->look[CAM_CUR].x += (float)((short)(int)(c->look[CAM_GOAL].x - c->look[CAM_CUR].x) /
                                      (k->u.orbit.look_div + 1));
        c->look[CAM_CUR].y += (float)((short)(int)(c->look[CAM_GOAL].y - c->look[CAM_CUR].y) /
                                      (k->u.orbit.look_div + 1));
        c->look[CAM_CUR].z += (float)((short)(int)(c->look[CAM_GOAL].z - c->look[CAM_CUR].z) /
                                      (k->u.orbit.look_div + 1));
        c->look[CAM_CUR] = c->look[CAM_GOAL];
        c->eye[CAM_CUR].x = c->look[CAM_CUR].x + flat * math_sin_angle16(c->yaw[CAM_CUR]);
        c->eye[CAM_CUR].z = c->look[CAM_CUR].z + flat * math_cos_angle16(c->yaw[CAM_CUR]);
        c->eye[CAM_CUR].y =
            c->look[CAM_CUR].y + math_sin_angle16(c->elev[CAM_CUR]) * c->dist[CAM_CUR];
        c->roll[CAM_GOAL] = DEG(k->roll);
        if (k->flags & 32)
            c->roll[CAM_CUR] += (short)(c->roll[CAM_GOAL] - c->roll[CAM_START]) / k->frames;
        else
            c->roll[CAM_CUR] += (short)(c->roll[CAM_GOAL] - c->roll[CAM_CUR]) / 10;
        if (k->flags & 1) {
            c->yaw[CAM_CUR] = c->yaw[CAM_GOAL];
            c->elev[CAM_CUR] = c->elev[CAM_GOAL];
            c->dist[CAM_CUR] = c->dist[CAM_GOAL];
            snap = c->dist[CAM_CUR] * math_cos_angle16(c->elev[CAM_CUR]);
            c->look[CAM_CUR] = c->look[CAM_GOAL];
            c->roll[CAM_CUR] = c->roll[CAM_GOAL];
            c->eye[CAM_CUR].x = c->look[CAM_CUR].x + snap * math_sin_angle16(c->yaw[CAM_CUR]);
            c->eye[CAM_CUR].z = c->look[CAM_CUR].z + snap * math_cos_angle16(c->yaw[CAM_CUR]);
            c->eye[CAM_CUR].y =
                c->look[CAM_CUR].y + c->dist[CAM_CUR] * math_sin_angle16(c->elev[CAM_CUR]);
        }
        break;
    }
}

/* runs a keyframe script: returns 1 on the frame a -2 key jumped, 2 once the script ended (the default camera comes back),
   3 after a -3 key (the script holds its last key) */
int cam_step_keyframe_script(CamRecord *c, CamKey *script)
{
    int jumped = 0;

    switch (c->key_step) {
    case 0:
        c->key_step++;
        c->key_sub = 0;
        c->key_ptr = script;
        c->key_frames = c->key_ptr->frames;

    case 1:
        cam_compute_follow(c, c->key_ptr);
        if (--c->key_frames == 0 ||
            ((c->key_ptr->select & 0xF00) != 0 && cam_near_goal(c, 5) != 0)) {
        } else {
            break;
        }
        if (c->key_ptr->flags & 0x100)
            CAM_COPY_SLOT(c, CAM_SAVED, CAM_CUR);
        else if (c->key_ptr->flags & 0x200)
            CAM_COPY_SLOT(c, CAM_CUR, CAM_SAVED);
        c->key_ptr = c->key_ptr + 1;
        c->key_sub = 0;
        switch (c->key_ptr->frames) {
        case -1:
            c->key_step++;
            return 0;
            break;
        case -2:
            c->key_ptr = script + c->key_ptr->flags;
            jumped = 1;
            break;
        case -3:
            c->key_step += 2;
        }
        c->key_frames = c->key_ptr->frames;
        c->eye[CAM_START] = c->eye[CAM_CUR];
        c->look[CAM_START] = c->look[CAM_CUR];
        c->yaw[CAM_START] = c->yaw[CAM_CUR];
        c->roll[CAM_START] = c->roll[CAM_CUR];
        c->dist[CAM_START] = c->dist[CAM_CUR];
        c->pitch[CAM_START] = c->pitch[CAM_CUR];
        c->elev[CAM_START] = c->elev[CAM_CUR];
        break;
    case 2:
        cam_force_mode(0, 0, 64);
        jumped = 2;
        break;
    case 3:
        jumped = 3;
    default:
        break;
    }
end:
    return jumped;
}

void cam_mode_default(CamRecord *c)
{
    cam_compute_follow(c, &g_cam_key_default);
}

void cam_mode_28(CamRecord *c)
{
    cam_compute_follow(c, &g_cam_key_mode28);
}

/* a slow turn round the target */
void cam_mode_16(CamRecord *c)
{
    signed char *p;

    switch (c->step) {
    case 0:
        c->step++;
        p = (signed char *)c + 1;
        p[5] = 0;
        p[4] = 0;
        c->key = g_cam_key_mode16;

    case 1:
        if (++c->key.u.orbit.yaw > 360)
            c->key.u.orbit.yaw = 0;
        break;
    }
    cam_compute_follow(c, &c->key);
}

void cam_request_mode_01(char script)
{
    if (cam_request_mode(1, 0, 0x80))
        g_cam_records[0].script = script;
}

void cam_mode_01(CamRecord *c)
{
    signed char *p;

    switch (c->step) {
    case 0:
        c->step++;
        p = (signed char *)c + 1;
        p[4] = p[5] = 0;

    case 1:
        cam_step_keyframe_script(c, g_cam_scripts_mode01[c->script]);
        break;
    }
}

void cam_request_mode_02(char arg)
{
    if (cam_request_mode(2, 0, 0x80))
        g_cam_records[0].step = arg;
}

void cam_mode_02(CamRecord *c)
{
    cam_step_keyframe_script(c, g_cam_scripts_mode02[c->step]);
}

void cam_request_mode_05(char arg, int target)
{
    if (cam_request_mode(5, target, 0x80))
        g_cam_records[0].step = arg;
}

void cam_mode_05(CamRecord *c)
{
    cam_step_keyframe_script(c, g_cam_scripts_mode05[c->step]);
}

void cam_request_mode_06(char arg, int target)
{
    if (cam_request_mode(6, target, 0x80))
        g_cam_records[0].step = arg;
}

/* the pad of the target fighter's slot is an arcade stick */
int cam_is_target_pad_kind4(CamRecord *c)
{
    switch (g_cam_focus_player) {
    case 1:
    case 2:
        if (c->target == g_cam_focus_player - 1) {
            if (g_pad_buttons[g_cam_focus_player - 1].kind == 4)
                return 1;
        }
        break;
    case 3:
        if (g_pad_buttons[c->target].kind == 4)
            return 1;
        break;
    case 0:
    default:
        break;
    }
    return 0;
}

/* mode 6: a script, then the player turns and zooms the camera with the pad */
void cam_mode_06(CamRecord *c)
{
    float ang;

    switch (c->arg) {
    case 0:
        cam_step_keyframe_script(c, g_cam_scripts_mode06[c->step]);
        if (!cam_is_target_pad_kind4(c))
            break;
        c->arg++;
        c->key = *g_cam_key_mode06[0];
        c->key.u.orbit.elev = (float)c->elev[CAM_CUR] * 360.0f / 65536.0f;
        ang = c->yaw[CAM_CUR] - g_players[c->target].yaw;
        if (ang > 32768.0f)
            ang = ang + -65536.0f;
        c->key.u.orbit.yaw = ang * 360.0f / 65536.0f;
        c->key.u.orbit.dist = c->dist[CAM_CUR];
        break;
    case 1:
        if (g_pad_buttons[c->target].bits & 0x40) {
            if (c->key.u.orbit.yaw < 30)
                c->key.u.orbit.yaw = c->key.u.orbit.yaw + c->key.u.orbit.pitch_div;
        } else if (g_pad_buttons[c->target].bits & 0x80) {
            if (c->key.u.orbit.yaw > -30)
                c->key.u.orbit.yaw = c->key.u.orbit.yaw - c->key.u.orbit.pitch_div;
        }
        if (g_pad_buttons[c->target].bits & 0x10) {
            if (c->key.u.orbit.elev < g_cam_key_mode06[0]->u.orbit.elev + 60)
                c->key.u.orbit.elev = c->key.u.orbit.elev + c->key.u.orbit.elev_div;
        } else if (g_pad_buttons[c->target].bits & 0x20) {
            if (c->key.u.orbit.elev > g_cam_key_mode06[0]->u.orbit.elev - 30)
                c->key.u.orbit.elev = c->key.u.orbit.elev - c->key.u.orbit.elev_div;
        }
        if (g_pad_buttons[c->target].bits & 0x604) {
            if (c->key.u.orbit.dist > g_cam_key_mode06[0]->u.orbit.look_div) {
                short *dist = &c->key.u.orbit.dist;
                *dist -= dist[1];
            }
        } else {
            if (c->key.u.orbit.dist < g_cam_key_mode06[0]->u.orbit.dist) {
                short *dist = &c->key.u.orbit.dist;
                *dist += dist[1];
            }
        }
        cam_compute_follow(c, &c->key);
        break;
    }
}

void cam_request_mode_07(char arg, int target)
{
    if (cam_request_mode(7, target, 0x80))
        g_cam_records[0].step = arg;
}

void cam_mode_07(CamRecord *c)
{
    cam_step_keyframe_script(c, g_cam_scripts_mode07[c->step]);
}

void cam_mode_13(CamRecord *c)
{
    cam_step_keyframe_script(c, g_cam_script_mode13);
}

void cam_request_mode_18(char arg, int target)
{
    if (cam_request_mode(18, target, 0x80))
        g_cam_records[0].step = arg;
}

void cam_mode_18(CamRecord *c)
{
    cam_step_keyframe_script(c, g_cam_scripts_mode18[c->step]);
}

void cam_update_orbit_spin(CamRecord *c)
{
    signed char *p;

    switch (c->step) {
    case 0:
        c->step++;
        p = (signed char *)c + 1;
        p[4] = p[5] = 0;
        c->key = g_cam_key_spin[0];
    case 1:
        if ((c->key.u.orbit.yaw = c->key.u.orbit.yaw + 1) > 360)
            c->key.u.orbit.yaw = 0;
        if (c->key.u.orbit.dist > 256)
            c->key.u.orbit.dist--;
        if (c->key.u.orbit.elev > -5)
            c->key.u.orbit.elev--;
        break;
    }
    cam_compute_follow(c, &c->key);
}

void cam_force_mode_14(char target, char a, char b)
{
    g_cam_records[0].arg = a;
    g_cam_records[0].step = b;
    cam_force_mode(14, target, 64);
}

void cam_mode_14(CamRecord *c)
{
    cam_step_keyframe_script(c, g_cam_script_mode14);
}

void cam_request_mode_19(Fighter *f, char variant)
{
    register CamRecord *c = g_cam_records;

    if (c->priority > 96)
        return;
    c->priority = 96;
    c->mode = 19;
    c->step = 0;
    c->key_step = 0;
    c->key_sub = 0;
    c->target = f->slot;
    c->target_a = &g_players[f->slot].pos;
    c->target_b = &g_players[f->slot == 0].pos;
    c->arg = g_cam_special_args[f->chara][variant][(unsigned int)(math_rand_float() * 255.0f) % 4];
}

void cam_request_mode_20(Fighter *f)
{

    if (g_cam_records[0].priority <= 0x60) {
        g_cam_records[0].priority = 0x60;
        g_cam_records[0].mode = 20;
        g_cam_records[0].step = 0;
        g_cam_records[0].key_step = 0;
        g_cam_records[0].key_sub = 0;
        g_cam_records[0].target = f->slot;
        g_cam_records[0].target_a = &g_players[f->slot].pos;
        g_cam_records[0].target_b = &g_players[f->slot == 0].pos;
    }
}

void cam_mode_20(CamRecord *c)
{
    cam_step_keyframe_script(c, g_cam_script_mode20);
    if (g_players[0].ctrl != 2 && g_players[1].ctrl != 2)
        cam_force_mode(0, 0, 0x40);
}

int cam_request_mode_03(char arg, int target)
{
    if (cam_request_mode(3, target, 0x60)) {
        g_cam_records[0].step = arg;
        return 1;
    }
    return 0;
}

void cam_mode_03(CamRecord *c)
{
    if (g_players[c->target].ctrl == 1) {
        cam_force_mode(0, 0, 0x40);
        return;
    }
    cam_step_keyframe_script(c, g_cam_scripts_mode03[c->step]);
}

int cam_request_mode_04_step(char arg, Vec3 *a, Vec3 *b)
{
    if (cam_request_mode_with_args(96, 4, a, b)) {
        g_cam_records[0].step = arg;
        return 1;
    }
    return 0;
}

int cam_request_mode_04(char arg, int target)
{
    if (cam_request_mode(4, target, 0x60)) {
        g_cam_records[0].step = arg;
        return 1;
    }
    return 0;
}

void cam_mode_04(CamRecord *c)
{
    cam_step_keyframe_script(c, g_cam_scripts_mode04[c->step]);
}

void cam_request_mode_17(Fighter *f)
{
    g_cam_records[0].key = g_cam_key_mode17[0];
    g_cam_records[0].key.frames = f->hitstop;
    cam_request_mode(17, f->slot, 80);
}

void cam_mode_17(CamRecord *c)
{
    signed char *p;

    switch (c->step) {
    case 0:
        if (--c->key.frames == 0) {
            c->step++;
            p = (signed char *)c + 1;
            p[4] = p[5] = 0;
        }
        cam_compute_follow(c, &c->key);
        return;
    case 1:
        cam_step_keyframe_script(c, g_cam_script_mode17);
        return;
    }
}

void cam_enter_debug_free(void)
{
    CamRecord *c = g_cam_records;
    signed char *p;

    c->mode = 27;
    p = (signed char *)c + 1;
    p[2] = p[3] = p[4] = p[5] = 0;
    c->priority = 0xFF;
    g_cam_debug_point_a.x = 0.0f;
    g_cam_debug_point_a.y = 0.0f;
    g_cam_debug_point_a.z = 0.0f;
    c->target = 0;
    c->target_a = &g_cam_debug_point_a;
    c->target_b = &g_cam_debug_point_b;
}

void cam_update_debug_free(void)
{
    CamRecord *c = g_cam_records;

    if (g_cam_debug_free_on[0]) {
        if (c->mode != 27)
            cam_enter_debug_free();
    } else if (c->mode == 27) {
        cam_force_mode(0, 0, 64);
    }
}

void cam_mode_27_debug_free(CamRecord *c)
{
    Vec3 d;
    short *q;

    switch (c->step) {
    case 0:
        c->step++;
        c->key = g_cam_key_debug_free[0];
    case 1:
        if (g_pad_state[3].hold & 0x400) {
            d.x = c->look[CAM_CUR].x - c->eye[CAM_CUR].x;
            d.y = c->look[CAM_CUR].y - c->eye[CAM_CUR].y;
            d.z = c->look[CAM_CUR].z - c->eye[CAM_CUR].z;
            if (d.x == 0.0f && d.z == 0.0f) {
                d.x = d.z = 0.0001f;
            }
            math_vec3_normalize_fast(&d);
            if (g_pad_state[3].hold & 0x40) {
                g_cam_debug_point_a.x += d.z * 10.0f;
                g_cam_debug_point_a.z += -(d.x * 10.0f);
            } else if (g_pad_state[3].hold & 0x80) {
                g_cam_debug_point_a.x -= d.z * 10.0f;
                g_cam_debug_point_a.z -= -(d.x * 10.0f);
            }
            if (g_pad_state[3].hold & 0x10) {
                g_cam_debug_point_a.y += 10.0f;
            } else if (g_pad_state[3].hold & 0x20) {
                g_cam_debug_point_a.y -= 10.0f;
            }
            if (g_pad_state[3].hold & 4) {
                g_cam_debug_point_a.x += d.x * 10.0f;
                g_cam_debug_point_a.y += d.y * 10.0f;
                g_cam_debug_point_a.z += d.z * 10.0f;
            } else if (g_pad_state[3].hold & 2) {
                g_cam_debug_point_a.x -= d.x * 10.0f;
                g_cam_debug_point_a.y -= d.y * 10.0f;
                g_cam_debug_point_a.z -= d.z * 10.0f;
            }
        } else {
            if (g_pad_state[3].hold & 0x40) {
                c->key.u.orbit.yaw += 4;
            } else if (g_pad_state[3].hold & 0x80) {
                c->key.u.orbit.yaw -= 4;
            }
            if (c->key.u.orbit.yaw < 0) {
                q = &c->key.u.arg[2];
                *q += 360;
            }
            if (c->key.u.orbit.yaw > 360) {
                q = &c->key.u.arg[2];
                *q += -360;
            }
            if (g_pad_state[3].hold & 0x10) {
                c->key.u.orbit.elev += 4;
            } else if (g_pad_state[3].hold & 0x20) {
                c->key.u.orbit.elev -= 4;
            }
            if (c->key.u.orbit.elev < 0) {
                q = &c->key.u.arg[1];
                *q += 360;
            }
            if (c->key.u.orbit.elev > 360) {
                q = &c->key.u.arg[1];
                *q = -360 + *q;
            }
            if (g_pad_state[3].hold & 4) {
                c->key.u.orbit.dist -= 20;
                if (c->key.u.orbit.dist < 1) {
                    c->key.u.orbit.dist = 1;
                }
            } else if (g_pad_state[3].hold & 2) {
                c->key.u.orbit.dist += 20;
            }
        }
        cam_compute_follow(c, &c->key);
        break;
    case 2:
        break;
    }
}

void cam_mode_15(CamRecord *c)
{
    switch (c->step) {
    case 0:
        c->step++;
        c->key = g_cam_key_mode15;
    case 1:
        if (++c->key.u.orbit.yaw > 360)
            c->key.u.orbit.yaw = 0;
        if (c->key.u.orbit.dist > 256)
            c->key.u.orbit.dist--;
        if (c->key.u.orbit.elev > -5)
            c->key.u.orbit.elev--;
        break;
    }
    cam_compute_follow(c, &c->key);
}

void cam_mode_08_09(CamRecord *c)
{
    cam_step_keyframe_script(c, g_cam_script_mode08);
}

void cam_force_mode_10(char arg, int target)
{
    cam_force_mode(10, target, 0x80);
    g_cam_records[0].step = arg;
}

void cam_mode_10(CamRecord *c)
{
    if (g_cam_mode10_arg[0] != c->step)
        cam_force_mode_10(g_cam_mode10_arg[0], c->target);
    cam_step_keyframe_script(c, g_cam_scripts_mode10[c->step]);
}

void cam_mode_21(CamRecord *c)
{
    if (g_players[c->target].state_id != 23) {
        cam_reset_to_default();
        return;
    }
    cam_step_keyframe_script(c, g_cam_script_mode21);
}

void cam_mode_22(CamRecord *c)
{
    Fighter *f;

    switch (c->step) {
    case 0:
        c->step++;
        c->counter = 0;
    case 1:
        f = &g_players[c->target];
        if (f->state_id == 15 || f->ctrl == 0) {
            cam_force_mode(0, 0, 64);
        } else {
            cam_step_keyframe_script(c, g_cam_script_mode22);
        }
        break;
    }
}

void cam_force_mode_23(char arg)
{
    cam_force_mode(23, 0, 0x40);
    g_cam_records[0].step = arg;
}

void cam_mode_23(CamRecord *c)
{
    cam_step_keyframe_script(c, g_cam_scripts_mode23[c->step]);
}

void cam_mode_24_stage_select(CamRecord *c)
{
    CamStageViews views;
    short(*v)[2] = (short(*)[2]) & views;

    views = g_cam_stage_view;
    switch (c->step) {
    case 0:
        c->step++;
        g_cam_script_mode24.u.point.look[0] = g_cam_script_mode24.u.point.eye[0] =
            v[g_game_state.stage][0];
        g_cam_script_mode24.u.point.look[2] = g_cam_script_mode24.u.point.eye[2] =
            v[g_game_state.stage][1];
    case 1:
        cam_step_keyframe_script(c, &g_cam_script_mode24);
        break;
    }
}

void cam_mode_25(CamRecord *c)
{
    cam_step_keyframe_script(c, g_cam_scripts_mode25[c->step]);
    if (g_players[0].ctrl == 1 && g_players[1].ctrl == 1)
        cam_force_mode(0, 0, 0x40);
}

void cam_mode_26(CamRecord *c)
{
    cam_step_keyframe_script(c, g_cam_script_mode26);
}

extern struct {
    signed char v;
} g_stage_id;
extern int *g_cam_yaw_limits[];
extern int g_cam_stray_frames;
extern int g_cam_chara_radius[];
extern CamKey g_cam_key_v1;
extern CamKey g_cam_key_v3;
extern float math_vec2_cos_between(float ax, float az, float bx, float bz);
extern void cam_publish_heading(CamRecord *c);


void cam_mode_00_variant0(CamRecord *c)
{
    Vec3 v;
    Vec3 w;
    Vec3 a;
    Vec3 b;
    signed char cnt[1];
    int *lim;
    float ground;
    float sx;
    float d;
    float f1;
    float f2;
    float k;
    int g;

    lim = g_cam_yaw_limits[g_stage_id.v];
    switch (CAM_ST(c)[3]) {
    case 0:
        CAM_ST(c)[3]++;
        CAM_ST(c)[4] = CAM_ST(c)[5] = 0;
        v.x = g_players[1].pos.x - g_players[0].pos.x;
        v.z = g_players[1].pos.z - g_players[0].pos.z;
        v.y = ABSD(g_players[0].pos.y, g_players[1].pos.y) + 170.0f;
        v.x = (g_players[1].pos.x + g_players[0].pos.x) / 2.0f;
        v.y = 0.0f;
        v.z = (g_players[1].pos.z + g_players[0].pos.z) / 2.0f;
        if (v.z == 0.0f)
            v.z = 9.99999997e-07f;
        c->yaw[0] = math_atan2_angle16(v.x, v.z);
        c->yaw[0] &= 0xFFFF;
        for (cnt[0] = 0; cnt[0] < 5; cnt[0]++) {
            if (c->yaw[0] >= *lim) {
                lim++;
                c->yaw[0] = *lim;
                break;
            } else
                lim += 2;
        }
        c->yaw[2] = 0;
        g_cam_stray_frames = 0;
    case 1:
        c->yaw[1] &= 0xFFFF;
        g = c->yaw[0] - c->yaw[1];
        g &= 0xFFFF;
        if (g > 0x8000)
            g -= 0x10000;
        else if (g < -0x8000)
            g += 0x10000;
        c->yaw[1] += g / 10;
        c->yaw[1] &= 0xFFFF;
        v.x = g_players[1].pos.x - g_players[0].pos.x;
        v.z = g_players[1].pos.z - g_players[0].pos.z;
        v.y = ABSD(g_players[0].pos.y, g_players[1].pos.y) + 170.0f;
        c->dist[0] = math_signed_sqrt(v.x * v.x + v.z * v.z);
        c->dist[0] += (float)(g_cam_chara_radius[g_players[0].chara] +
                              g_cam_chara_radius[g_players[1].chara]);
        c->dist[0] += 300.0f;
        sx = 1.0f;
        c->dist[0] = c->dist[0] / 2.0f * c->screen_w / (c->view_w / 2.0f * sx);
        d = v.y / 2.0f * c->screen_w / (c->view_h / 2.0f * 0.799999952f);
        if (d > c->dist[0])
            c->dist[0] = d;
        if (600.0f > c->dist[0])
            c->dist[0] = 600.0f;
        c->elev[0] = 2730;
        w.x = g_players[1].pos.x - g_players[0].pos.x;
        w.y = g_players[1].ground_height - g_players[0].ground_height;
        w.z = g_players[1].pos.z - g_players[0].pos.z;
        ground = math_signed_sqrt(w.x * w.x + w.z * w.z);
        w.x = c->eye[1].x - c->look[1].x;
        w.y = 0.0f;
        w.z = c->eye[1].z - c->look[1].z;
        a.x = g_players[0].pos.x - c->look[1].x;
        a.y = 0.0f;
        a.z = g_players[0].pos.z - c->look[1].z;
        b.x = g_players[1].pos.x - c->look[1].x;
        b.y = 0.0f;
        b.z = g_players[1].pos.z - c->look[1].z;
        f1 = math_vec2_cos_between(w.x, w.z, a.x, a.z);
        f2 = math_vec2_cos_between(w.x, w.z, b.x, b.z);
        if (0.0f > f1)
            f1 *= -1.0f;
        if (0.0f > f2)
            f2 *= -1.0f;
        if (f1 > f2)
            f1 = f2;
        if (f1 >= 0.785398066f) {
            c->dist[0] += c->dist[0] * f1 * 0.149999991f;
            if (ground <= 400.0f)
                c->elev[0] = 4551;
        }
        if (c->dist[0] < c->dist[1]) {
            if (ABSD(c->dist[0], c->dist[1]) > 16.0f) {
                float *o, *s;
                o = &c->dist[1];
                s = &c->dist[0];
                *o += (*s - *o) / 10.0f;
            }
        } else {
            if (ABSD(c->dist[0], c->dist[1]) > 16.0f) {
                float *o;
                o = &c->dist[1];
                *o += (c->dist[0] - *o) / 10.0f;
            }
        }
        c->pitch[0] = (int)((1.0f - f1) * 4369.0f +
                            f1 * ((-c->dist[0] + 1696.79980f) / 1696.79980f) * 2730.0f);
        c->pitch[1] += (c->pitch[0] - c->pitch[1]) / 4;
        {
            int *o;
            int v;
            o = &c->elev[1];
            v = *o;
            *o += (short)(c->elev[0] >= v ? c->elev[0] - v : c->elev[0] - v) / 16;
        }
        k = c->dist[1] * math_cos_angle16(c->elev[1]);
        c->look[0].x = (g_players[0].pos.x + g_players[1].pos.x) * 0.5f;
        c->look[0].z = (g_players[0].pos.z + g_players[1].pos.z) * 0.5f;
        if (ABSD(c->look[0].x, c->look[1].x) > 0.0698131621f) {
            float *o, *s;
            o = &c->look[1].x;
            s = &c->look[0].x;
            *o += (*s - *o) / 8.0f;
        }
        if (ABSD(c->look[0].z, c->look[1].z) > 0.0698131621f)
            c->look[1].z += (c->look[0].z - c->look[1].z) / 8.0f;
        c->look[0].y = (g_players[0].pos.y + g_players[1].pos.y + 200.0f) * 0.5f;
        if (ABSD(c->look[0].y, c->look[1].y) > 10.0f)
            c->look[1].y += (short)(c->look[0].y - c->look[1].y) / 8;
        c->eye[0].y = c->look[1].y + math_tan_angle16(c->elev[1]) * c->dist[1];
        if (g_stage_id.v == 1 || g_stage_id.v == 8) {
            if ((500.0f > g_players[0].pos.y || 500.0f > g_players[1].pos.y) &&
                c->eye[0].y > 500.0f)
                c->eye[0].y = 500.0f;
        } else if (c->eye[0].y > 500.0f) {
            c->eye[0].y = 500.0f;
        }
        c->eye[1].y += (c->eye[0].y - c->eye[1].y) / 20.0f;
        c->eye[1].x = c->look[1].x + k * math_sin_angle16(c->yaw[1]);
        c->eye[1].z = c->look[1].z + k * math_cos_angle16(c->yaw[1]);
        k = c->dist[1] * math_cos_angle16(c->elev[1]);
        w.x = c->look[1].x + k * math_sin_angle16(c->yaw[0]);
        w.z = c->look[1].z + k * math_cos_angle16(c->yaw[0]);
        if (w.x > 800.0f || w.x < -800.0f || w.z > 800.0f || w.z < -800.0f) {
            w.x = (g_players[1].pos.x + g_players[0].pos.x) / 2.0f;
            w.z = (g_players[1].pos.z + g_players[0].pos.z) / 2.0f;
            d = math_signed_sqrt(w.x * w.x + w.z * w.z);
            if (d > 100.0f) {
                g_cam_stray_frames++;
                if (g_cam_stray_frames > 20) {
                    CAM_ST(c)[3] = CAM_ST(c)[4] = CAM_ST(c)[5] = 0;
                }
            }
        } else {
            g_cam_stray_frames = 0;
        }
        c->roll[0] = 0;
        c->roll[1] += (short)(c->roll[0] - c->roll[1]) / 10;
        break;
    }
    cam_publish_heading(c);
}

void cam_mode_00_variant1(CamRecord *c)
{
    Vec3 d;
    Vec3 a;
    Vec3 b;
    char t;
    float dist;
    float zoom;

    t = g_cam_focus_player - 1 ? 1 : 0;
    a.x = g_players[t].pos.x;
    a.z = g_players[t].pos.z;
    a.y = g_players[t].pos.y + 210.0f;
    b.x = g_players[1 - t].pos.x;
    b.z = g_players[1 - t].pos.z;
    b.y = g_players[1 - t].pos.y + 200.0f;
    d.x = a.x - b.x;
    d.z = a.z - b.z;
    d.y = a.y - b.y;
    if (d.x == 0.0f && d.z == 0.0f && d.y == 0.0f) {
        d.x = d.z = d.y = 9.99999975e-05f;
    }
    math_vec3_normalize_fast(&d);
    a.x += d.x * 900.0f;
    a.z += d.z * 900.0f;
    a.y += d.y * 900.0f;
    if (a.y < 0.0f)
        a.y = 0.0f;
    dist = math_signed_sqrt(
        (g_players[0].pos.x - g_players[1].pos.x) * (g_players[0].pos.x - g_players[1].pos.x) +
        (g_players[0].pos.z - g_players[1].pos.z) * (g_players[0].pos.z - g_players[1].pos.z));
    c->point_a = b;
    c->point_b = a;
    c->target_a = &c->point_a;
    c->target_b = &c->point_b;
    c->key = g_cam_key_v1;
    zoom = 10000.0f / dist;
    if (zoom < 10.0f)
        zoom = 10.0f;
    if (zoom > 100.0f)
        zoom = 100.0f;
    c->key.u.point.eye_div[0] = c->key.u.point.eye_div[2] = (short)zoom;
    cam_compute_follow(c, &c->key);
    cam_publish_heading(c);
}

void cam_mode_00_variant3(CamRecord *c)
{
    Vec3 d;
    Vec3 a;
    Vec3 b;
    char t;
    float dist;
    float zoom;

    t = g_cam_focus_player - 1 == 0 ? 0 : 1;
    a.x = g_players[t].pos.x;
    a.z = g_players[t].pos.z;
    a.y = g_players[t].pos.y + 230.0f;
    b.x = g_players[1 - t].pos.x;
    b.z = g_players[1 - t].pos.z;
    b.y = g_players[1 - t].pos.y + 200.0f;
    if (b.y > a.y)
        b.y = a.y;
    d.x = a.x - b.x;
    d.z = a.z - b.z;
    d.y = a.y - b.y;
    if (d.x == 0.0f && d.z == 0.0f && d.y == 0.0f) {
        d.x = d.z = d.y = 9.99999975e-05f;
    }
    math_vec3_normalize_fast(&d);
    a.x += d.x * 500.0f;
    a.z += d.z * 500.0f;
    a.y += d.y * 500.0f;
    if (a.y < 0.0f)
        a.y = 0.0f;
    dist = math_signed_sqrt(
        (g_players[0].pos.x - g_players[1].pos.x) * (g_players[0].pos.x - g_players[1].pos.x) +
        (g_players[0].pos.z - g_players[1].pos.z) * (g_players[0].pos.z - g_players[1].pos.z));
    c->point_a = b;
    c->point_b = a;
    c->target_a = &c->point_a;
    c->target_b = &c->point_b;
    c->key = g_cam_key_v3;
    if (dist < 500.0f) {
        zoom = 10000.0f / dist;
        if (zoom < 10.0f)
            zoom = 10.0f;
        if (zoom > 100.0f)
            zoom = 100.0f;
    } else {
        zoom = 10.0f;
    }
    c->key.u.point.eye_div[0] = c->key.u.point.eye_div[2] = (short)zoom;
    cam_compute_follow(c, &c->key);
    cam_publish_heading(c);
}
