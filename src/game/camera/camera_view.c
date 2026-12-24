/* @unit 0c0d80d4-0c0d8f10 -macsave=1 -extra=a=400 */
/* Camera frame: runs the mode of each record, builds the view matrices and publishes the camera heading that turns
   the stick into world directions. A record follows a goal: [CAM_GOAL] is where it should be, [CAM_CUR] where it
   is. */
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
    signed char slot; /* 0x0003 */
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

/* Copies heading and forward direction of the record that belongs to a fighter: its own on a split screen, else
   the only one. */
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

/* Unit vector from the record's fighter to the other one. */
void cam_calc_fighter_dir(CamRecord *cam)
{
    float dz, dy, dx;
    float len;

    cam->fighter_dir.x = g_players[1 - cam->index].pos.x - g_players[cam->index].pos.x;
    cam->fighter_dir.y = g_players[1 - cam->index].pos.y - g_players[cam->index].pos.y;
    cam->fighter_dir.z = g_players[1 - cam->index].pos.z - g_players[cam->index].pos.z;
    len = math_signed_sqrt((dx = cam->fighter_dir.x) * dx + (dy = cam->fighter_dir.y) * dy +
                           (dz = cam->fighter_dir.z) * dz);
    if (len == 0.0f) {
        len = 9.99999975e-06f;
    }
    cam->fighter_dir.x /= len;
    cam->fighter_dir.y /= len;
    cam->fighter_dir.z /= len;
}

/* Notes which fighter is on the left of the screen (0 = player 1). */
void cam_calc_side_of_targets(CamRecord *cam)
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
        cam->side = 0;
    } else {
        cam->side = 1;
    }
}

/* Stores the camera yaw as the heading of the record, and the ground direction from the left fighter to the right
   one. */
