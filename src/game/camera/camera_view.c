/* @unit 0c0d80d4-0c0d8f10 -macsave=1 -extra=a=400 */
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
    signed char state
        [5]; /* 0x001 [1] mode 0..28, [2] argument, [3] step of the handler, [4] step of the script */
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
    signed char active;
    char p01[2];
    signed char id; /* 0x0003 */
    signed char chara; /* 0x0004 */
    char p05[0x20 - 5];
    Vec3 pos; /* 0x0020 */
    char p2c[0x72D0 - 0x2C];
} Fighter;
typedef struct {
    char p0[37];
    signed char stage; /* 0x25 */
    char p26[71 - 38];
    unsigned char vs_kind; /* 0x47 */
    char p48[0x171 - 0x48];
    signed char f171; /* 0x171 */
    signed char f172; /* 0x172 */
} GameState;
extern GameState g_game_state;
extern Fighter g_players[2];
extern CamRecord g_cam_records[2];
extern signed char g_cam_split_flag;
extern int g_cam_yaw16;
extern Vec3 g_cam_forward_xz;
extern int g_cam_chara_radius[];
extern signed char g_301c;
extern signed char g_cam_view_flag;
extern void cam_mode_01(CamRecord *c);
extern void cam_mode_02(CamRecord *c);
extern void cam_mode_03(CamRecord *c);
extern void cam_mode_04(CamRecord *c);
extern void cam_mode_05(CamRecord *c);
extern void cam_mode_06(CamRecord *c);
extern void cam_mode_07(CamRecord *c);
extern void cam_mode_08_09(CamRecord *c);
extern void cam_mode_10(CamRecord *c);
extern void cam_mode_13(CamRecord *c);
extern void cam_mode_14(CamRecord *c);
extern void cam_mode_15(CamRecord *c);
extern void cam_mode_16(CamRecord *c);
extern void cam_mode_17(CamRecord *c);
extern void cam_mode_18(CamRecord *c);
extern void cam_mode_20(CamRecord *c);
extern void cam_mode_21(CamRecord *c);
extern void cam_mode_22(CamRecord *c);
extern void cam_mode_23(CamRecord *c);
extern void cam_mode_24_stage_select(CamRecord *c);
extern void cam_mode_25(CamRecord *c);
extern void cam_mode_26(CamRecord *c);
extern void cam_mode_27_debug_free(CamRecord *c);
extern void cam_mode_28(CamRecord *c);
extern void cam_mode_default(CamRecord *c);
extern void cam_mode_00_variant0(CamRecord *c);
extern void cam_mode_00_variant1(CamRecord *c);
extern void cam_mode_00_variant2(CamRecord *c);
extern void cam_mode_00_variant3(CamRecord *c);
extern void cam_mode_00_variant4(CamRecord *c);
extern void cam_apply_shake(CamRecord *c, Vec3 *eye, Vec3 *look);
extern void cam_mode_19(CamRecord *c);
extern float math_signed_sqrt(float x);
extern float math_cos_angle16(int angle);
extern float math_sin_angle16(int angle);
extern float math_tan_angle16(int angle);
extern int math_atan2_angle16(float x, float z);
extern float math_vec2_cos_between(float ax, float az, float bx, float bz);
extern void nlProjectScreen(Vec3 *point, float *screen);
extern void nlUnitMatrix(void);
extern void nlLookAt(Vec3 *, Vec3 *, int);
extern void nlInvertMatrix(void *);
extern void nlStoreMatrix(void *);
extern void nlSelectMatrixStack(int);
extern void *memset(void *, int, unsigned int);
extern void cam_mode_11_12(CamRecord *c);

void cam_publish_active_position(char index)
{
    if (g_cam_split_flag) {
        g_cam_forward_xz = g_cam_records[index].heading_dir;
        g_cam_yaw16 = g_cam_records[index].heading;
    } else {
        g_cam_forward_xz = g_cam_records[0].heading_dir;
        g_cam_yaw16 = g_cam_records[0].heading;
    }
}

