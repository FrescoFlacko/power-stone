/* @unit 0c0b7590-0c0b7998 -macsave=1 -extra=a=400 */
#define OWN_game_should_end_effects
#define OWN_fx_spawn_effect_at_point
#define OWN_g_frame_counter
#define OWN_g_players
#define OWN_math_cos_angle16
#define OWN_math_sin_angle16
#define OWN_obj_part_set_model
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"

extern void obj_part_set_model(ObjPart *, void *, int);
extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern int g_frame_counter;
extern int game_should_end_effects(void);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void fx_spawn_effect_at_point(int id, Vec3 *pos);

void fx_update_falcon_shot(GameObject *o)
{
    Vec3 v;
    int a;
    register int c;
    float s;
    unsigned short u;
    signed char *w;

    w = ((signed char *)&o->rec);
    if (w[0]) {
        o->part[1]->scale.x += 0.19999999f;
        o->part[1]->scale.y += 0.19999999f;
        o->part[1]->scale.z += 0.099999994f;
        w[0]--;
    } else {
        if (w[1]++ & 1) {
            o->part[1]->scale.x = 0.7f;
            o->part[1]->scale.y = 0.7f;
            o->part[1]->scale.z = 1.1999999f;
        } else {
            o->part[1]->scale.x = 1.3f;
            o->part[1]->scale.y = 1.3f;
            o->part[1]->scale.z = 0.79999995f;
        }
    }
    o->part[0]->rot.z = (unsigned short)(o->part[0]->rot.z + 910);
    if (!(g_frame_counter & 7)) {
        fx_spawn_effect_at_point(o->slot, &o->pos);
    }
    switch (o->state) {
    case 0:
    case 1:
        if (o->count_b >= 7 && o->count_b < 40) {
            thunk_math_mat_get_translate(PLAYER(1 - o->slot)->body[PLAYER(1 - o->slot)->power_form],
                                         &v);
            v.x -= o->pos.x;
            v.y -= o->pos.y;
            v.z -= o->pos.z;
            if (v.x == 0.0f) {
                v.x = 0.000001f;
            }
            a = math_atan_angle16(-v.z / v.x) & 0xFFFF;
            if (v.x < 0.0f) {
                a += 0x8000;
            }
            a = (a + 0x4000) & 0xFFFF;
            a = (a - o->rot.y) & 0xFFFF;
            if (a & 0x8000) {
                a |= 0xFFFF0000;
            }
            if (a > 0) {
                a = 546;
            } else {
                a = -546;
            }
            o->rot.y = (unsigned short)(o->rot.y + a);
            a = math_atan_angle16(-math_signed_sqrt(v.x * v.x + v.z * v.z) / v.y);
            if (v.y < 0.0f) {
                a += 0x8000;
            }
            a = (unsigned short)(a + 0x4000);
            a = -a;
            a = (unsigned short)(a - o->rot.x);
            if (a & 0x8000) {
                a |= 0xFFFF0000;
            }
            if (a > 0) {
                a = 546;
            } else {
                a = -546;
            }
            o->rot.x = (unsigned short)(o->rot.x + a);
        }
        o->count_b++;
        s = 20.0f;
        o->count_a++;
        o->vel.x =
            math_cos_angle16(-o->rot.y + 0x14000) * math_sin_angle16(-o->rot.x + 0x14000) * s;
        o->vel.z =
            math_sin_angle16(-o->rot.y + 0x14000) * math_sin_angle16(-o->rot.x + 0x14000) * s;
        o->vel.y = -(math_cos_angle16(-o->rot.x + 0x14000) * s);
        o->pos.x += o->vel.x;
        o->pos.z += o->vel.z;
        o->pos.y += o->vel.y;
        if (--o->timer == 0 || o->hit_count || o->nwalls || game_should_end_effects()) {
            o->timer = 10;
            o->state = 4;
        }
        break;
    case 2:
    case 3:
        o->pos.x += o->vel.x;
        o->pos.y += o->vel.y;
        o->pos.z += o->vel.z;
        if (--o->timer == 0 || o->hit_count || o->nwalls || game_should_end_effects()) {
            o->timer = 5;
            o->state = 4;
        }
        break;
    case 4:
        fx_spawn_impact_burst_kind1(&o->pos, 2.0f);
        o->state++;
        break;
    case 5:
        obj_destroy(o);
        break;
    }
}
