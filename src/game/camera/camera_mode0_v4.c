/* @unit 0c0dbf94-0c0dc27c -macsave=1 -extra=a=400 */
/* cam_mode0_v4.c: special view 4 of the fight camera, and the screen shake settings (original file 0c0dbf94-0c0dc27c). */
#include "game/camera/camera.h"

extern Fighter g_players[2];

#undef FIGHTER
#define FIGHTER(i) (&g_players[i])

/* split view: past the record's own fighter at the other, closer when they are near */
void cam_mode_00_variant4(CamRecord *cam)
{
    Vec3 dir;
    Vec3 pos_a;
    Vec3 pos_b;
    float dx;
    float dz;
    float dist;
    signed char id;

    id = cam->index;
    pos_a.x = FIGHTER(id)->pos.x;
    pos_a.z = FIGHTER(id)->pos.z;
    pos_a.y = FIGHTER(id)->pos.y + 230.0f;
    pos_b.x = FIGHTER(1 - id)->pos.x;
    pos_b.z = FIGHTER(1 - id)->pos.z;
    pos_b.y = FIGHTER(1 - id)->pos.y + 200.0f;
    if (pos_b.y > pos_a.y) {
        pos_b.y = pos_a.y;
    }
    dir.x = pos_a.x - pos_b.x;
    dir.z = pos_a.z - pos_b.z;
    dir.y = pos_a.y - pos_b.y;
    if (dir.x == 0.0f && dir.z == 0.0f && dir.y == 0.0f) {
        dir.x = dir.z = dir.y = 9.99999975e-05f;
    }
    math_vec3_normalize_fast(&dir);
    pos_a.x += 500.0f * dir.x;
    pos_a.z += 500.0f * dir.z;
    pos_a.y += 500.0f * dir.y;
    if (pos_a.y < 0.0f) {
        pos_a.y = 0.0f;
    }
    dist = math_signed_sqrt((dx = g_players[0].pos.x - g_players[1].pos.x) * dx +
                            (dz = g_players[0].pos.z - g_players[1].pos.z) * dz);
    cam->point_a = pos_b;
    cam->point_b = pos_a;
    cam->target_a = &cam->point_a;
    cam->target_b = &cam->point_b;
    cam->key = g_cam_key_v4;
    if (dist < 500.0f) {
        dist = 10000.0f / dist;
        if (dist < 10.0f) {
            dist = 10.0f;
        }
        if (dist > 100.0f) {
            dist = 100.0f;
        }
    } else {
        dist = 10.0f;
    }
    cam->key.u.point.eye_div[0] = cam->key.u.point.eye_div[2] = (int)dist;
    cam_compute_follow(cam, &cam->key);
    cam_publish_heading(cam);
}

/* a fading shake on both records: numer / denom per frame for denom frames */
void cam_set_shake_ramp(int numer, int denom)
{
    g_cam_records[0].shake_amp = g_cam_records[1].shake_amp = numer / denom;
    g_cam_records[0].shake_count = g_cam_records[1].shake_count = denom;
    g_cam_records[0].shake_kind = g_cam_records[1].shake_kind = 0;
    g_cam_records[0].shake_rand = g_cam_records[1].shake_rand = 0;
}

/* a shake of the given kind (0 fading from amp / count, 1 steady, 2 random below rand; any other stops it), copied to the
   second record */
void cam_reset_shake(int amp, int count, int kind, int rand)
{
    CamRecord *cam = &g_cam_records[0];

    switch (kind) {
    case 0:
        cam->shake_amp = amp / count;
        cam->shake_count = count;
        cam->shake_kind = kind;
        cam->shake_rand = rand;
        break;
    case 1:
        cam->shake_amp = amp;
        cam->shake_count = count;
        cam->shake_kind = kind, cam->shake_rand = rand;
        break;
    case 2:
        cam->shake_amp = amp;
        cam->shake_count = count;
        cam->shake_kind = kind;
    store:
        cam->shake_rand = rand;
        break;
    case 99:
    default:
        cam->shake_kind = 99;
        break;
    }
    cam = &g_cam_records[0];
    g_cam_records[1].shake_amp = cam->shake_amp;
    g_cam_records[1].shake_count = cam->shake_count;
    g_cam_records[1].shake_kind = cam->shake_kind;
    g_cam_records[1].shake_rand = cam->shake_rand;
}