void cam_calc_fighter_dir(CamRecord *c)
{
    float dz, dy, dx;
    float len;

    c->fighter_dir.x = g_players[1 - c->index].pos.x - g_players[c->index].pos.x;
    c->fighter_dir.y = g_players[1 - c->index].pos.y - g_players[c->index].pos.y;
    c->fighter_dir.z = g_players[1 - c->index].pos.z - g_players[c->index].pos.z;
    len = math_signed_sqrt((dx = c->fighter_dir.x) * dx + (dy = c->fighter_dir.y) * dy +
                           (dz = c->fighter_dir.z) * dz);
    if (len == 0.0f) {
        len = 9.99999975e-06f;
    }
    c->fighter_dir.x /= len;
    c->fighter_dir.y /= len;
    c->fighter_dir.z /= len;
}

void cam_calc_side_of_targets(CamRecord *c)
{
    Vec3 point;
    Vec3 unused;
    float screen_a[2];
    float screen_b[2];

    point = g_players[0].pos;
    nlProjectScreen(&point, screen_a);
    point = g_players[1].pos;
    nlProjectScreen(&point, screen_b);
    if (screen_a[0] < screen_b[0]) {
        c->side = 0;
    } else {
        c->side = 1;
    }
}

void cam_publish_heading(CamRecord *c)
{
    float dx, dz;
    float len;

    if (c->side) {
        dx = g_players[0].pos.x - g_players[1].pos.x;
        dz = g_players[0].pos.z - g_players[1].pos.z;
    } else {
        dx = g_players[1].pos.x - g_players[0].pos.x;
        dz = g_players[1].pos.z - g_players[0].pos.z;
    }
    len = math_signed_sqrt(dx * dx + dz * dz);
    if (len == 0.0f) {
        len = 9.99999997e-07f;
    }
    c->fighter_dir.x = dx / len;
    c->fighter_dir.z = dz / len;
    c->heading = c->yaw[CAM_CUR];
    c->heading &= 0xFFFF;
    c->heading_dir.x = math_sin_angle16(c->heading);
    c->heading_dir.z = math_cos_angle16(c->heading);
}

void cam_init_records(void)
{
    int i;
    int unused[5];

    for (i = 0; i < 2; i++) {
        memset(&g_cam_records[i], 0, sizeof(CamRecord));
        g_cam_records[i].index = i;
        g_cam_records[i].screen_w = 640.0f;
        g_cam_records[i].view_w = 640.0f;
        g_cam_records[i].view_h = 480.0f;
        g_cam_records[i].center_x = 320.0f;
        g_cam_records[i].center_y = 240.0f;
    }
}

int cam_select_mode0_variant(CamRecord *c)
{
    int variant;
    int kind;
    int stage;

    if (g_301c == 0) {
        kind = g_game_state.vs_kind;
        if (kind == 3 || kind == 3) {
            variant = 0;
        } else {
            stage = g_game_state.stage;
            if (g_game_state.f171 == 0) {
                if (stage == 10) {
                    variant = 1;
                } else {
                    variant = 0;
                }
            } else {
                if (stage == 10) {
                    variant = 1;
                } else {
                    variant = 3;
                }
            }
        }
    } else {
        if (g_game_state.f172) {
            if (g_players[c->index].chara == 10) {
                variant = 2;
            } else {
                variant = 4;
            }
        } else {
            variant = 0;
        }
    }
    return variant;
}

