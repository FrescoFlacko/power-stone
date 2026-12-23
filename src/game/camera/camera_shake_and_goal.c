/* @unit 0c0dc27c-0c0dc9d4 -macsave=1 */
/* cam_shake.c: the screen shake, the near-goal test of the keyframe scripts and the reset of the fight camera
   (original file 0c0dc27c-0c0dc9d4). */
#include "game/camera/camera.h"
typedef struct {
    int *p[32];
} YawT;
#define g_cam_yaw_limits_t (*(YawT *)g_cam_yaw_limits)

extern Fighter g_players[2];

#define ABSD(a, b) ((a) - (b) < 0.0f ? -((a) - (b)) : (a) - (b))

/* moves eye and look-at up or down by this frame's shake; the sign alternates every frame */
void cam_apply_shake(CamRecord *c, Vec3 *eye, Vec3 *look)
{
    switch (c->shake_kind) {
    case 0:
        if (c->shake_count != 0) {
            c->shake = (float)(c->shake_amp * c->shake_count) * (c->shake_count & 1 ? -1.0f : 1.0f);
            c->shake_count--;
        } else {
            c->shake = c->shake_count = c->shake_amp = 0;
            c->shake_kind = 99;
        }
        break;
    case 1:
        if (c->shake_count != 0) {
            c->shake = (float)c->shake_amp * (c->shake_count & 1 ? -1.0f : 1.0f);
            c->shake_count--;
        } else {
            c->shake = c->shake_count = c->shake_amp = 0;
            c->shake_kind = 99;
        }
        break;
    case 2:
        if (c->shake_count != 0) {
            c->shake = (float)(c->shake_amp * ((unsigned int)(math_rand_float() * 255.0f) %
                                               (unsigned int)c->shake_rand)) *
                       (c->shake_count & 1 ? -1.0f : 1.0f);
            c->shake_count--;
        } else {
            c->shake = c->shake_count = c->shake_amp = 0;
            c->shake_kind = 99;
        }
        break;
    default:
        c->shake = c->shake_count = c->shake_amp = 0;
        c->shake_kind = 99;
        break;
    }
    eye->y += c->shake;
    look->y += c->shake;
}

void cam_shake_noop_hook(void)
{
}

/* look-at point and eye both within tolerance of their goals on every axis */
int cam_near_goal(CamRecord *c, int tolerance)
{
    if (ABSD(c->look[CAM_GOAL].x, c->look[CAM_CUR].x) < (float)tolerance &&
        ABSD(c->look[CAM_GOAL].y, c->look[CAM_CUR].y) < (float)tolerance &&
        ABSD(c->look[CAM_GOAL].z, c->look[CAM_CUR].z) < (float)tolerance &&
        ABSD(c->eye[CAM_GOAL].x, c->eye[CAM_CUR].x) < (float)tolerance &&
        ABSD(c->eye[CAM_GOAL].y, c->eye[CAM_CUR].y) < (float)tolerance &&
        ABSD(c->eye[CAM_GOAL].z, c->eye[CAM_CUR].z) < (float)tolerance)
        return 1;
    return 0;
}

