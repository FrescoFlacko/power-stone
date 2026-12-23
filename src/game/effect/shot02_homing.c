/* @unit 0c0b5f78-0c0b6368 -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_g_res_kyoutsuu
#include "game/globals.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern char g_res_kyoutsuu[];
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern int math_atan_angle16(float);
extern float math_signed_sqrt(float);
extern void math_vec3_accumulate(Vec3 *, Vec3 *);
extern void obj_set_record(GameObject *o, int n);
extern void fx_spawn_with_params(Vec3 *pos, float a, float b, float c, float d);
extern void fx_spawn_03(Vec3 *, signed char, int, float);
extern void fx_spawn_impact_burst_kind1(Vec3 *pos, float scale);
extern signed char hit_has_any_contact(GameObject *o);
extern void fx_update_02(GameObject *o);

void fx_spawn_02(Vec3 *pos, int ang, signed char id)
{
    GameObject *o;
    ObjPart *p;

    if ((o = obj_create(2, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = id;
        o->flags = 15;
        o->prio = 25;
        o->state = 0;
        o->sub = 0;
        o->timer = 0;
        o->count_a = 0;
        o->count_b = 5;
        o->pos = *pos;
        o->rot = k_fx_spawn_02_rot;
        o->rot.y = ang;
        o->scale = k_fx_spawn_02_scale;
        o->vel.x = math_cos_angle16(0x14000 - ang) * 20.0f;
        o->vel.y = 0.0f;
        o->vel.z = math_sin_angle16(0x14000 - ang) * 20.0f;
        o->hit_a = 2;
        o->hit_b = 11;
        obj_set_record(o, 2);
        o->attach_mtx = 0;
        o->update = fx_update_02;
        p = o->part[0];
        obj_part_set_model(p, g_res_kyoutsuu, 57);
        p->active = 1;
        p->flags = 15;
    }
}

void fx_update_02(GameObject *o)
{
    Vec3 v;

    int a;

    switch (o->state) {
    case 0:
        fx_spawn_with_params(&o->pos, 1.0f, 1.0f, 1.0f, 3.0f);
        goto next;
    case 1:
        if (o->hit_count) {
            fx_spawn_impact_burst_kind1(&o->pos, 3.0f);
            goto hit;
        }
        if (hit_has_any_contact(o)) {
        hit:
            fx_spawn_03(&o->pos, o->slot, 3, 0.5f);
        next:
            o->state++;
            break;
        }
        if (++o->timer % 2) {
            fx_spawn_with_params(&o->pos, 1.0f, 1.0f, 1.0f, 1.0f);
        }
        if (o->count_b != 0) {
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
            a = (a - o->rot.x) & 0xFFFF;
            if (a & 0x8000) {
                a |= 0xFFFF0000;
            }
            if (a > 0) {
                a = 546;
            } else {
                a = -546;
            }
            o->rot.x = (unsigned short)(o->rot.x + a);
            o->count_b--;
        }
        o->vel.x =
            math_cos_angle16(-o->rot.y + 0x14000) * math_sin_angle16(-o->rot.x + 0x14000) * 20.0f;
        o->vel.z =
            math_sin_angle16(-o->rot.y + 0x14000) * math_sin_angle16(-o->rot.x + 0x14000) * 20.0f;
        o->vel.y = -(math_cos_angle16(-o->rot.x + 0x14000) * 20.0f);
        math_vec3_accumulate(&o->pos, &o->vel);
        math_vec3_accumulate(&o->vel, &o->acc);
        break;
    default:
        obj_destroy(o);
        break;
    }
}