void cam_update_by_mode(CamRecord *c)
{
    switch (c->state[1]) {
    case 0:
        cam_calc_fighter_dir(c);
        cam_calc_side_of_targets(c);
        switch (cam_select_mode0_variant(c)) {
        case 0:
        default:
            cam_mode_00_variant0(c);
            break;
        case 1:
            cam_mode_00_variant1(c);
            break;
        case 2:
            cam_mode_00_variant2(c);
            break;
        case 3:
            cam_mode_00_variant3(c);
            break;
        case 4:
            cam_mode_00_variant4(c);
            break;
        }
        break;
    case 1:
        cam_calc_fighter_dir(c);
        cam_calc_side_of_targets(c);
        cam_mode_01(c);
        break;
    case 2:
        cam_mode_02(c);
        break;
    case 3:
        cam_calc_fighter_dir(c);
        cam_calc_side_of_targets(c);
        cam_mode_03(c);
        cam_publish_heading(c);
        break;
    case 4:
        cam_calc_fighter_dir(c);
        cam_calc_side_of_targets(c);
        cam_mode_04(c);
        cam_publish_heading(c);
        break;
    case 5:
        cam_calc_fighter_dir(c);
        cam_calc_side_of_targets(c);
        cam_mode_05(c);
        break;
    case 6:
        cam_calc_fighter_dir(c);
        cam_calc_side_of_targets(c);
        cam_mode_06(c);
        break;
    case 16:
        cam_calc_fighter_dir(c);
        cam_calc_side_of_targets(c);
        cam_mode_16(c);
        break;
    case 8:
    case 9:
        cam_calc_fighter_dir(c);
        cam_calc_side_of_targets(c);
        cam_mode_08_09(c);
        break;
    case 10:
        cam_calc_fighter_dir(c);
        cam_calc_side_of_targets(c);
        cam_mode_10(c);
        break;
    case 11:
    case 12:
        cam_calc_fighter_dir(c);
        cam_calc_side_of_targets(c);
        cam_mode_11_12(c);
        break;
    case 14:
        cam_calc_fighter_dir(c);
        cam_calc_side_of_targets(c);
        cam_mode_14(c);
        break;
    case 13:
        cam_calc_fighter_dir(c);
        cam_calc_side_of_targets(c);
        cam_mode_13(c);
        break;
    case 15:
        cam_calc_fighter_dir(c);
        cam_calc_side_of_targets(c);
        cam_mode_15(c);
        break;
    case 17:
        cam_calc_fighter_dir(c);
        cam_calc_side_of_targets(c);
        cam_mode_17(c);
        break;
    case 21:
        cam_calc_fighter_dir(c);
        cam_calc_side_of_targets(c);
        cam_mode_21(c);
        cam_publish_heading(c);
        break;
    case 22:
        cam_calc_fighter_dir(c);
        cam_calc_side_of_targets(c);
        cam_mode_22(c);
        cam_publish_heading(c);
        break;
    case 23:
        cam_mode_23(c);
        break;
    case 24:
        cam_mode_24_stage_select(c);
        break;
    case 25:
        cam_mode_25(c);
        break;
    case 26:
        cam_mode_26(c);
        break;
    case 19:
        cam_calc_fighter_dir(c);
        cam_calc_side_of_targets(c);
        cam_mode_19(c);
        cam_publish_heading(c);
        break;
    case 20:
        cam_calc_fighter_dir(c);
        cam_calc_side_of_targets(c);
        cam_mode_20(c);
        cam_publish_heading(c);
        break;
    case 18:
        cam_calc_fighter_dir(c);
        cam_calc_side_of_targets(c);
        cam_mode_18(c);
        break;
    case 7:
        cam_calc_fighter_dir(c);
        cam_calc_side_of_targets(c);
        cam_mode_07(c);
        break;
    case 27:
        cam_calc_fighter_dir(c);
        cam_calc_side_of_targets(c);
        cam_mode_27_debug_free(c);
        cam_publish_heading(c);
        break;
    case 28:
        cam_mode_28(c);
        break;
    default:
        cam_mode_default(c);
        break;
    }
}

void cam_set_view_matrix(CamRecord *c)
{
    Vec3 eye;
    Vec3 target;

    cam_update_by_mode(c);
    eye = c->eye[CAM_CUR];
    target = c->look[CAM_CUR];
    cam_apply_shake(c, &eye, &target);
    nlSelectMatrixStack(2);
    nlUnitMatrix();
    nlLookAt(&eye, &target, c->roll[CAM_CUR]);
    nlStoreMatrix(c->inv_matrix);
    nlStoreMatrix(c->matrix);
    nlInvertMatrix(c->inv_matrix);
    nlSelectMatrixStack(1);
}

void cam_update_view_matrices(void)
{
    int i;

    if (g_cam_split_flag) {
        for (i = 0; i < 2; i++) {
            cam_set_view_matrix(&g_cam_records[i]);
        }
        return;
    }
    cam_set_view_matrix(g_cam_records);
}

#define ABS_DIFF(a, b) ((a) - (b) < 0.0f ? (b) - (a) : (a) - (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* 0c0d87f2: empty function (rts; nop), not listed in functions.txt */
void cam_view_noop_hook(void)
{
}

