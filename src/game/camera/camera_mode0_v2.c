/* @unit 0c0dbe30-0c0dbf94 -macsave=1 -extra=a=400 */
/* Fight camera, variant 2: behind the last boss when the player controls him. */
#include "game/camera/camera.h"

extern Fighter g_players[2];

#undef FIGHTER
#define FIGHTER(i) (&g_players[i])

/* Looks at the opponent from 800 units behind the own fighter, along the line through both and never below the
   ground. */
void cam_mode_00_variant2(CamRecord *cam)
{
    Vec3 dir;
    Vec3 pos_a;
    Vec3 pos_b;
    signed char id;

    id = cam->index;
    pos_a.x = FIGHTER(id)->pos.x;
    pos_a.y = FIGHTER(id)->pos.y + 400.0f;
    pos_a.z = FIGHTER(id)->pos.z;
    pos_b = FIGHTER(1 - id)->pos;
    dir.x = pos_a.x - pos_b.x;
    dir.z = pos_a.z - pos_b.z;
    dir.y = pos_a.y - pos_b.y;
    if (dir.x == 0.0f && dir.z == 0.0f && dir.y == 0.0f) {
        dir.x = dir.z = dir.y = 9.99999975e-05f;
    }
    math_vec3_normalize_fast(&dir);
    pos_a.x += 800.0f * dir.x;
    pos_a.z += 800.0f * dir.z;
    pos_a.y += 800.0f * dir.y;
    if (pos_a.y < 0.0f) {
        pos_a.y = 0.0f;
    }
    cam->point_a = pos_b;
    cam->point_b = pos_a;
    cam->target_a = &cam->point_a;
    cam->target_b = &cam->point_b;
    cam->key = g_cam_key_v2;
    cam_compute_follow(cam, &cam->key);
    cam_publish_heading(cam);
}