void cam_publish_heading(CamRecord *cam)
{
    float dx, dz;
    float len;

    if (cam->side) {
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
    cam->fighter_dir.x = dx / len;
    cam->fighter_dir.z = dz / len;
    cam->heading = cam->yaw[CAM_CUR];
    cam->heading &= ANGLE_MASK;
    cam->heading_dir.x = math_sin_angle16(cam->heading);
    cam->heading_dir.z = math_cos_angle16(cam->heading);
}

/* Clears both records and sets a full screen of 640 by 480. */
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

/* Chooses the view of the fight: 0 the normal one, 1 the last boss, 3 the extra mode behind the player, and on the
   split screen 2 for the last boss and 4 for anyone else. */
int cam_select_mode0_variant(CamRecord *cam)
{
    int variant;
    int kind;
    int stage;

    if (g_301c == 0) {
        kind = g_game_state.vs_kind;
        if (kind == SLOT_MASK_BOTH || kind == SLOT_MASK_BOTH) {
            variant = 0;
        } else {
            stage = g_game_state.stage;
            if (g_game_state.f171 == 0) {
                if (stage == STAGE_LAST_BOSS) {
                    variant = 1;
                } else {
                    variant = 0;
                }
            } else {
                if (stage == STAGE_LAST_BOSS) {
                    variant = 1;
                } else {
                    variant = 3;
                }
            }
        }
    } else {
        if (g_game_state.f172) {
            if (g_players[cam->index].chara == CHARA_VALGAS_BOSS) {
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

/* Runs the handler of the camera mode. Most modes first refresh the fighter direction and side; those that keep
   the stick usable also publish their heading at the end. */
void cam_update_by_mode(CamRecord *cam)
{
    switch (cam->state[1]) {
    case 0:
        cam_calc_fighter_dir(cam);
        cam_calc_side_of_targets(cam);
        switch (cam_select_mode0_variant(cam)) {
        case 0:
        default:
            cam_mode_00_variant0(cam);
            break;
        case 1:
            cam_mode_00_variant1(cam);
            break;
        case 2:
            cam_mode_00_variant2(cam);
            break;
        case 3:
            cam_mode_00_variant3(cam);
            break;
        case 4:
            cam_mode_00_variant4(cam);
            break;
        }
        break;
    case 1:
        cam_calc_fighter_dir(cam);
        cam_calc_side_of_targets(cam);
        cam_mode_01(cam);
        break;
    case 2:
        cam_mode_02(cam);
        break;
    case 3:
        cam_calc_fighter_dir(cam);
        cam_calc_side_of_targets(cam);
        cam_mode_03(cam);
        cam_publish_heading(cam);
        break;
    case 4:
        cam_calc_fighter_dir(cam);
        cam_calc_side_of_targets(cam);
        cam_mode_04(cam);
        cam_publish_heading(cam);
        break;
    case 5:
        cam_calc_fighter_dir(cam);
        cam_calc_side_of_targets(cam);
        cam_mode_05(cam);
        break;
    case 6:
        cam_calc_fighter_dir(cam);
        cam_calc_side_of_targets(cam);
        cam_mode_06(cam);
        break;
    case 16:
        cam_calc_fighter_dir(cam);
        cam_calc_side_of_targets(cam);
        cam_mode_16(cam);
        break;
    case 8:
    case 9:
        cam_calc_fighter_dir(cam);
        cam_calc_side_of_targets(cam);
        cam_mode_08_09(cam);
        break;
    case 10:
        cam_calc_fighter_dir(cam);
        cam_calc_side_of_targets(cam);
        cam_mode_10(cam);
        break;
    case 11:
    case 12:
        cam_calc_fighter_dir(cam);
        cam_calc_side_of_targets(cam);
        cam_mode_11_12(cam);
        break;
    case 14:
        cam_calc_fighter_dir(cam);
        cam_calc_side_of_targets(cam);
        cam_mode_14(cam);
        break;
    case 13:
        cam_calc_fighter_dir(cam);
        cam_calc_side_of_targets(cam);
        cam_mode_13(cam);
        break;
    case 15:
        cam_calc_fighter_dir(cam);
        cam_calc_side_of_targets(cam);
        cam_mode_15(cam);
        break;
    case 17:
        cam_calc_fighter_dir(cam);
        cam_calc_side_of_targets(cam);
        cam_mode_17(cam);
        break;
    case 21:
        cam_calc_fighter_dir(cam);
        cam_calc_side_of_targets(cam);
        cam_mode_21(cam);
        cam_publish_heading(cam);
        break;
    case 22:
        cam_calc_fighter_dir(cam);
        cam_calc_side_of_targets(cam);
        cam_mode_22(cam);
        cam_publish_heading(cam);
        break;
    case 23:
        cam_mode_23(cam);
        break;
    case 24:
        cam_mode_24_stage_select(cam);
        break;
    case 25:
        cam_mode_25(cam);
        break;
    case 26:
        cam_mode_26(cam);
        break;
    case 19:
        cam_calc_fighter_dir(cam);
        cam_calc_side_of_targets(cam);
        cam_mode_19(cam);
        cam_publish_heading(cam);
        break;
    case 20:
        cam_calc_fighter_dir(cam);
        cam_calc_side_of_targets(cam);
        cam_mode_20(cam);
        cam_publish_heading(cam);
        break;
    case 18:
        cam_calc_fighter_dir(cam);
        cam_calc_side_of_targets(cam);
        cam_mode_18(cam);
        break;
    case 7:
        cam_calc_fighter_dir(cam);
        cam_calc_side_of_targets(cam);
        cam_mode_07(cam);
        break;
    case 27:
        cam_calc_fighter_dir(cam);
        cam_calc_side_of_targets(cam);
        cam_mode_27_debug_free(cam);
        cam_publish_heading(cam);
        break;
    case 28:
        cam_mode_28(cam);
        break;
    default:
        cam_mode_default(cam);
        break;
    }
}

/* One camera frame: mode, shake, then the look-at matrix and its inverse. */
void cam_set_view_matrix(CamRecord *cam)
{
    Vec3 eye;
    Vec3 target;

    cam_update_by_mode(cam);
    eye = cam->eye[CAM_CUR];
    target = cam->look[CAM_CUR];
    cam_apply_shake(cam, &eye, &target);
    nlSelectMatrixStack(2);
    nlUnitMatrix();
    nlLookAt(&eye, &target, cam->roll[CAM_CUR]);
    nlStoreMatrix(cam->inv_matrix);
    nlStoreMatrix(cam->matrix);
    nlInvertMatrix(cam->inv_matrix);
    nlSelectMatrixStack(1);
}

/* Updates one record, or both on a split screen. */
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

/* Side view of both fighters. The distance goal comes from the width and height of the pair (at least 600), the
   yaw goal is square to the line between them, on the side where the camera is already. The yaw turns 81 units a
   frame (half a degree) while it is far off and slower near the goal; look-at point, elevation and eye move a
   fixed fraction of the way. */
void cam_mode_11_12(CamRecord *cam)
{
    Vec3 view;
    Vec3 to_a;
    Vec3 to_b;
    Vec3 diff;
    float dx, dz;
    float cos_a, cos_b, k, height_dist, y;
    int angle, goal, turn;
    int elev_now;
    int near, yaw_now, unused_int;
    int *unused_int_a, *unused_int_b;
    float *unused_float_c;
    Vec3 *unused_vec_a;
    Fighter *fighter_a;
    Fighter *fighter_b;
    float *unused_float_a;
    float *unused_float_b;
    Vec3 *unused_vec_b;
    int *elev_goal;
    int *elev_cur;
    float *dist_q;
    float *dist_p;
    int *pitch_p;
    Vec3 *look_p;
    Vec3 *eye_q;
    int *roll_p;

    diff.x = g_players[1].pos.x - g_players[0].pos.x;
    diff.z = g_players[1].pos.z - g_players[0].pos.z;
    diff.y = ABS_DIFF(g_players[0].pos.y, g_players[1].pos.y) + 170.0f;
    cam->dist[CAM_GOAL] = math_signed_sqrt((dx = diff.x) * dx + (dz = diff.z) * dz);
    cam->dist[CAM_GOAL] +=
        (float)(g_cam_chara_radius[g_players[0].chara] + g_cam_chara_radius[g_players[1].chara]);
    k = cam->dist[CAM_GOAL] * 0.100000024f / 1500.0f + 0.899999976f;
    if (k > 1.0f) {
        k = 1.0f;
    }
    cam->dist[CAM_GOAL] = cam->dist[CAM_GOAL] / 2.0f * cam->screen_w / (cam->view_w / 2.0f * k);
    height_dist = diff.y / 2.0f * cam->screen_w / (cam->view_h / 2.0f * 0.79999995f);
    if (height_dist > cam->dist[CAM_GOAL]) {
        cam->dist[CAM_GOAL] = height_dist;
    }
    if (cam->dist[CAM_GOAL] < 600.0f) {
        cam->dist[CAM_GOAL] = 600.0f;
    }
    cam->elev[CAM_GOAL] = ANGLE_15;
    view.x = cam->eye[CAM_CUR].x - cam->look[CAM_CUR].x;
    view.y = 0.0f;
    view.z = cam->eye[CAM_CUR].z - cam->look[CAM_CUR].z;
    to_a.x = g_players[0].pos.x - cam->look[CAM_CUR].x;
    to_a.y = 0.0f;
    to_a.z = g_players[0].pos.z - cam->look[CAM_CUR].z;
    to_b.x = g_players[1].pos.x - cam->look[CAM_CUR].x;
    to_b.y = 0.0f;
    to_b.z = g_players[1].pos.z - cam->look[CAM_CUR].z;
    cos_a = math_vec2_cos_between(view.x, view.z, to_a.x, to_a.z);
    cos_b = math_vec2_cos_between(view.x, view.z, to_b.x, to_b.z);
    if (cos_a < 0.0f) {
        cos_a *= -1.0f;
    }
    if (cos_b < 0.0f) {
        cos_b *= -1.0f;
    }
    if (cos_a > cos_b) {
        cos_a = cos_b;
    }
    if (cos_a > 0.79999995f) {
        cam->elev[CAM_GOAL] += ANGLE_5;
        cam->dist[CAM_GOAL] += 32.0f;
    }
    near = cam->dist[CAM_GOAL] < cam->dist[CAM_CUR];
    if (near) {
        if (ABS_DIFF(cam->dist[CAM_GOAL], cam->dist[CAM_CUR]) > 16.0f) {
            dist_p = &cam->dist[CAM_GOAL];
            dist_q = dist_p + 1;
            dist_q[0] += (dist_p[0] - dist_q[0]) / 32.0f;
        }
    } else {
        if (ABS_DIFF(cam->dist[CAM_GOAL], cam->dist[CAM_CUR]) > 16.0f) {
            dist_p = cam->dist;
            dist_p[1] += (dist_p[0] - dist_p[1]) / 2.0f;
        }
    }
    if (diff.z == 0.0f) {
        diff.z = 9.99999997e-07f;
    }
    angle = math_atan2_angle16(diff.x, diff.z);
    if (0U) { /* no effect: steers SHC's registers */
        cam->yaw[0] = -cam->yaw[0];
    }
    cam->yaw[CAM_GOAL] = (unsigned short)(angle - cam->yaw[CAM_CUR] + ANGLE_90);
    if (cam->yaw[CAM_GOAL] < ANGLE_90 || cam->yaw[CAM_GOAL] > ANGLE_270) {
        cam->yaw[CAM_GOAL] = angle + ANGLE_90;
    } else {
        cam->yaw[CAM_GOAL] = angle + ANGLE_270;
    }
    goal = (unsigned short)cam->yaw[CAM_GOAL];
    if (cam->yaw[CAM_GOAL] - cam->yaw[CAM_CUR] > ANGLE_180) {
        cam->yaw[CAM_GOAL] -= ANGLE_360;
    }
    if (cam->yaw[CAM_GOAL] - cam->yaw[CAM_CUR] < -ANGLE_180) {
        cam->yaw[CAM_GOAL] += ANGLE_360;
    }
    yaw_now = cam->yaw[CAM_CUR];
    turn = goal - yaw_now;
    if (turn < 0) {
        turn = yaw_now - goal;
    }
    if (0U) { /* no effect: steers SHC's registers */
        yaw_now = 0;
    }
    if (turn < ANGLE_15 || turn > ANGLE_75) {
        turn = (int)((float)(cam->yaw[CAM_GOAL] - cam->yaw[CAM_CUR]) / 100.0f);
    } else {
        turn = (goal - cam->yaw[CAM_CUR] < 0 ? -1 : 1) * 81;
    }
    cam->yaw[CAM_CUR] += turn;
    cam->yaw[CAM_CUR] &= ANGLE_MASK;
    cam->pitch[CAM_GOAL] = 4369;
    pitch_p = cam->pitch;
    pitch_p[1] += (pitch_p[0] - pitch_p[1]) / 4;
    elev_goal = cam->elev;
    elev_cur = elev_goal + 1;
    elev_now = *elev_cur;
    if (0U) { /* no effect: steers SHC's registers */
        elev_goal++;
        elev_now++;
        elev_now++;
        elev_now++;
    }
    elev_cur[0] += ((elev_goal[0] >= elev_now) ? (short)(elev_goal[0] - elev_now)
                                               : (short)(elev_goal[0] - elev_now)) /
                   16;
    k = cam->dist[CAM_CUR] * math_cos_angle16(cam->elev[CAM_CUR]);
    fighter_a = g_players;
    fighter_b = g_players + 1;
    if (0U) { /* no effect: steers SHC's registers */
        fighter_a += 1;
    }
    cam->look[CAM_GOAL].x = (fighter_a->pos.x + fighter_b->pos.x) / 2.0f;
    cam->look[CAM_GOAL].z = (fighter_a->pos.z + fighter_b->pos.z) / 2.0f;
    if (ABS_DIFF(cam->look[CAM_GOAL].x, cam->look[CAM_CUR].x) > 0.0698131621f) {
        look_p = cam->look;
        look_p[1].x += (look_p[0].x - look_p[1].x) / 8.0f;
    }
    if (ABS_DIFF(cam->look[CAM_GOAL].z, cam->look[CAM_CUR].z) > 0.0698131621f) {
        cam->look[CAM_CUR].z += (cam->look[CAM_GOAL].z - cam->look[CAM_CUR].z) / 8.0f;
    }
    cam->look[CAM_GOAL].y = k * math_tan_angle16(cam->pitch[CAM_CUR]);
    y = g_players[1].pos.y > g_players[0].pos.y ? g_players[0].pos.y : g_players[1].pos.y;
    if (y > 200.0f) {
        cam->look[CAM_GOAL].y += y;
    }
    y = g_players[1].pos.y < g_players[0].pos.y ? g_players[0].pos.y : g_players[1].pos.y;
    if (y > cam->look[CAM_GOAL].y + 0.0f) {
        cam->look[CAM_GOAL].y += y - cam->look[CAM_GOAL].y - 0.0f;
    }
    if (ABS_DIFF(cam->look[CAM_GOAL].y, cam->look[CAM_CUR].y) > 10.0f) {
        look_p = cam->look;
        look_p[1].y += (float)((short)(look_p[0].y - look_p[1].y) / 8);
    }
    cam->eye[CAM_GOAL].y =
        cam->look[CAM_CUR].y + math_sin_angle16(cam->elev[CAM_CUR]) * cam->dist[CAM_CUR];
    eye_q = &cam->eye[CAM_CUR];
    eye_q[0].y += (cam->eye[CAM_GOAL].y - eye_q[0].y) / 4.0f;
    cam->eye[CAM_CUR].x = cam->look[CAM_CUR].x + k * math_sin_angle16(cam->yaw[CAM_CUR]);
    cam->eye[CAM_CUR].z = cam->look[CAM_CUR].z + k * math_cos_angle16(cam->yaw[CAM_CUR]);
    cam->roll[CAM_GOAL] = 0;
    roll_p = cam->roll;
    roll_p[1] += (short)(roll_p[0] - roll_p[1]) / 10;
    cam_publish_heading(cam);
}

/* Changes how easily the running mode can be replaced. */
void cam_set_priority(int index, char priority)
{
    g_cam_records[index].priority = priority;
}

/* Starts a mode if its priority is not below that of the running one; returns 1 when it was accepted. */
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