/* puts the fight camera (mode 0, variant 0) straight at its goal: no blending */
void cam_snap_mode0(CamRecord *c)
{
    Vec3 v;
    Vec3 w;
    Vec3 a;
    Vec3 b;
    signed char i[1];
    float ground;
    float wz;
    float wx;
    float vx;
    float vz;
    int *lim;
    float f1;
    float f2;
    float h;
    float sn;
    float k;

    lim = (int *)g_cam_yaw_limits_t.p[g_stage_id];
    v.x = g_players[1].pos.x - g_players[0].pos.x;
    v.z = g_players[1].pos.z - g_players[0].pos.z;
    v.y = ABSD(g_players[0].pos.y, g_players[1].pos.y) + 170.0f;
    v.x = (g_players[1].pos.x + g_players[0].pos.x) / 2.0f;
    v.y = 0.0f;
    v.z = (g_players[1].pos.z + g_players[0].pos.z) / 2.0f;
    if (v.z == 0.0f)
        v.z = 9.99999997e-07f;
    c->yaw[CAM_GOAL] = math_atan2_angle16(v.x, v.z);
    c->yaw[CAM_GOAL] &= 0xFFFF;
    for (i[0] = 0; i[0] < 5; i[0]++) {
        if (c->yaw[CAM_GOAL] >= lim[0]) {
            lim++;
            c->yaw[CAM_GOAL] = lim[0];
            break;
        }
        lim += 2;
    }
    c->yaw[CAM_CUR] = c->yaw[CAM_GOAL];
    v.x = g_players[1].pos.x - g_players[0].pos.x;
    v.z = g_players[1].pos.z - g_players[0].pos.z;
    v.y = ABSD(g_players[0].pos.y, g_players[1].pos.y) + 170.0f;
    c->dist[CAM_GOAL] = math_signed_sqrt((vx = v.x) * vx + (vz = v.z) * vz);
    c->dist[CAM_GOAL] +=
        (float)(g_cam_chara_radius[g_players[0].chara] + g_cam_chara_radius[g_players[1].chara]);
    k = 1.0f;
    c->dist[CAM_GOAL] += 100.0f;
    c->dist[CAM_GOAL] = c->dist[CAM_GOAL] / 2.0f * c->screen_w / (c->view_w / 2.0f * k);
    h = v.y / 2.0f * c->screen_w / (c->view_h / 2.0f * 0.799999952f);
    if (h > c->dist[CAM_GOAL])
        c->dist[CAM_GOAL] = h;
    if (600.0f > c->dist[CAM_GOAL])
        c->dist[CAM_GOAL] = 600.0f;
    c->elev[CAM_GOAL] = 2730;
    w.x = g_players[1].pos.x - g_players[0].pos.x;
    w.y = g_players[1].ground_height - g_players[0].ground_height;
    w.z = g_players[1].pos.z - g_players[0].pos.z;
    ground = math_signed_sqrt((wx = w.x) * wx + (wz = w.z) * wz);
    w.x = c->eye[CAM_CUR].x - c->look[CAM_CUR].x;
    w.y = 0.0f;
    w.z = c->eye[CAM_CUR].z - c->look[CAM_CUR].z;
    a.x = g_players[0].pos.x - c->look[CAM_CUR].x;
    a.y = 0.0f;
    a.z = g_players[0].pos.z - c->look[CAM_CUR].z;
    b.x = g_players[1].pos.x - c->look[CAM_CUR].x;
    b.y = 0.0f;
    b.z = g_players[1].pos.z - c->look[CAM_CUR].z;
    f1 = math_vec2_cos_between(w.x, w.z, a.x, a.z);
    f2 = math_vec2_cos_between(w.x, w.z, b.x, b.z);
    if (0.0f > f1)
        f1 *= -1.0f;
    if (0.0f > f2)
        f2 *= -1.0f;
    if (f1 > f2)
        f1 = f2;
    if (!(0.785398066f > f1)) {
        c->dist[CAM_GOAL] += 0.149999991f * (c->dist[CAM_GOAL] * f1);
        if (!(ground > 400.0f))
            c->elev[CAM_GOAL] = 4551;
    }
    c->dist[CAM_CUR] = c->dist[CAM_GOAL];
    c->pitch[CAM_GOAL] = (int)(4369.0f * (1.0f - f1) +
                               f1 * ((-c->dist[CAM_GOAL] + 1696.79980f) / 1696.79980f) * 2730.0f);
    c->pitch[CAM_CUR] = c->pitch[CAM_GOAL];
    c->elev[CAM_CUR] = c->elev[CAM_GOAL];
    sn = c->dist[CAM_CUR] * math_cos_angle16(c->elev[CAM_CUR]);
    c->look[CAM_GOAL].x = (g_players[0].pos.x + g_players[1].pos.x) * 0.5f;
    c->look[CAM_GOAL].z = (g_players[0].pos.z + g_players[1].pos.z) * 0.5f;
    c->look[CAM_GOAL].y = (g_players[0].pos.y + g_players[1].pos.y + 200.0f) * 0.5f;
    c->look[CAM_CUR] = c->look[CAM_GOAL];
    c->eye[CAM_GOAL].y = c->look[CAM_CUR].y + math_tan_angle16(c->elev[CAM_CUR]) * c->dist[CAM_CUR];
    c->eye[CAM_CUR].y = c->eye[CAM_GOAL].y;
    if (c->eye[CAM_CUR].y > 500.0f)
        c->eye[CAM_CUR].y = 500.0f;
    c->eye[CAM_CUR].x = c->look[CAM_CUR].x + sn * math_sin_angle16(c->yaw[CAM_CUR]);
    c->eye[CAM_CUR].z = c->look[CAM_CUR].z + sn * math_cos_angle16(c->yaw[CAM_CUR]);
    c->roll[CAM_GOAL] = 0;
    c->roll[CAM_CUR] = c->roll[CAM_GOAL];
}

/* back to the fight camera, placed at once when it is the normal one */
void cam_reset_to_default(void)
{
    if (cam_select_mode0_variant(g_cam_records) == 0)
        cam_snap_mode0(g_cam_records);
    cam_force_mode(0, 0, 0x40);
}

/* a second copy of cam_mode_default; nothing calls it */
void cam_mode_default_dup(CamRecord *c)
{
    cam_compute_follow(c, &g_cam_key_default);
}
