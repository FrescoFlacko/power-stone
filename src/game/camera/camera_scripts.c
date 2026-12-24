/* @unit 0c0d9288-0c0dbe30 -extra=a=400 -macsave=1 */
/* Follow camera: moves a record toward its key, runs keyframe scripts, simple modes. */
#include "../include/ps1_constants.h"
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
#define DEG(v) (int)((float)(v)*ANGLE_TURN / DEGREES_TURN)
#define SQ(v) ((v) * (v))
#define ABSD(a, b) (0.0f > (a) - (b) ? (b) - (a) : (a) - (b))
typedef struct {
    unsigned int cur; /* 0x00 */
    int prev;
    int press; /* 0x08 buttons pressed this frame */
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
    unsigned short held;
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
void cam_compute_follow(CamRecord *cam, CamKey *k)
{
    Vec3 diff;
    int turn;
    Fighter *fighter;
    float unused;
    float snap;
    int side_angle;
    float flat;
    float flat_dist;
    float z;
    int heading;

    switch (cam->key_sub) {
    case 0:
        cam->key_sub++;
        cam->eye[CAM_START] = cam->eye[CAM_CUR];
        cam->look[CAM_START] = cam->look[CAM_CUR];
        cam->yaw[CAM_START] = cam->yaw[CAM_CUR];
        cam->roll[CAM_START] = cam->roll[CAM_CUR];
        cam->dist[CAM_START] = cam->dist[CAM_CUR];
        cam->pitch[CAM_START] = cam->pitch[CAM_CUR];
        cam->elev[CAM_START] = cam->elev[CAM_CUR];
    }
    switch (k->flags & 0xF000) {
    case 0x1000:
        switch (k->select & 15) {
        case 0:
        default:
            cam->look[CAM_GOAL].x = (float)k->u.point.look[0];
            cam->look[CAM_GOAL].y = (float)k->u.point.look[1];
            cam->look[CAM_GOAL].z = (float)k->u.point.look[2];
            break;
        case 1:
            cam->look[CAM_GOAL].x = cam->target_a->x + (float)k->u.point.look[0];
            cam->look[CAM_GOAL].y = cam->target_a->y + (float)k->u.point.look[1];
            cam->look[CAM_GOAL].z = cam->target_a->z + (float)k->u.point.look[2];
            break;
        case 2:
            cam->look[CAM_GOAL].x = cam->target_b->x + (float)k->u.point.look[0];
            cam->look[CAM_GOAL].y = cam->target_b->y + (float)k->u.point.look[1];
            cam->look[CAM_GOAL].z = cam->target_b->z + (float)k->u.point.look[2];
            break;
        case 3: /* the original stores the y midpoint over x too and leaves +0xE4 as it was */
            cam->look[CAM_GOAL].x = (cam->target_a->x + cam->target_b->x) / 2.0f;
            cam->look[CAM_GOAL].x = (cam->target_a->y + cam->target_b->y) / 2.0f;
            cam->look[CAM_GOAL].z = (cam->target_a->z + cam->target_b->z) / 2.0f;
            break;
        case 4:
            cam->look[CAM_GOAL].x = cam->look[CAM_CUR].x;
            cam->look[CAM_GOAL].y = cam->look[CAM_CUR].y;
            cam->look[CAM_GOAL].z = cam->look[CAM_CUR].z;
            break;
        }
        switch (k->select & 0xF0) {
        case 0:
        default:
            cam->eye[CAM_GOAL].x = (float)k->u.point.eye[0];
            cam->eye[CAM_GOAL].y = (float)k->u.point.eye[1];
            cam->eye[CAM_GOAL].z = (float)k->u.point.eye[2];
            break;
        case 16:
            cam->eye[CAM_GOAL].x = cam->target_a->x + (float)k->u.point.eye[0];
            cam->eye[CAM_GOAL].y = cam->target_a->y + (float)k->u.point.eye[1];
            cam->eye[CAM_GOAL].z = cam->target_a->z + (float)k->u.point.eye[2];
            break;
        case 32:
            cam->eye[CAM_GOAL].x = cam->target_b->x + (float)k->u.point.eye[0];
            cam->eye[CAM_GOAL].y = cam->target_b->y + (float)k->u.point.eye[1];
            cam->eye[CAM_GOAL].z = cam->target_b->z + (float)k->u.point.eye[2];
            break;
        case 3:
            cam->eye[CAM_GOAL].x = (cam->target_a->x + cam->target_b->x) / 2.0f;
            cam->eye[CAM_GOAL].x = (cam->target_a->y + cam->target_b->y) / 2.0f;
            cam->eye[CAM_GOAL].z = (cam->target_a->z + cam->target_b->z) / 2.0f;
            break;
        case 64:
            cam->eye[CAM_GOAL].x = cam->eye[CAM_CUR].x;
            cam->eye[CAM_GOAL].y = cam->eye[CAM_CUR].y;
            cam->eye[CAM_GOAL].z = cam->eye[CAM_CUR].z;
            break;
        }
        cam->roll[CAM_GOAL] = DEG(k->roll);
        switch (k->flags & 15) {
        case 0:
            cam->look[CAM_CUR].x +=
                (cam->look[CAM_GOAL].x - cam->look[CAM_CUR].x) / (float)k->u.point.look_div[0];
            cam->look[CAM_CUR].y +=
                (cam->look[CAM_GOAL].y - cam->look[CAM_CUR].y) / (float)k->u.point.look_div[1];
            cam->look[CAM_CUR].z +=
                (cam->look[CAM_GOAL].z - cam->look[CAM_CUR].z) / (float)k->u.point.look_div[2];
            cam->eye[CAM_CUR].x +=
                (cam->eye[CAM_GOAL].x - cam->eye[CAM_CUR].x) / (float)k->u.point.eye_div[0];
            cam->eye[CAM_CUR].y +=
                (cam->eye[CAM_GOAL].y - cam->eye[CAM_CUR].y) / (float)k->u.point.eye_div[1];
            cam->eye[CAM_CUR].z +=
                (cam->eye[CAM_GOAL].z - cam->eye[CAM_CUR].z) / (float)k->u.point.eye_div[2];
            cam->roll[CAM_CUR] += (short)(cam->roll[CAM_GOAL] - cam->roll[CAM_CUR]) / 10;
            break;
        case 1:
            cam->look[CAM_CUR].x = cam->look[CAM_GOAL].x;
            cam->look[CAM_CUR].y = cam->look[CAM_GOAL].y;
            cam->look[CAM_CUR].z = cam->look[CAM_GOAL].z;
            cam->eye[CAM_CUR].x = cam->eye[CAM_GOAL].x;
            cam->eye[CAM_CUR].y = cam->eye[CAM_GOAL].y;
            cam->eye[CAM_CUR].z = cam->eye[CAM_GOAL].z;
            cam->roll[CAM_CUR] = cam->roll[CAM_GOAL];
            break;
        case 2:
            cam->look[CAM_CUR].x +=
                (cam->look[CAM_GOAL].x - cam->look[CAM_START].x) / (float)k->u.point.look_div[0];
            cam->look[CAM_CUR].y +=
                (cam->look[CAM_GOAL].y - cam->look[CAM_START].y) / (float)k->u.point.look_div[1];
            cam->look[CAM_CUR].z +=
                (cam->look[CAM_GOAL].z - cam->look[CAM_START].z) / (float)k->u.point.look_div[2];
            cam->eye[CAM_CUR].x +=
                (cam->eye[CAM_GOAL].x - cam->eye[CAM_START].x) / (float)k->u.point.eye_div[0];
            cam->eye[CAM_CUR].y +=
                (cam->eye[CAM_GOAL].y - cam->eye[CAM_START].y) / (float)k->u.point.eye_div[1];
            cam->eye[CAM_CUR].z +=
                (cam->eye[CAM_GOAL].z - cam->eye[CAM_START].z) / (float)k->u.point.eye_div[2];
            cam->roll[CAM_CUR] += (short)(cam->roll[CAM_GOAL] - cam->roll[CAM_START]) / k->frames;
            break;
        }
        diff.x = cam->eye[CAM_CUR].x - cam->look[CAM_CUR].x;
        diff.z = cam->eye[CAM_CUR].z - cam->look[CAM_CUR].z;
        if (diff.z == 0.0f)
            diff.z = 9.99999997e-07f;
        cam->yaw[CAM_CUR] = math_atan2_angle16(diff.x, diff.z);
        cam->yaw[CAM_CUR] = (unsigned short)cam->yaw[CAM_CUR];
        cam->dist[CAM_CUR] = math_signed_sqrt(SQ(cam->look[CAM_CUR].x - cam->eye[CAM_CUR].x) +
                                              SQ(cam->look[CAM_CUR].y - cam->eye[CAM_CUR].y) +
                                              SQ(cam->look[CAM_CUR].z - cam->eye[CAM_CUR].z));
        flat_dist = math_signed_sqrt(SQ(cam->look[CAM_CUR].x - cam->eye[CAM_CUR].x) +
                                     SQ(cam->look[CAM_CUR].z - cam->eye[CAM_CUR].z));
        if (flat_dist == 0.0f) {
            flat_dist = 9.99999997e-07f;
        }
        cam->pitch[CAM_CUR] = math_atan2_angle16(cam->look[CAM_CUR].y, flat_dist);
        cam->elev[CAM_CUR] =
            math_atan2_angle16(cam->eye[CAM_CUR].y - cam->look[CAM_CUR].y, flat_dist);
        break;
    case 0:
        cam->pitch[CAM_GOAL] = DEG(k->u.orbit.pitch);
        cam->elev[CAM_GOAL] = DEG(k->u.orbit.elev);
        cam->yaw[CAM_GOAL] = DEG(k->u.orbit.yaw);
        diff.x = cam->target_b->x - cam->target_a->x;
        diff.z = cam->target_b->z - cam->target_a->z;
        diff.y = ABSD(cam->target_a->y, cam->target_b->y) + 170.0f;
        if (k->u.orbit.dist == -1) {
            cam->dist[CAM_GOAL] = math_signed_sqrt(SQ(diff.x) + SQ(diff.z));
            z = cam->dist[CAM_GOAL] * 0.100000024f / 1500.0f + 0.899999976f;
            if (z > 1.0f)
                z = 1.0f;
            cam->dist[CAM_GOAL] =
                cam->dist[CAM_GOAL] / 2.0f * cam->screen_w / (cam->view_w / 2.0f * z);
            z = diff.y / 2.0f * cam->screen_w / (cam->view_h / 2.0f * 0.799999952f);
            if (z > cam->dist[CAM_GOAL])
                cam->dist[CAM_GOAL] = z;
            if (600.0f > cam->dist[CAM_GOAL])
                cam->dist[CAM_GOAL] = 600.0f;
        } else {
            cam->dist[CAM_GOAL] = (float)k->u.orbit.dist;
        }
        if (k->flags & 0x30) {
            if (ABSD(cam->dist[CAM_GOAL], cam->dist[CAM_CUR]) >
                ABSD(cam->dist[CAM_GOAL], cam->dist[CAM_CUR]) / (float)(k->u.orbit.dist_div + 1))
                cam->dist[CAM_CUR] +=
                    (cam->dist[CAM_GOAL] - cam->dist[CAM_START]) / (float)(k->u.orbit.dist_div + 1);
            else
                cam->dist[CAM_CUR] = cam->dist[CAM_GOAL];
        } else if (!(cam->dist[CAM_CUR] == cam->dist[CAM_GOAL])) {
            if (ABSD(cam->dist[CAM_GOAL], cam->dist[CAM_CUR]) >
                ABSD(cam->dist[CAM_GOAL], cam->dist[CAM_CUR]) / (float)(k->u.orbit.dist_div + 1))
                cam->dist[CAM_CUR] +=
                    (cam->dist[CAM_GOAL] - cam->dist[CAM_CUR]) / (float)(k->u.orbit.dist_div + 1);
            else
                cam->dist[CAM_CUR] = cam->dist[CAM_GOAL];
        }
        switch (k->select & 0xF0) {
        case 0:
            cam->yaw[CAM_GOAL] = cam->yaw[CAM_START] + cam->yaw[CAM_GOAL];
            break;
        case 32:
            if (diff.z == 0.0f)
                diff.z = 9.99999997e-07f;
            cam->yaw[CAM_GOAL] += math_atan2_angle16(diff.x, diff.z);
            break;
        case 48:
            if (diff.z == 0.0f)
                diff.z = 9.99999997e-07f;
            turn = heading = math_atan2_angle16(diff.x, diff.z);
            turn = cam->yaw[CAM_CUR] - turn;
            turn = (unsigned short)turn;
            if (turn > ANGLE_180) {
                cam->yaw[CAM_GOAL] = ANGLE_360 - cam->yaw[CAM_GOAL];
            }
            cam->yaw[CAM_GOAL] += heading;
            break;
        case 144:
            if (diff.z == 0.0f)
                diff.z = 9.99999997e-07f;
            heading = math_atan2_angle16(diff.x, diff.z);
            side_angle = (unsigned short)(heading - cam->yaw[CAM_CUR] + ANGLE_90);
            if (side_angle < ANGLE_90 || side_angle > ANGLE_270) {
                side_angle = heading + ANGLE_90;
            } else {
                side_angle = heading + ANGLE_270;
            }
            cam->yaw[CAM_GOAL] += side_angle;
            break;
        case 64:
            switch (k->select & 15) {
            case 1:
            case 4:
                cam->yaw[CAM_GOAL] =
                    (fighter = &g_players[1 - cam->target])->yaw + cam->yaw[CAM_GOAL];
                break;
            default:
                cam->yaw[CAM_GOAL] = g_players[cam->target].yaw + cam->yaw[CAM_GOAL];
                break;
            }
            break;
        case 16:
            break;
        }
        if (cam->yaw[CAM_GOAL] - cam->yaw[CAM_CUR] > ANGLE_180)
            cam->yaw[CAM_GOAL] -= ANGLE_360;
        if (cam->yaw[CAM_GOAL] - cam->yaw[CAM_CUR] < -ANGLE_180)
            cam->yaw[CAM_GOAL] += ANGLE_360;
        if (k->flags & 16)
            cam->yaw[CAM_CUR] +=
                (short)(cam->yaw[CAM_GOAL] - cam->yaw[CAM_START]) / k->u.orbit.yaw_div;
        else
            cam->yaw[CAM_CUR] +=
                (short)(cam->yaw[CAM_GOAL] - cam->yaw[CAM_CUR]) / k->u.orbit.yaw_div;
        cam->yaw[CAM_CUR] = (unsigned short)cam->yaw[CAM_CUR];
        switch (k->select & 0xF00) {
        case 0x100:
            flat = cam->dist[CAM_CUR] * math_cos_angle16(cam->elev[CAM_CUR]);
            break;
        default:
            if (k->flags & 15) {
                flat = cam->dist[CAM_GOAL] * math_cos_angle16(cam->elev[CAM_GOAL]);
            } else {
                cam->elev[CAM_CUR] +=
                    (short)(cam->elev[CAM_GOAL] - cam->elev[CAM_CUR]) / k->u.orbit.elev_div;
                flat = cam->dist[CAM_CUR] * math_cos_angle16(cam->elev[CAM_CUR]);
            }
            break;
        }
        switch (k->select & 15) {
        case 0:
            cam->look[CAM_GOAL].x = cam->target_a->x;
            cam->look[CAM_GOAL].y = cam->target_a->y;
            cam->look[CAM_GOAL].z = cam->target_a->z;
            cam->look[CAM_GOAL].y += (float)k->u.orbit.pitch;
            break;
        case 1:;
            cam->look[CAM_GOAL].x = cam->target_b->x;
            cam->look[CAM_GOAL].y = cam->target_b->y;
            cam->look[CAM_GOAL].z = cam->target_b->z;
            cam->look[CAM_GOAL].y += (float)k->u.orbit.pitch;
            break;
        case 2:
            cam->look[CAM_GOAL].x = (cam->target_a->x + cam->target_b->x) / 2.0f;
            cam->look[CAM_GOAL].y = (cam->target_a->y + cam->target_b->y) / 2.0f;
            cam->look[CAM_GOAL].z = (cam->target_a->z + cam->target_b->z) / 2.0f;
            cam->look[CAM_GOAL].y += (float)k->u.orbit.pitch;
            break;
        case 3:
            cam->look[CAM_GOAL].x = cam->target_a->x;
            cam->look[CAM_GOAL].z = cam->target_a->z;
            if (k->flags & 15) {
                cam->look[CAM_GOAL].y = flat * math_tan_angle16(cam->pitch[CAM_GOAL]);
            } else {
                cam->pitch[CAM_CUR] +=
                    (short)(cam->pitch[CAM_GOAL] - cam->pitch[CAM_CUR]) / k->u.orbit.pitch_div;
                cam->look[CAM_GOAL].y = flat * math_tan_angle16(cam->pitch[CAM_CUR]);
            }
            break;
        case 4:
            cam->look[CAM_GOAL].x = cam->target_b->x;
            cam->look[CAM_GOAL].z = cam->target_b->z;
            if (k->flags & 15) {
                cam->look[CAM_GOAL].y = flat * math_tan_angle16(cam->pitch[CAM_GOAL]);
            } else {
                cam->pitch[CAM_CUR] +=
                    (short)(cam->pitch[CAM_GOAL] - cam->pitch[CAM_CUR]) / k->u.orbit.pitch_div;
                cam->look[CAM_GOAL].y = flat * math_tan_angle16(cam->pitch[CAM_CUR]);
            }
            break;
        case 5:
            cam->look[CAM_GOAL].x = (cam->target_a->x + cam->target_b->x) / 2.0f;
            cam->look[CAM_GOAL].z = (cam->target_a->z + cam->target_b->z) / 2.0f;
            if (k->flags & 15) {
                cam->look[CAM_GOAL].y = flat * math_tan_angle16(cam->pitch[CAM_GOAL]);
            } else {
                cam->pitch[CAM_CUR] +=
                    (short)(cam->pitch[CAM_GOAL] - cam->pitch[CAM_CUR]) / k->u.orbit.pitch_div;
                cam->look[CAM_GOAL].y = flat * math_tan_angle16(cam->pitch[CAM_CUR]);
            }
            break;
        case 7:
            thunk_math_mat_get_translate(&(fighter = &g_players[cam->target])
                                              ->form[fighter->power_form]
                                              .joint[k->u.orbit.pitch],
                                         &cam->look[CAM_GOAL]);
            break;
        case 8:
            thunk_math_mat_get_translate(&(fighter = &g_players[1 - cam->target])
                                              ->form[fighter->power_form]
                                              .joint[k->u.orbit.pitch],
                                         &cam->look[CAM_GOAL]);
            break;
        case 6:
            cam->look[CAM_GOAL] = cam->look[CAM_CUR];
            break;
        }
        cam->look[CAM_CUR].x += (float)((short)(int)(cam->look[CAM_GOAL].x - cam->look[CAM_CUR].x) /
                                        (k->u.orbit.look_div + 1));
        cam->look[CAM_CUR].y += (float)((short)(int)(cam->look[CAM_GOAL].y - cam->look[CAM_CUR].y) /
                                        (k->u.orbit.look_div + 1));
        cam->look[CAM_CUR].z += (float)((short)(int)(cam->look[CAM_GOAL].z - cam->look[CAM_CUR].z) /
                                        (k->u.orbit.look_div + 1));
        cam->look[CAM_CUR] = cam->look[CAM_GOAL];
        cam->eye[CAM_CUR].x = cam->look[CAM_CUR].x + flat * math_sin_angle16(cam->yaw[CAM_CUR]);
        cam->eye[CAM_CUR].z = cam->look[CAM_CUR].z + flat * math_cos_angle16(cam->yaw[CAM_CUR]);
        cam->eye[CAM_CUR].y =
            cam->look[CAM_CUR].y + math_sin_angle16(cam->elev[CAM_CUR]) * cam->dist[CAM_CUR];
        cam->roll[CAM_GOAL] = DEG(k->roll);
        if (k->flags & 32)
            cam->roll[CAM_CUR] += (short)(cam->roll[CAM_GOAL] - cam->roll[CAM_START]) / k->frames;
        else
            cam->roll[CAM_CUR] += (short)(cam->roll[CAM_GOAL] - cam->roll[CAM_CUR]) / 10;
        if (k->flags & 1) {
            cam->yaw[CAM_CUR] = cam->yaw[CAM_GOAL];
            cam->elev[CAM_CUR] = cam->elev[CAM_GOAL];
            cam->dist[CAM_CUR] = cam->dist[CAM_GOAL];
            snap = cam->dist[CAM_CUR] * math_cos_angle16(cam->elev[CAM_CUR]);
            cam->look[CAM_CUR] = cam->look[CAM_GOAL];
            cam->roll[CAM_CUR] = cam->roll[CAM_GOAL];
            cam->eye[CAM_CUR].x = cam->look[CAM_CUR].x + snap * math_sin_angle16(cam->yaw[CAM_CUR]);
            cam->eye[CAM_CUR].z = cam->look[CAM_CUR].z + snap * math_cos_angle16(cam->yaw[CAM_CUR]);
            cam->eye[CAM_CUR].y =
                cam->look[CAM_CUR].y + cam->dist[CAM_CUR] * math_sin_angle16(cam->elev[CAM_CUR]);
        }
        break;
    }
}

/* runs a keyframe script: returns 1 on the frame a -2 key jumped, 2 once the script ended (the default camera comes back),
   3 after a -3 key (the script holds its last key) */
int cam_step_keyframe_script(CamRecord *cam, CamKey *script)
{
    int jumped = 0;

    switch (cam->key_step) {
    case 0:
        cam->key_step++;
        cam->key_sub = 0;
        cam->key_ptr = script;
        cam->key_frames = cam->key_ptr->frames;

    case 1:
        cam_compute_follow(cam, cam->key_ptr);
        if (--cam->key_frames == 0 ||
            ((cam->key_ptr->select & 0xF00) != 0 && cam_near_goal(cam, 5) != 0)) {
        } else {
            break;
        }
        if (cam->key_ptr->flags & 0x100)
            CAM_COPY_SLOT(cam, CAM_SAVED, CAM_CUR);
        else if (cam->key_ptr->flags & 0x200)
            CAM_COPY_SLOT(cam, CAM_CUR, CAM_SAVED);
        cam->key_ptr = cam->key_ptr + 1;
        cam->key_sub = 0;
        switch (cam->key_ptr->frames) {
        case -1:
            cam->key_step++;
            return 0;
            break;
        case -2:
            cam->key_ptr = script + cam->key_ptr->flags;
            jumped = 1;
            break;
        case -3:
            cam->key_step += 2;
        }
        cam->key_frames = cam->key_ptr->frames;
        cam->eye[CAM_START] = cam->eye[CAM_CUR];
        cam->look[CAM_START] = cam->look[CAM_CUR];
        cam->yaw[CAM_START] = cam->yaw[CAM_CUR];
        cam->roll[CAM_START] = cam->roll[CAM_CUR];
        cam->dist[CAM_START] = cam->dist[CAM_CUR];
        cam->pitch[CAM_START] = cam->pitch[CAM_CUR];
        cam->elev[CAM_START] = cam->elev[CAM_CUR];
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

/* Any mode without a handler: follows with the default key. */
void cam_mode_default(CamRecord *cam)
{
    cam_compute_follow(cam, &g_cam_key_default);
}

/* Follows with one fixed key. */
void cam_mode_28(CamRecord *cam)
{
    cam_compute_follow(cam, &g_cam_key_mode28);
}

/* a slow turn round the target */
void cam_mode_16(CamRecord *cam)
{
    signed char *steps;

    switch (cam->step) {
    case 0:
        cam->step++;
        steps = (signed char *)cam + 1;
        steps[5] = 0;
        steps[4] = 0;
        cam->key = g_cam_key_mode16;

    case 1:
        if (++cam->key.u.orbit.yaw > 360)
            cam->key.u.orbit.yaw = 0;
        break;
    }
    cam_compute_follow(cam, &cam->key);
}

/* Modes 1, 2, 5, 6, 7 and 18: each request picks one keyframe script, at priority 0x80. */
void cam_request_mode_01(char script)
{
    if (cam_request_mode(1, 0, 0x80))
        g_cam_records[0].script = script;
}

/* Runs its script; the first frame resets the script state. */
void cam_mode_01(CamRecord *cam)
{
    signed char *steps;

    switch (cam->step) {
    case 0:
        cam->step++;
        steps = (signed char *)cam + 1;
        steps[4] = steps[5] = 0;

    case 1:
        cam_step_keyframe_script(cam, g_cam_scripts_mode01[cam->script]);
        break;
    }
}

void cam_request_mode_02(char arg)
{
    if (cam_request_mode(2, 0, 0x80))
        g_cam_records[0].step = arg;
}

void cam_mode_02(CamRecord *cam)
{
    cam_step_keyframe_script(cam, g_cam_scripts_mode02[cam->step]);
}

void cam_request_mode_05(char arg, int target)
{
    if (cam_request_mode(5, target, 0x80))
        g_cam_records[0].step = arg;
}

void cam_mode_05(CamRecord *cam)
{
    cam_step_keyframe_script(cam, g_cam_scripts_mode05[cam->step]);
}

void cam_request_mode_06(char arg, int target)
{
    if (cam_request_mode(6, target, 0x80))
        g_cam_records[0].step = arg;
}

/* Tests if the player of the target slot pressed A and nothing else on this frame. The name comes from an old
   reading of the field as a kind of pad. */
int cam_is_target_pad_kind4(CamRecord *cam)
{
    switch (g_cam_focus_player) {
    case 1:
    case 2:
        if (cam->target == g_cam_focus_player - 1) {
            if (g_pad_buttons[g_cam_focus_player - 1].press == BTN_A)
                return 1;
        }
        break;
    case 3:
        if (g_pad_buttons[cam->target].press == BTN_A)
            return 1;
        break;
    case 0:
    default:
        break;
    }
    return 0;
}

/* mode 6: a script, then the player turns and zooms the camera with the pad */
void cam_mode_06(CamRecord *cam)
{
    float angle;

    switch (cam->arg) {
    case 0:
        cam_step_keyframe_script(cam, g_cam_scripts_mode06[cam->step]);
        if (!cam_is_target_pad_kind4(cam))
            break;
        cam->arg++;
        cam->key = *g_cam_key_mode06[0];
        cam->key.u.orbit.elev = (float)cam->elev[CAM_CUR] * DEGREES_TURN / ANGLE_TURN;
        angle = cam->yaw[CAM_CUR] - g_players[cam->target].yaw;
        if (angle > 32768.0f)
            angle = angle + -65536.0f;
        cam->key.u.orbit.yaw = angle * DEGREES_TURN / ANGLE_TURN;
        cam->key.u.orbit.dist = cam->dist[CAM_CUR];
        break;
    case 1:
        if (g_pad_buttons[cam->target].cur & BTN_LEFT) {
            if (cam->key.u.orbit.yaw < 30)
                cam->key.u.orbit.yaw = cam->key.u.orbit.yaw + cam->key.u.orbit.pitch_div;
        } else if (g_pad_buttons[cam->target].cur & BTN_RIGHT) {
            if (cam->key.u.orbit.yaw > -30)
                cam->key.u.orbit.yaw = cam->key.u.orbit.yaw - cam->key.u.orbit.pitch_div;
        }
        if (g_pad_buttons[cam->target].cur & BTN_UP) {
            if (cam->key.u.orbit.elev < g_cam_key_mode06[0]->u.orbit.elev + 60)
                cam->key.u.orbit.elev = cam->key.u.orbit.elev + cam->key.u.orbit.elev_div;
        } else if (g_pad_buttons[cam->target].cur & BTN_DOWN) {
            if (cam->key.u.orbit.elev > g_cam_key_mode06[0]->u.orbit.elev - 30)
                cam->key.u.orbit.elev = cam->key.u.orbit.elev - cam->key.u.orbit.elev_div;
        }
        if (g_pad_buttons[cam->target].cur & (BTN_A | BTN_XY)) {
            if (cam->key.u.orbit.dist > g_cam_key_mode06[0]->u.orbit.look_div) {
                short *dist = &cam->key.u.orbit.dist;
                *dist -= dist[1];
            }
        } else {
            if (cam->key.u.orbit.dist < g_cam_key_mode06[0]->u.orbit.dist) {
                short *dist = &cam->key.u.orbit.dist;
                *dist += dist[1];
            }
        }
        cam_compute_follow(cam, &cam->key);
        break;
    }
}

void cam_request_mode_07(char arg, int target)
{
    if (cam_request_mode(7, target, 0x80))
        g_cam_records[0].step = arg;
}

void cam_mode_07(CamRecord *cam)
{
    cam_step_keyframe_script(cam, g_cam_scripts_mode07[cam->step]);
}

/* Runs its only script, like modes 14, 20, 21, 22 and 26. */
void cam_mode_13(CamRecord *cam)
{
    cam_step_keyframe_script(cam, g_cam_script_mode13);
}

void cam_request_mode_18(char arg, int target)
{
    if (cam_request_mode(18, target, 0x80))
        g_cam_records[0].step = arg;
}

void cam_mode_18(CamRecord *cam)
{
    cam_step_keyframe_script(cam, g_cam_scripts_mode18[cam->step]);
}

/* Turns the camera around the scene and slowly moves it closer */
void cam_update_orbit_spin(CamRecord *cam)
{
    signed char *steps;

    switch (cam->step) {
    case 0:
        cam->step++;
        steps = (signed char *)cam + 1;
        steps[4] = steps[5] = 0;
        cam->key = g_cam_key_spin[0];
    case 1:
        if ((cam->key.u.orbit.yaw = cam->key.u.orbit.yaw + 1) > 360)
            cam->key.u.orbit.yaw = 0;
        if (cam->key.u.orbit.dist > 256)
            cam->key.u.orbit.dist--;
        if (cam->key.u.orbit.elev > -5)
            cam->key.u.orbit.elev--;
        break;
    }
    cam_compute_follow(cam, &cam->key);
}

/* Mode 14 with its two arguments. */
void cam_force_mode_14(char target, char arg, char step)
{
    g_cam_records[0].arg = arg;
    g_cam_records[0].step = step;
    cam_force_mode(14, target, 64);
}

void cam_mode_14(CamRecord *cam)
{
    cam_step_keyframe_script(cam, g_cam_script_mode14);
}

/* Starts the throw camera of a fighter with one of four shots by chance, from a table by character and throw. */
void cam_request_mode_19(Fighter *fighter, char variant)
{
    register CamRecord *cam = g_cam_records;

    if (cam->priority > 96)
        return;
    cam->priority = 96;
    cam->mode = 19;
    cam->step = 0;
    cam->key_step = 0;
    cam->key_sub = 0;
    cam->target = fighter->slot;
    cam->target_a = &g_players[fighter->slot].pos;
    cam->target_b = &g_players[fighter->slot == 0].pos;
    cam->arg = g_cam_special_args[fighter->chara][variant]
                                 [(unsigned int)(math_rand_float() * RAND_SPAN) % 4];
}

/* Starts the camera of the throw shared by all fighters. */
void cam_request_mode_20(Fighter *fighter)
{

    if (g_cam_records[0].priority <= 0x60) {
        g_cam_records[0].priority = 0x60;
        g_cam_records[0].mode = 20;
        g_cam_records[0].step = 0;
        g_cam_records[0].key_step = 0;
        g_cam_records[0].key_sub = 0;
        g_cam_records[0].target = fighter->slot;
        g_cam_records[0].target_a = &g_players[fighter->slot].pos;
        g_cam_records[0].target_b = &g_players[fighter->slot == 0].pos;
    }
}

/* Runs its script until neither fighter is throwing. */
void cam_mode_20(CamRecord *cam)
{
    cam_step_keyframe_script(cam, g_cam_script_mode20);
    if (g_players[0].ctrl != PL_CTRL_THROWING && g_players[1].ctrl != PL_CTRL_THROWING)
        cam_force_mode(0, 0, 0x40);
}

/* Requests one of the scripts for an attack. */
int cam_request_mode_03(char arg, int target)
{
    if (cam_request_mode(3, target, 0x60)) {
        g_cam_records[0].step = arg;
        return 1;
    }
    return 0;
}

/* Runs its script. If the attacker is hit himself, the fight camera returns. */
void cam_mode_03(CamRecord *cam)
{
    if (g_players[cam->target].ctrl == PL_CTRL_HIT) {
        cam_force_mode(0, 0, 0x40);
        return;
    }
    cam_step_keyframe_script(cam, g_cam_scripts_mode03[cam->step]);
}

/* Requests camera mode 4 with a start step */
int cam_request_mode_04_step(char arg, Vec3 *target_a, Vec3 *target_b)
{
    if (cam_request_mode_with_args(96, 4, target_a, target_b)) {
        g_cam_records[0].step = arg;
        return 1;
    }
    return 0;
}

/* Requests one of the scripts for a hit (hit_cam_id of the attack record). */
int cam_request_mode_04(char arg, int target)
{
    if (cam_request_mode(4, target, 0x60)) {
        g_cam_records[0].step = arg;
        return 1;
    }
    return 0;
}

void cam_mode_04(CamRecord *cam)
{
    cam_step_keyframe_script(cam, g_cam_scripts_mode04[cam->step]);
}

/* Close shot during a hit stop: the key lasts as long as the stop. */
void cam_request_mode_17(Fighter *fighter)
{
    g_cam_records[0].key = g_cam_key_mode17[0];
    g_cam_records[0].key.frames = fighter->hitstop;
    cam_request_mode(17, fighter->slot, 80);
}

/* Holds the close key, then runs the script that leads back. */
void cam_mode_17(CamRecord *cam)
{
    signed char *steps;

    switch (cam->step) {
    case 0:
        if (--cam->key.frames == 0) {
            cam->step++;
            steps = (signed char *)cam + 1;
            steps[4] = steps[5] = 0;
        }
        cam_compute_follow(cam, &cam->key);
        return;
    case 1:
        cam_step_keyframe_script(cam, g_cam_script_mode17);
        return;
    }
}

/* Starts the debug camera at the stage centre, with a priority that nothing can beat. */
void cam_enter_debug_free(void)
{
    CamRecord *cam = g_cam_records;
    signed char *steps;

    cam->mode = 27;
    steps = (signed char *)cam + 1;
    steps[2] = steps[3] = steps[4] = steps[5] = 0;
    cam->priority = 0xFF;
    g_cam_debug_point_a.x = 0.0f;
    g_cam_debug_point_a.y = 0.0f;
    g_cam_debug_point_a.z = 0.0f;
    cam->target = 0;
    cam->target_a = &g_cam_debug_point_a;
    cam->target_b = &g_cam_debug_point_b;
}

/* Enters or leaves the debug camera when its switch changes. */
void cam_update_debug_free(void)
{
    CamRecord *cam = g_cam_records;

    if (g_cam_debug_free_on[0]) {
        if (cam->mode != 27)
            cam_enter_debug_free();
    } else if (cam->mode == 27) {
        cam_force_mode(0, 0, 64);
    }
}

/* Debug camera on the pad of port 4. With X held the pad moves the look-at point: left and right across the view,
   up and down in height, A and B along the view. Without X it moves the eye around that point: the directions
   change yaw and elevation by 4 degrees, A and B the distance by 20. */
void cam_mode_27_debug_free(CamRecord *cam)
{
    Vec3 diff;
    short *angle;

    switch (cam->step) {
    case 0:
        cam->step++;
        cam->key = g_cam_key_debug_free[0];
    case 1:
        if (g_pad_state[3].held & BTN_X) {
            diff.x = cam->look[CAM_CUR].x - cam->eye[CAM_CUR].x;
            diff.y = cam->look[CAM_CUR].y - cam->eye[CAM_CUR].y;
            diff.z = cam->look[CAM_CUR].z - cam->eye[CAM_CUR].z;
            if (diff.x == 0.0f && diff.z == 0.0f) {
                diff.x = diff.z = 0.0001f;
            }
            math_vec3_normalize_fast(&diff);
            if (g_pad_state[3].held & BTN_LEFT) {
                g_cam_debug_point_a.x += diff.z * 10.0f;
                g_cam_debug_point_a.z += -(diff.x * 10.0f);
            } else if (g_pad_state[3].held & BTN_RIGHT) {
                g_cam_debug_point_a.x -= diff.z * 10.0f;
                g_cam_debug_point_a.z -= -(diff.x * 10.0f);
            }
            if (g_pad_state[3].held & BTN_UP) {
                g_cam_debug_point_a.y += 10.0f;
            } else if (g_pad_state[3].held & BTN_DOWN) {
                g_cam_debug_point_a.y -= 10.0f;
            }
            if (g_pad_state[3].held & BTN_A) {
                g_cam_debug_point_a.x += diff.x * 10.0f;
                g_cam_debug_point_a.y += diff.y * 10.0f;
                g_cam_debug_point_a.z += diff.z * 10.0f;
            } else if (g_pad_state[3].held & BTN_B) {
                g_cam_debug_point_a.x -= diff.x * 10.0f;
                g_cam_debug_point_a.y -= diff.y * 10.0f;
                g_cam_debug_point_a.z -= diff.z * 10.0f;
            }
        } else {
            if (g_pad_state[3].held & BTN_LEFT) {
                cam->key.u.orbit.yaw += 4;
            } else if (g_pad_state[3].held & BTN_RIGHT) {
                cam->key.u.orbit.yaw -= 4;
            }
            if (cam->key.u.orbit.yaw < 0) {
                angle = &cam->key.u.arg[2];
                *angle += 360;
            }
            if (cam->key.u.orbit.yaw > 360) {
                angle = &cam->key.u.arg[2];
                *angle += -360;
            }
            if (g_pad_state[3].held & BTN_UP) {
                cam->key.u.orbit.elev += 4;
            } else if (g_pad_state[3].held & BTN_DOWN) {
                cam->key.u.orbit.elev -= 4;
            }
            if (cam->key.u.orbit.elev < 0) {
                angle = &cam->key.u.arg[1];
                *angle += 360;
            }
            if (cam->key.u.orbit.elev > 360) {
                angle = &cam->key.u.arg[1];
                *angle = -360 + *angle;
            }
            if (g_pad_state[3].held & BTN_A) {
                cam->key.u.orbit.dist -= 20;
                if (cam->key.u.orbit.dist < 1) {
                    cam->key.u.orbit.dist = 1;
                }
            } else if (g_pad_state[3].held & BTN_B) {
                cam->key.u.orbit.dist += 20;
            }
        }
        cam_compute_follow(cam, &cam->key);
        break;
    case 2:
        break;
    }
}

/* Circles the scene one degree per frame while it sinks and comes closer. */
void cam_mode_15(CamRecord *cam)
{
    switch (cam->step) {
    case 0:
        cam->step++;
        cam->key = g_cam_key_mode15;
    case 1:
        if (++cam->key.u.orbit.yaw > 360)
            cam->key.u.orbit.yaw = 0;
        if (cam->key.u.orbit.dist > 256)
            cam->key.u.orbit.dist--;
        if (cam->key.u.orbit.elev > -5)
            cam->key.u.orbit.elev--;
        break;
    }
    cam_compute_follow(cam, &cam->key);
}

/* Runs one script for both modes. */
void cam_mode_08_09(CamRecord *cam)
{
    cam_step_keyframe_script(cam, g_cam_script_mode08);
}

/* Starts script `arg` of mode 10. */
void cam_force_mode_10(char arg, int target)
{
    cam_force_mode(10, target, 0x80);
    g_cam_records[0].step = arg;
}

/* Restarts itself whenever the wanted script changes. */
void cam_mode_10(CamRecord *cam)
{
    if (g_cam_mode10_arg[0] != cam->step)
        cam_force_mode_10(g_cam_mode10_arg[0], cam->target);
    cam_step_keyframe_script(cam, g_cam_scripts_mode10[cam->step]);
}

/* Power change: runs its script until the state is over. */
void cam_mode_21(CamRecord *cam)
{
    if (g_players[cam->target].state_id != PL_STATE_POWER_CHANGE) {
        cam_reset_to_default();
        return;
    }
    cam_step_keyframe_script(cam, g_cam_script_mode21);
}

/* Follows a hit fighter until it lies down or can move again. */
void cam_mode_22(CamRecord *cam)
{
    Fighter *fighter;

    switch (cam->step) {
    case 0:
        cam->step++;
        cam->counter = 0;
    case 1:
        fighter = &g_players[cam->target];
        if (fighter->state_id == PL_STATE_DOWN || fighter->ctrl == PL_CTRL_SELF) {
            cam_force_mode(0, 0, 64);
        } else {
            cam_step_keyframe_script(cam, g_cam_script_mode22);
        }
        break;
    }
}

/* Starts script `arg` of mode 23. */
void cam_force_mode_23(char arg)
{
    cam_force_mode(23, 0, 0x40);
    g_cam_records[0].step = arg;
}

void cam_mode_23(CamRecord *cam)
{
    cam_step_keyframe_script(cam, g_cam_scripts_mode23[cam->step]);
}

/* Stage select: writes the place of the chosen stage into the key, then flies there. */
void cam_mode_24_stage_select(CamRecord *cam)
{
    CamStageViews views;
    short(*view_table)[2] = (short(*)[2]) & views;

    views = g_cam_stage_view;
    switch (cam->step) {
    case 0:
        cam->step++;
        g_cam_script_mode24.u.point.look[0] = g_cam_script_mode24.u.point.eye[0] =
            view_table[g_game_state.stage][0];
        g_cam_script_mode24.u.point.look[2] = g_cam_script_mode24.u.point.eye[2] =
            view_table[g_game_state.stage][1];
    case 1:
        cam_step_keyframe_script(cam, &g_cam_script_mode24);
        break;
    }
}

/* Runs its script until both fighters are being hit. */
void cam_mode_25(CamRecord *cam)
{
    cam_step_keyframe_script(cam, g_cam_scripts_mode25[cam->step]);
    if (g_players[0].ctrl == PL_CTRL_HIT && g_players[1].ctrl == PL_CTRL_HIT)
        cam_force_mode(0, 0, 0x40);
}

void cam_mode_26(CamRecord *cam)
{
    cam_step_keyframe_script(cam, g_cam_script_mode26);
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


/* The normal fight camera. It keeps both fighters in the picture from a side that the stage allows. Step 0 takes
   the yaw toward the middle between the fighters and clamps it to the free ranges of g_cam_yaw_limits. Step 1 runs
   every frame: the distance goal is the larger of what the width and the height of the pair need, and grows when
   they stand in line with the view; yaw, distance, elevation, look-at point and eye each move a fraction of the
   way to their goals. The eye stays below 500, except on stages 1 and 8 when both are up there. After 20 frames
   with the eye outside of the arena step 0 runs again. */
void cam_mode_00_variant0(CamRecord *cam)
{
    Vec3 diff;
    Vec3 view;
    Vec3 to_a;
    Vec3 to_b;
    signed char pass[1];
    int *lim;
    float ground;
    float aspect;
    float dist;
    float cos_a;
    float cos_b;
    float k;
    int turn;

    lim = g_cam_yaw_limits[g_stage_id.v];
    switch (CAM_ST(cam)[3]) {
    case 0:
        CAM_ST(cam)[3]++;
        CAM_ST(cam)[4] = CAM_ST(cam)[5] = 0;
        diff.x = g_players[1].pos.x - g_players[0].pos.x;
        diff.z = g_players[1].pos.z - g_players[0].pos.z;
        diff.y = ABSD(g_players[0].pos.y, g_players[1].pos.y) + 170.0f;
        diff.x = (g_players[1].pos.x + g_players[0].pos.x) / 2.0f;
        diff.y = 0.0f;
        diff.z = (g_players[1].pos.z + g_players[0].pos.z) / 2.0f;
        if (diff.z == 0.0f)
            diff.z = 9.99999997e-07f;
        cam->yaw[0] = math_atan2_angle16(diff.x, diff.z);
        cam->yaw[0] &= ANGLE_MASK;
        for (pass[0] = 0; pass[0] < 5; pass[0]++) {
            if (cam->yaw[0] >= *lim) {
                lim++;
                cam->yaw[0] = *lim;
                break;
            } else
                lim += 2;
        }
        cam->yaw[2] = 0;
        g_cam_stray_frames = 0;
    case 1:
        cam->yaw[1] &= ANGLE_MASK;
        turn = cam->yaw[0] - cam->yaw[1];
        turn &= ANGLE_MASK;
        if (turn > ANGLE_180)
            turn -= ANGLE_360;
        else if (turn < -ANGLE_180)
            turn += ANGLE_360;
        cam->yaw[1] += turn / 10;
        cam->yaw[1] &= ANGLE_MASK;
        diff.x = g_players[1].pos.x - g_players[0].pos.x;
        diff.z = g_players[1].pos.z - g_players[0].pos.z;
        diff.y = ABSD(g_players[0].pos.y, g_players[1].pos.y) + 170.0f;
        cam->dist[0] = math_signed_sqrt(diff.x * diff.x + diff.z * diff.z);
        cam->dist[0] += (float)(g_cam_chara_radius[g_players[0].chara] +
                                g_cam_chara_radius[g_players[1].chara]);
        cam->dist[0] += 300.0f;
        aspect = 1.0f;
        cam->dist[0] = cam->dist[0] / 2.0f * cam->screen_w / (cam->view_w / 2.0f * aspect);
        dist = diff.y / 2.0f * cam->screen_w / (cam->view_h / 2.0f * 0.799999952f);
        if (dist > cam->dist[0])
            cam->dist[0] = dist;
        if (600.0f > cam->dist[0])
            cam->dist[0] = 600.0f;
        cam->elev[0] = ANGLE_15;
        view.x = g_players[1].pos.x - g_players[0].pos.x;
        view.y = g_players[1].ground_height - g_players[0].ground_height;
        view.z = g_players[1].pos.z - g_players[0].pos.z;
        ground = math_signed_sqrt(view.x * view.x + view.z * view.z);
        view.x = cam->eye[1].x - cam->look[1].x;
        view.y = 0.0f;
        view.z = cam->eye[1].z - cam->look[1].z;
        to_a.x = g_players[0].pos.x - cam->look[1].x;
        to_a.y = 0.0f;
        to_a.z = g_players[0].pos.z - cam->look[1].z;
        to_b.x = g_players[1].pos.x - cam->look[1].x;
        to_b.y = 0.0f;
        to_b.z = g_players[1].pos.z - cam->look[1].z;
        cos_a = math_vec2_cos_between(view.x, view.z, to_a.x, to_a.z);
        cos_b = math_vec2_cos_between(view.x, view.z, to_b.x, to_b.z);
        if (0.0f > cos_a)
            cos_a *= -1.0f;
        if (0.0f > cos_b)
            cos_b *= -1.0f;
        if (cos_a > cos_b)
            cos_a = cos_b;
        if (cos_a >= 0.785398066f) {
            cam->dist[0] += cam->dist[0] * cos_a * 0.149999991f;
            if (ground <= 400.0f)
                cam->elev[0] = ANGLE_25;
        }
        if (cam->dist[0] < cam->dist[1]) {
            if (ABSD(cam->dist[0], cam->dist[1]) > 16.0f) {
                float *now, *goal;
                now = &cam->dist[1];
                goal = &cam->dist[0];
                *now += (*goal - *now) / 10.0f;
            }
        } else {
            if (ABSD(cam->dist[0], cam->dist[1]) > 16.0f) {
                float *now;
                now = &cam->dist[1];
                *now += (cam->dist[0] - *now) / 10.0f;
            }
        }
        cam->pitch[0] = (int)((1.0f - cos_a) * 4369.0f +
                              cos_a * ((-cam->dist[0] + 1696.79980f) / 1696.79980f) * 2730.0f);
        cam->pitch[1] += (cam->pitch[0] - cam->pitch[1]) / 4;
        {
            int *now;
            int old;
            now = &cam->elev[1];
            old = *now;
            *now += (short)(cam->elev[0] >= old ? cam->elev[0] - old : cam->elev[0] - old) / 16;
        }
        k = cam->dist[1] * math_cos_angle16(cam->elev[1]);
        cam->look[0].x = (g_players[0].pos.x + g_players[1].pos.x) * 0.5f;
        cam->look[0].z = (g_players[0].pos.z + g_players[1].pos.z) * 0.5f;
        if (ABSD(cam->look[0].x, cam->look[1].x) > 0.0698131621f) {
            float *now, *goal;
            now = &cam->look[1].x;
            goal = &cam->look[0].x;
            *now += (*goal - *now) / 8.0f;
        }
        if (ABSD(cam->look[0].z, cam->look[1].z) > 0.0698131621f)
            cam->look[1].z += (cam->look[0].z - cam->look[1].z) / 8.0f;
        cam->look[0].y = (g_players[0].pos.y + g_players[1].pos.y + 200.0f) * 0.5f;
        if (ABSD(cam->look[0].y, cam->look[1].y) > 10.0f)
            cam->look[1].y += (short)(cam->look[0].y - cam->look[1].y) / 8;
        cam->eye[0].y = cam->look[1].y + math_tan_angle16(cam->elev[1]) * cam->dist[1];
        if (g_stage_id.v == 1 || g_stage_id.v == 8) {
            if ((500.0f > g_players[0].pos.y || 500.0f > g_players[1].pos.y) &&
                cam->eye[0].y > 500.0f)
                cam->eye[0].y = 500.0f;
        } else if (cam->eye[0].y > 500.0f) {
            cam->eye[0].y = 500.0f;
        }
        cam->eye[1].y += (cam->eye[0].y - cam->eye[1].y) / 20.0f;
        cam->eye[1].x = cam->look[1].x + k * math_sin_angle16(cam->yaw[1]);
        cam->eye[1].z = cam->look[1].z + k * math_cos_angle16(cam->yaw[1]);
        k = cam->dist[1] * math_cos_angle16(cam->elev[1]);
        view.x = cam->look[1].x + k * math_sin_angle16(cam->yaw[0]);
        view.z = cam->look[1].z + k * math_cos_angle16(cam->yaw[0]);
        if (view.x > 800.0f || view.x < -800.0f || view.z > 800.0f || view.z < -800.0f) {
            view.x = (g_players[1].pos.x + g_players[0].pos.x) / 2.0f;
            view.z = (g_players[1].pos.z + g_players[0].pos.z) / 2.0f;
            dist = math_signed_sqrt(view.x * view.x + view.z * view.z);
            if (dist > 100.0f) {
                g_cam_stray_frames++;
                if (g_cam_stray_frames > 20) {
                    CAM_ST(cam)[3] = CAM_ST(cam)[4] = CAM_ST(cam)[5] = 0;
                }
            }
        } else {
            g_cam_stray_frames = 0;
        }
        cam->roll[0] = 0;
        cam->roll[1] += (short)(cam->roll[0] - cam->roll[1]) / 10;
        break;
    }
    cam_publish_heading(cam);
}

/* View over the shoulder of the player's fighter in the last fight: the eye is 900 units behind it, on the line
   through both heads. The nearer they are, the slower the eye turns. */
void cam_mode_00_variant1(CamRecord *cam)
{
    Vec3 dir;
    Vec3 eye;
    Vec3 look;
    char focus;
    float dist;
    float zoom;

    focus = g_cam_focus_player - 1 ? 1 : 0;
    eye.x = g_players[focus].pos.x;
    eye.z = g_players[focus].pos.z;
    eye.y = g_players[focus].pos.y + 210.0f;
    look.x = g_players[1 - focus].pos.x;
    look.z = g_players[1 - focus].pos.z;
    look.y = g_players[1 - focus].pos.y + 200.0f;
    dir.x = eye.x - look.x;
    dir.z = eye.z - look.z;
    dir.y = eye.y - look.y;
    if (dir.x == 0.0f && dir.z == 0.0f && dir.y == 0.0f) {
        dir.x = dir.z = dir.y = 9.99999975e-05f;
    }
    math_vec3_normalize_fast(&dir);
    eye.x += dir.x * 900.0f;
    eye.z += dir.z * 900.0f;
    eye.y += dir.y * 900.0f;
    if (eye.y < 0.0f)
        eye.y = 0.0f;
    dist = math_signed_sqrt(
        (g_players[0].pos.x - g_players[1].pos.x) * (g_players[0].pos.x - g_players[1].pos.x) +
        (g_players[0].pos.z - g_players[1].pos.z) * (g_players[0].pos.z - g_players[1].pos.z));
    cam->point_a = look;
    cam->point_b = eye;
    cam->target_a = &cam->point_a;
    cam->target_b = &cam->point_b;
    cam->key = g_cam_key_v1;
    zoom = 10000.0f / dist;
    if (zoom < 10.0f)
        zoom = 10.0f;
    if (zoom > 100.0f)
        zoom = 100.0f;
    cam->key.u.point.eye_div[0] = cam->key.u.point.eye_div[2] = (short)zoom;
    cam_compute_follow(cam, &cam->key);
    cam_publish_heading(cam);
}

/* The same view, closer (500 units), for the extra mode; it never looks up at the opponent. */
void cam_mode_00_variant3(CamRecord *cam)
{
    Vec3 dir;
    Vec3 eye;
    Vec3 look;
    char focus;
    float dist;
    float zoom;

    focus = g_cam_focus_player - 1 == 0 ? 0 : 1;
    eye.x = g_players[focus].pos.x;
    eye.z = g_players[focus].pos.z;
    eye.y = g_players[focus].pos.y + 230.0f;
    look.x = g_players[1 - focus].pos.x;
    look.z = g_players[1 - focus].pos.z;
    look.y = g_players[1 - focus].pos.y + 200.0f;
    if (look.y > eye.y)
        look.y = eye.y;
    dir.x = eye.x - look.x;
    dir.z = eye.z - look.z;
    dir.y = eye.y - look.y;
    if (dir.x == 0.0f && dir.z == 0.0f && dir.y == 0.0f) {
        dir.x = dir.z = dir.y = 9.99999975e-05f;
    }
    math_vec3_normalize_fast(&dir);
    eye.x += dir.x * 500.0f;
    eye.z += dir.z * 500.0f;
    eye.y += dir.y * 500.0f;
    if (eye.y < 0.0f)
        eye.y = 0.0f;
    dist = math_signed_sqrt(
        (g_players[0].pos.x - g_players[1].pos.x) * (g_players[0].pos.x - g_players[1].pos.x) +
        (g_players[0].pos.z - g_players[1].pos.z) * (g_players[0].pos.z - g_players[1].pos.z));
    cam->point_a = look;
    cam->point_b = eye;
    cam->target_a = &cam->point_a;
    cam->target_b = &cam->point_b;
    cam->key = g_cam_key_v3;
    if (dist < 500.0f) {
        zoom = 10000.0f / dist;
        if (zoom < 10.0f)
            zoom = 10.0f;
        if (zoom > 100.0f)
            zoom = 100.0f;
    } else {
        zoom = 10.0f;
    }
    cam->key.u.point.eye_div[0] = cam->key.u.point.eye_div[2] = (short)zoom;
    cam_compute_follow(cam, &cam->key);
    cam_publish_heading(cam);
}
