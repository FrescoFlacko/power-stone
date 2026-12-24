/* @unit 0c0dc27c-0c0dc9d4 -macsave=1 */
/* cam_shake.c: the screen shake, the near-goal test of the keyframe scripts and the reset of the fight camera
   (original file 0c0dc27c-0c0dc9d4). */
#include "game/camera/camera.h"
#include "../include/ps1_constants.h"
typedef struct {
    int *p[32];
} YawT;
#define g_cam_yaw_limits_t (*(YawT *)g_cam_yaw_limits)

extern Fighter g_players[2];

#define ABSD(a, b) ((a) - (b) < 0.0f ? -((a) - (b)) : (a) - (b))

/* moves eye and look-at up or down by this frame's shake; the sign alternates every frame */
void cam_apply_shake(CamRecord *cam, Vec3 *eye, Vec3 *look)
{
    switch (cam->shake_kind) {
    case 0:
        if (cam->shake_count != 0) {
            cam->shake =
                (float)(cam->shake_amp * cam->shake_count) * (cam->shake_count & 1 ? -1.0f : 1.0f);
            cam->shake_count--;
        } else {
            cam->shake = cam->shake_count = cam->shake_amp = 0;
            cam->shake_kind = 99;
        }
        break;
    case 1:
        if (cam->shake_count != 0) {
            cam->shake = (float)cam->shake_amp * (cam->shake_count & 1 ? -1.0f : 1.0f);
            cam->shake_count--;
        } else {
            cam->shake = cam->shake_count = cam->shake_amp = 0;
            cam->shake_kind = 99;
        }
        break;
    case 2:
        if (cam->shake_count != 0) {
            cam->shake = (float)(cam->shake_amp * ((unsigned int)(math_rand_float() * RAND_SPAN) %
                                                   (unsigned int)cam->shake_rand)) *
                         (cam->shake_count & 1 ? -1.0f : 1.0f);
            cam->shake_count--;
        } else {
            cam->shake = cam->shake_count = cam->shake_amp = 0;
            cam->shake_kind = 99;
        }
        break;
    default:
        cam->shake = cam->shake_count = cam->shake_amp = 0;
        cam->shake_kind = 99;
        break;
    }
    eye->y += cam->shake;
    look->y += cam->shake;
}

/* Left empty. */
void cam_shake_noop_hook(void)
{
}

/* look-at point and eye both within tolerance of their goals on every axis */
int cam_near_goal(CamRecord *cam, int tolerance)
{
    if (ABSD(cam->look[CAM_GOAL].x, cam->look[CAM_CUR].x) < (float)tolerance &&
        ABSD(cam->look[CAM_GOAL].y, cam->look[CAM_CUR].y) < (float)tolerance &&
        ABSD(cam->look[CAM_GOAL].z, cam->look[CAM_CUR].z) < (float)tolerance &&
        ABSD(cam->eye[CAM_GOAL].x, cam->eye[CAM_CUR].x) < (float)tolerance &&
        ABSD(cam->eye[CAM_GOAL].y, cam->eye[CAM_CUR].y) < (float)tolerance &&
        ABSD(cam->eye[CAM_GOAL].z, cam->eye[CAM_CUR].z) < (float)tolerance)
        return 1;
    return 0;
}