void cam_mode_11_12(CamRecord *c)
{
    Vec3 view;
    Vec3 to_a;
    Vec3 to_b;
    Vec3 v;
    float dx, dz;
    float ca, cb, k, h, y;
    int ang, goal, d;
    int e1;
    int near, t, e;
    int *ip, *iq;
    float *fq;
    Vec3 *vp;
    Fighter *fa;
    Fighter *fb;
    float *p;
    float *fp;
    Vec3 *vq;
    int *jp;
    int *kp;
    float *dist_q;
    float *dist_p;
    int *pitch_p;
    Vec3 *look_p;
    Vec3 *eye_q;
    int *roll_p;

    v.x = g_players[1].pos.x - g_players[0].pos.x;
    v.z = g_players[1].pos.z - g_players[0].pos.z;
    v.y = ABS_DIFF(g_players[0].pos.y, g_players[1].pos.y) + 170.0f;
    c->dist[CAM_GOAL] = math_signed_sqrt((dx = v.x) * dx + (dz = v.z) * dz);
    c->dist[CAM_GOAL] +=
        (float)(g_cam_chara_radius[g_players[0].chara] + g_cam_chara_radius[g_players[1].chara]);
    k = c->dist[CAM_GOAL] * 0.100000024f / 1500.0f + 0.899999976f;
    if (k > 1.0f) {
        k = 1.0f;
    }
    c->dist[CAM_GOAL] = c->dist[CAM_GOAL] / 2.0f * c->screen_w / (c->view_w / 2.0f * k);
    h = v.y / 2.0f * c->screen_w / (c->view_h / 2.0f * 0.79999995f);
    if (h > c->dist[CAM_GOAL]) {
        c->dist[CAM_GOAL] = h;
    }
    if (c->dist[CAM_GOAL] < 600.0f) {
        c->dist[CAM_GOAL] = 600.0f;
    }
    c->elev[CAM_GOAL] = 2730;
    view.x = c->eye[CAM_CUR].x - c->look[CAM_CUR].x;
    view.y = 0.0f;
    view.z = c->eye[CAM_CUR].z - c->look[CAM_CUR].z;
    to_a.x = g_players[0].pos.x - c->look[CAM_CUR].x;
    to_a.y = 0.0f;
    to_a.z = g_players[0].pos.z - c->look[CAM_CUR].z;
    to_b.x = g_players[1].pos.x - c->look[CAM_CUR].x;
    to_b.y = 0.0f;
    to_b.z = g_players[1].pos.z - c->look[CAM_CUR].z;
    ca = math_vec2_cos_between(view.x, view.z, to_a.x, to_a.z);
    cb = math_vec2_cos_between(view.x, view.z, to_b.x, to_b.z);
    if (ca < 0.0f) {
        ca *= -1.0f;
    }
    if (cb < 0.0f) {
        cb *= -1.0f;
    }
    if (ca > cb) {
        ca = cb;
    }
    if (ca > 0.79999995f) {
        c->elev[CAM_GOAL] += 910;
        c->dist[CAM_GOAL] += 32.0f;
    }
    near = c->dist[CAM_GOAL] < c->dist[CAM_CUR];
    if (near) {
        if (ABS_DIFF(c->dist[CAM_GOAL], c->dist[CAM_CUR]) > 16.0f) {
            dist_p = &c->dist[CAM_GOAL];
            dist_q = dist_p + 1;
            dist_q[0] += (dist_p[0] - dist_q[0]) / 32.0f;
        }
    } else {
        if (ABS_DIFF(c->dist[CAM_GOAL], c->dist[CAM_CUR]) > 16.0f) {
            dist_p = c->dist;
            dist_p[1] += (dist_p[0] - dist_p[1]) / 2.0f;
        }
    }
    if (v.z == 0.0f) {
        v.z = 9.99999997e-07f;
    }
    ang = math_atan2_angle16(v.x, v.z);
    if (0U) {
        c->yaw[0] = -c->yaw[0];
    }
    c->yaw[CAM_GOAL] = (unsigned short)(ang - c->yaw[CAM_CUR] + 0x4000);
    if (c->yaw[CAM_GOAL] < 0x4000 || c->yaw[CAM_GOAL] > 0xC000) {
        c->yaw[CAM_GOAL] = ang + 0x4000;
    } else {
        c->yaw[CAM_GOAL] = ang + 0xC000;
    }
    goal = (unsigned short)c->yaw[CAM_GOAL];
    if (c->yaw[CAM_GOAL] - c->yaw[CAM_CUR] > 0x8000) {
        c->yaw[CAM_GOAL] -= 0x10000;
    }
    if (c->yaw[CAM_GOAL] - c->yaw[CAM_CUR] < -0x8000) {
        c->yaw[CAM_GOAL] += 0x10000;
    }
    t = c->yaw[CAM_CUR];
    d = goal - t;
    if (d < 0) {
        d = t - goal;
    }
    if (0U) {
        t = 0;
    }
    if (d < 2730 || d > 13653) {
        d = (int)((float)(c->yaw[CAM_GOAL] - c->yaw[CAM_CUR]) / 100.0f);
    } else {
        d = (goal - c->yaw[CAM_CUR] < 0 ? -1 : 1) * 81;
    }
    c->yaw[CAM_CUR] += d;
    c->yaw[CAM_CUR] &= 0xFFFF;
    c->pitch[CAM_GOAL] = 4369;
    pitch_p = c->pitch;
    pitch_p[1] += (pitch_p[0] - pitch_p[1]) / 4;
    jp = c->elev;
    kp = jp + 1;
    e1 = *kp;
    if (0U) {
        jp++;
        e1++;
        e1++;
        e1++;
    }
    kp[0] += ((jp[0] >= e1) ? (short)(jp[0] - e1) : (short)(jp[0] - e1)) / 16;
    k = c->dist[CAM_CUR] * math_cos_angle16(c->elev[CAM_CUR]);
    fa = g_players;
    fb = g_players + 1;
    if (0U) {
        fa += 1;
    }
    c->look[CAM_GOAL].x = (fa->pos.x + fb->pos.x) / 2.0f;
    c->look[CAM_GOAL].z = (fa->pos.z + fb->pos.z) / 2.0f;
    if (ABS_DIFF(c->look[CAM_GOAL].x, c->look[CAM_CUR].x) > 0.0698131621f) {
        look_p = c->look;
        look_p[1].x += (look_p[0].x - look_p[1].x) / 8.0f;
    }
    if (ABS_DIFF(c->look[CAM_GOAL].z, c->look[CAM_CUR].z) > 0.0698131621f) {
        c->look[CAM_CUR].z += (c->look[CAM_GOAL].z - c->look[CAM_CUR].z) / 8.0f;
    }
    c->look[CAM_GOAL].y = k * math_tan_angle16(c->pitch[CAM_CUR]);
    y = g_players[1].pos.y > g_players[0].pos.y ? g_players[0].pos.y : g_players[1].pos.y;
    if (y > 200.0f) {
        c->look[CAM_GOAL].y += y;
    }
    y = g_players[1].pos.y < g_players[0].pos.y ? g_players[0].pos.y : g_players[1].pos.y;
    if (y > c->look[CAM_GOAL].y + 0.0f) {
        c->look[CAM_GOAL].y += y - c->look[CAM_GOAL].y - 0.0f;
    }
    if (ABS_DIFF(c->look[CAM_GOAL].y, c->look[CAM_CUR].y) > 10.0f) {
        look_p = c->look;
        look_p[1].y += (float)((short)(look_p[0].y - look_p[1].y) / 8);
    }
    c->eye[CAM_GOAL].y = c->look[CAM_CUR].y + math_sin_angle16(c->elev[CAM_CUR]) * c->dist[CAM_CUR];
    eye_q = &c->eye[CAM_CUR];
    eye_q[0].y += (c->eye[CAM_GOAL].y - eye_q[0].y) / 4.0f;
    c->eye[CAM_CUR].x = c->look[CAM_CUR].x + k * math_sin_angle16(c->yaw[CAM_CUR]);
    c->eye[CAM_CUR].z = c->look[CAM_CUR].z + k * math_cos_angle16(c->yaw[CAM_CUR]);
    c->roll[CAM_GOAL] = 0;
    roll_p = c->roll;
    roll_p[1] += (short)(roll_p[0] - roll_p[1]) / 10;
    cam_publish_heading(c);
}

void cam_set_priority(int index, char priority)
{
    g_cam_records[index].priority = priority;
}

int cam_request_mode(int mode, char target, unsigned char priority)
{

    if (priority >= g_cam_records[0].priority) {
        g_cam_records[0].state[1] = mode;
        g_cam_records[0].state[2] = g_cam_records[0].state[3] = g_cam_records[0].state[4] = 0;
        g_cam_records[0].key_sub = 0;
        g_cam_records[0].priority = priority;
        g_cam_records[0].target = target;
        g_cam_records[0].target_a = &g_players[target].pos;
        g_cam_records[0].target_b = &g_players[target == 0].pos;
        return 1;
    }
    return 0;
}
