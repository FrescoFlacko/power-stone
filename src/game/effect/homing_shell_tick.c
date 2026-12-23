/* @unit 0c0c7668-0c0c7aa0 -macsave=1 -extra=a=400 */
#define OWN_g_players
#include "game/globals.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern int game_should_end_effects(void);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern int math_atan_angle16(float);
extern float math_signed_sqrt(float);
extern void math_vec3_sub(Vec3 *, Vec3 *, Vec3 *);

Rot3 fx_calc_aim_angles(GameObject *src, GameObject *target)
{
    Vec3 v;
    Rot3 r;

    thunk_math_mat_get_translate(PLAYER(src->slot)->body[PLAYER(src->slot)->power_form], &v);
    math_vec3_sub(&v, &v, &target->pos);
    if (!v.z) {
        v.z = 0.00001f;
    }
    r.y = math_atan_angle16(v.x / v.z);
    if (v.z < 0.0f) {
        r.y += 0x8000;
    }
    if (!v.y) {
        v.y = 0.00001f;
    }
    r.x = math_atan_angle16(math_signed_sqrt(v.x * v.x + v.z * v.z) / v.y) - 0x4000;
    if (v.y < 0.0f) {
        r.x += 0x8000;
    }
    return r;
}

void fx_homing_shell_update(GameObject *o)
{
    Rot3 a;
    float s;
    int d;

    if (game_should_end_effects()) {
        o->state = 3;
    }
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 600;
        o->count_a = 10;
        o->count_b = 10;
        o->count_c = 0;
    case 1:
        o->part[0]->rot.x += 3640;
        o->part[0]->rot.y += 1820;
        o->count_c = o->count_c + 0x800;
        if ((s = math_sin_angle16(o->count_c)) <= 0.0f) {
            s = 0.0f;
            o->count_c = 0;
        }
        o->part[0]->scale.x = s / 2.0f + 1.0f;
        o->part[0]->scale.y = s / 2.0f + 1.0f;
        o->part[0]->scale.z = s / 2.0f + 1.0f;
        o->part[1]->scale.x = o->part[0]->scale.x / 10.0f;
        o->part[1]->scale.y = o->part[0]->scale.y / 10.0f;
        o->part[1]->scale.z = o->part[0]->scale.z / 10.0f;
        if (o->count_b != 0) {
            o->count_b--;
        }
        if (o->count_a && !o->count_b) {
            o->count_a--;
            a = fx_calc_aim_angles(o->owner->owner, o);
            d = (unsigned short)(a.y - o->rot.y);
            if (d >= 2730 && d <= 0xF556) {
                if (d < 0x8000) {
                    o->rot.y += 910;
                } else {
                    o->rot.y -= 910;
                }
            }
            d = (unsigned short)(a.x - o->rot.x);
            if (d >= 2730 && d <= 0xF556) {
                if (d < 0x8000) {
                    o->rot.x += 910;
                } else {
                    o->rot.x -= 910;
                }
            }
        }
        o->pos.x += math_sin_angle16(o->rot.y) * math_cos_angle16(o->rot.x) * 20.0f;
        o->pos.z += math_cos_angle16(o->rot.y) * math_cos_angle16(o->rot.x) * 20.0f;
        o->pos.y += -(math_sin_angle16(o->rot.x) * 20.0f);
        if (o->nwalls || o->hit_count) {
            o->state++;
            o->part[1]->active = 0;
            o->part[0]->rot = k_fx_homing_shell_rot_b;
            o->part[0]->scale = k_fx_homing_shell_scale;
        }
        if (--o->timer == 0) {
            o->state = 3;
        }
        break;
    case 2:
        o->pos.x += math_sin_angle16(o->rot.y) * math_cos_angle16(o->rot.x) * 5.0f;
        o->pos.z += math_cos_angle16(o->rot.y) * math_cos_angle16(o->rot.x) * 5.0f;
        o->pos.y += -(math_sin_angle16(o->rot.x) * 5.0f);
        o->part[0]->color.a -= 0.19999999f;
        o->part[0]->scale.x += 0.79999995f;
        o->part[0]->scale.y += 0.79999995f;
        if ((o->part[0]->scale.z -= 0.19999999f) <= 0.0f) {
            o->state++;
        }
        break;
    case 3:
        obj_destroy(o);
        break;
    }
}
