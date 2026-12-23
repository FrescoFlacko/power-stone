/* @unit 0c0dbe30-0c0dbf94 -macsave=1 -extra=a=400 */
#include "game/camera/camera.h"

extern Fighter g_players[2];

#undef FIGHTER
#define FIGHTER(i) (&g_players[i])

void cam_mode_00_variant2(CamRecord *c)
{
    Vec3 dir;
    Vec3 a;
    Vec3 b;
    signed char id;

    id = c->index;
    a.x = FIGHTER(id)->pos.x;
    a.y = FIGHTER(id)->pos.y + 400.0f;
    a.z = FIGHTER(id)->pos.z;
    b = FIGHTER(1 - id)->pos;
    dir.x = a.x - b.x;
    dir.z = a.z - b.z;
    dir.y = a.y - b.y;
    if (dir.x == 0.0f && dir.z == 0.0f && dir.y == 0.0f) {
        dir.x = dir.z = dir.y = 9.99999975e-05f;
    }
    math_vec3_normalize_fast(&dir);
    a.x += 800.0f * dir.x;
    a.z += 800.0f * dir.z;
    a.y += 800.0f * dir.y;
    if (a.y < 0.0f) {
        a.y = 0.0f;
    }
    c->point_a = b;
    c->point_b = a;
    c->target_a = &c->point_a;
    c->target_b = &c->point_b;
    c->key = g_cam_key_v2;
    cam_compute_follow(c, &c->key);
    cam_publish_heading(c);
}