/* puts the fight camera (mode 0, variant 0) straight at its goal: no blending */
void cam_snap_mode0(CamRecord *cam)
{
    Vec3 diff;
    Vec3 view;
    Vec3 to_p1;
    Vec3 to_p2;
    signed char i[1];
    float ground;
    float view_z;
    float view_x;
    float diff_x;
    float diff_z;
    int *lim;
    float cos_p1;
    float cos_p2;
    float dist_for_height;
    float ground_dist;
    float k;

    lim = (int *)g_cam_yaw_limits_t.p[g_stage_id];
    diff.x = g_players[1].pos.x - g_players[0].pos.x;
    diff.z = g_players[1].pos.z - g_players[0].pos.z;
    diff.y = ABSD(g_players[0].pos.y, g_players[1].pos.y) + 170.0f;
    diff.x = (g_players[1].pos.x + g_players[0].pos.x) / 2.0f;
    diff.y = 0.0f;
    diff.z = (g_players[1].pos.z + g_players[0].pos.z) / 2.0f;
    if (diff.z == 0.0f)
        diff.z = 9.99999997e-07f;
    cam->yaw[CAM_GOAL] = math_atan2_angle16(diff.x, diff.z);
    cam->yaw[CAM_GOAL] &= ANGLE_MASK;
    for (i[0] = 0; i[0] < 5; i[0]++) {
        if (cam->yaw[CAM_GOAL] >= lim[0]) {
            lim++;
            cam->yaw[CAM_GOAL] = lim[0];
            break;
        }
        lim += 2;
    }
    cam->yaw[CAM_CUR] = cam->yaw[CAM_GOAL];
    diff.x = g_players[1].pos.x - g_players[0].pos.x;
    diff.z = g_players[1].pos.z - g_players[0].pos.z;
    diff.y = ABSD(g_players[0].pos.y, g_players[1].pos.y) + 170.0f;
    cam->dist[CAM_GOAL] = math_signed_sqrt((diff_x = diff.x) * diff_x + (diff_z = diff.z) * diff_z);
    cam->dist[CAM_GOAL] +=
        (float)(g_cam_chara_radius[g_players[0].chara] + g_cam_chara_radius[g_players[1].chara]);
    k = 1.0f;
    cam->dist[CAM_GOAL] += 100.0f;
    cam->dist[CAM_GOAL] = cam->dist[CAM_GOAL] / 2.0f * cam->screen_w / (cam->view_w / 2.0f * k);
    dist_for_height = diff.y / 2.0f * cam->screen_w / (cam->view_h / 2.0f * 0.799999952f);
    if (dist_for_height > cam->dist[CAM_GOAL])
        cam->dist[CAM_GOAL] = dist_for_height;
    if (600.0f > cam->dist[CAM_GOAL])
        cam->dist[CAM_GOAL] = 600.0f;
    cam->elev[CAM_GOAL] = ANGLE_15;
    view.x = g_players[1].pos.x - g_players[0].pos.x;
    view.y = g_players[1].ground_height - g_players[0].ground_height;
    view.z = g_players[1].pos.z - g_players[0].pos.z;
    ground = math_signed_sqrt((view_x = view.x) * view_x + (view_z = view.z) * view_z);
    view.x = cam->eye[CAM_CUR].x - cam->look[CAM_CUR].x;
    view.y = 0.0f;
    view.z = cam->eye[CAM_CUR].z - cam->look[CAM_CUR].z;
    to_p1.x = g_players[0].pos.x - cam->look[CAM_CUR].x;
    to_p1.y = 0.0f;
    to_p1.z = g_players[0].pos.z - cam->look[CAM_CUR].z;
    to_p2.x = g_players[1].pos.x - cam->look[CAM_CUR].x;
    to_p2.y = 0.0f;
    to_p2.z = g_players[1].pos.z - cam->look[CAM_CUR].z;
    cos_p1 = math_vec2_cos_between(view.x, view.z, to_p1.x, to_p1.z);
    cos_p2 = math_vec2_cos_between(view.x, view.z, to_p2.x, to_p2.z);
    if (0.0f > cos_p1)
        cos_p1 *= -1.0f;
    if (0.0f > cos_p2)
        cos_p2 *= -1.0f;
    if (cos_p1 > cos_p2)
        cos_p1 = cos_p2;
    if (!(0.785398066f > cos_p1)) {
        cam->dist[CAM_GOAL] += 0.149999991f * (cam->dist[CAM_GOAL] * cos_p1);
        if (!(ground > 400.0f))
            cam->elev[CAM_GOAL] = ANGLE_25;
    }
    cam->dist[CAM_CUR] = cam->dist[CAM_GOAL];
    cam->pitch[CAM_GOAL] =
        (int)(4369.0f * (1.0f - cos_p1) +
              cos_p1 * ((-cam->dist[CAM_GOAL] + 1696.79980f) / 1696.79980f) * 2730.0f);
    cam->pitch[CAM_CUR] = cam->pitch[CAM_GOAL];
    cam->elev[CAM_CUR] = cam->elev[CAM_GOAL];
    ground_dist = cam->dist[CAM_CUR] * math_cos_angle16(cam->elev[CAM_CUR]);
    cam->look[CAM_GOAL].x = (g_players[0].pos.x + g_players[1].pos.x) * 0.5f;
    cam->look[CAM_GOAL].z = (g_players[0].pos.z + g_players[1].pos.z) * 0.5f;
    cam->look[CAM_GOAL].y = (g_players[0].pos.y + g_players[1].pos.y + 200.0f) * 0.5f;
    cam->look[CAM_CUR] = cam->look[CAM_GOAL];
    cam->eye[CAM_GOAL].y =
        cam->look[CAM_CUR].y + math_tan_angle16(cam->elev[CAM_CUR]) * cam->dist[CAM_CUR];
    cam->eye[CAM_CUR].y = cam->eye[CAM_GOAL].y;
    if (cam->eye[CAM_CUR].y > 500.0f)
        cam->eye[CAM_CUR].y = 500.0f;
    cam->eye[CAM_CUR].x = cam->look[CAM_CUR].x + ground_dist * math_sin_angle16(cam->yaw[CAM_CUR]);
    cam->eye[CAM_CUR].z = cam->look[CAM_CUR].z + ground_dist * math_cos_angle16(cam->yaw[CAM_CUR]);
    cam->roll[CAM_GOAL] = 0;
    cam->roll[CAM_CUR] = cam->roll[CAM_GOAL];
}

/* back to the fight camera, placed at once when it is the normal one */
void cam_reset_to_default(void)
{
    if (cam_select_mode0_variant(g_cam_records) == 0)
        cam_snap_mode0(g_cam_records);
    cam_force_mode(0, 0, 0x40);
}

/* a second copy of cam_mode_default; nothing calls it */
void cam_mode_default_dup(CamRecord *cam)
{
    cam_compute_follow(cam, &g_cam_key_default);
}
