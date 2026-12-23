/* @unit 0c0dbf94-0c0dc27c -macsave=1 -extra=a=400 */
/* cam_mode0_v4.c: special view 4 of the fight camera, and the screen shake settings (original file 0c0dbf94-0c0dc27c). */
#include "game/camera/camera.h"

extern Fighter g_players[2];

#undef FIGHTER
#define FIGHTER(i) (&g_players[i])

/* split view: past the record's own fighter at the other, closer when they are near */
void cam_mode_00_variant4(CamRecord *c)
{
    Vec3 dir;
    Vec3 a;
    Vec3 b;
    float dx;
    float dz;
    float dist;
    signed char id;

    id = c->index;
    a.x = FIGHTER(id)->pos.x;
    a.z = FIGHTER(id)->pos.z;
    a.y = FIGHTER(id)->pos.y + 230.0f;
    b.x = FIGHTER(1 - id)->pos.x;
    b.z = FIGHTER(1 - id)->pos.z;
    b.y = FIGHTER(1 - id)->pos.y + 200.0f;
    if (b.y > a.y) {
        b.y = a.y;
    }
    dir.x = a.x - b.x;
    dir.z = a.z - b.z;
    dir.y = a.y - b.y;
    if (dir.x == 0.0f && dir.z == 0.0f && dir.y == 0.0f) {
        dir.x = dir.z = dir.y = 9.99999975e-05f;
    }
    math_vec3_normalize_fast(&dir);
    a.x += 500.0f * dir.x;
    a.z += 500.0f * dir.z;
    a.y += 500.0f * dir.y;
    if (a.y < 0.0f) {
        a.y = 0.0f;
    }
    dist = math_signed_sqrt((dx = g_players[0].pos.x - g_players[1].pos.x) * dx +
                            (dz = g_players[0].pos.z - g_players[1].pos.z) * dz);
    c->point_a = b;
    c->point_b = a;
    c->target_a = &c->point_a;
    c->target_b = &c->point_b;
    c->key = g_cam_key_v4;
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
    c->key.u.point.eye_div[0] = c->key.u.point.eye_div[2] = (int)dist;
    cam_compute_follow(c, &c->key);
    cam_publish_heading(c);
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
    CamRecord *c = &g_cam_records[0];

    switch (kind) {
    case 0:
        c->shake_amp = amp / count;
        c->shake_count = count;
        c->shake_kind = kind;
        c->shake_rand = rand;
        break;
    case 1:
        c->shake_amp = amp;
        c->shake_count = count;
        c->shake_kind = kind, c->shake_rand = rand;
        break;
    case 2:
        c->shake_amp = amp;
        c->shake_count = count;
        c->shake_kind = kind;
    store:
        c->shake_rand = rand;
        break;
    case 99:
    default:
        c->shake_kind = 99;
        break;
    }
    c = &g_cam_records[0];
    g_cam_records[1].shake_amp = c->shake_amp;
    g_cam_records[1].shake_count = c->shake_count;
    g_cam_records[1].shake_kind = c->shake_kind;
    g_cam_records[1].shake_rand = c->shake_rand;
}
