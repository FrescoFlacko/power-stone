/* @unit 0c0b8ddc-0c0b9288 -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern Fighter g_players[2];
#define PLAYER(n) ((Fighter *)(((char *)g_players) + (unsigned short)((n)*0x72D0)))
extern ResModel g_spr_bank_player_fx[2];
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);
extern int math_atan_angle16(float t);
extern int math_atan2_angle16(float y, float x);
extern float math_signed_sqrt(float x);
extern void math_vec3_sub(Vec3 *out, Vec3 *a, Vec3 *b);
extern void math_vec3_add(Vec3 *out, Vec3 *a, Vec3 *b);
extern void obj_set_record_char(GameObject *o, int id);
extern int game_should_end_effects(void);
extern void fx_spawn_ryoma_spray_fade(GameObject *o);
extern void obj_part_set_model(ObjPart *part, void *res, int id);
void fx_update_ryoma_spray(GameObject *o);

void fx_spawn_ryoma_spray(GameObject *src, int n)
{
    register GameObject *o;
    Fighter *pl;
    register ObjPart *part;
    int i;

    if ((o = obj_create(1, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = src->slot;
        o->visible = 1;
        o->owner = src->owner;
        o->flags = 31;
        o->prio = 25;
        o->update = fx_update_ryoma_spray;
        thunk_math_mat_get_translate(&(pl = PLAYER(src->slot))->body[pl->power_form][0], &o->pos);
        o->rot = src->rot;
        o->rot.y += k_fx_spawn_ryoma_spray_rot_a[n];
        o->rot.x += k_fx_spawn_ryoma_spray_rot_b[n];
        o->vel.x = math_cos_angle16(-o->rot.y + 0x14000) * 15.0f;
        o->vel.z = math_sin_angle16(-o->rot.y + 0x14000) * 15.0f;
        o->vel.y = math_sin_angle16(-o->rot.x) * 15.0f;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->acc.x = 15.0f;
        o->hit_a = 8;
        o->hit_b = 1;
        obj_set_record_char(o, 121);
        for (i = 0; i < o->nparts; i++) {
            part = o->part[i];
            part->active = 1;
            part->flags = 31;
            obj_part_set_model(part, &g_spr_bank_player_fx[src->slot], 16);
            part->scale.x = part->scale.y = part->scale.z = 0.59999996f;
            if (n & 1)
                part->rot.z = 0x2000;
            else
                part->rot.z = -0x2000;
        }
    }
}

void fx_update_ryoma_spray(register GameObject *o)
{
    Fighter *pl;
    float z, x;
    Vec3 v;
    register float zz;
    register int d;
    float len;

    switch (o->state) {
    case 0:
        o->timer = 90;
        o->count_a = 25;
        o->count_b = 40;
        o->state++;
    case 1:
        o->part[0]->rot.y += 0x11C7;
        if (o->count_b != 0) {
            o->count_b--;
            if (--o->count_a == 0) {
                thunk_math_mat_get_translate(&(pl = PLAYER(-o->slot + 1))->body[pl->power_form][0],
                                             &v);
                math_vec3_sub(&v, &v, &o->pos);
                if (v.x == 0.0f)
                    v.x = 1e-6f;
                d = 0xFFFF & math_atan_angle16(-v.z / v.x);
                if (v.x < 0.0f)
                    d += 0x8000;
                d = (d + 0x4000) & 0xFFFF;
                d = (d - o->rot.y) & 0xFFFF;
                if (d & 0x8000)
                    d |= 0xFFFF0000;
                if (d > 0) {
                    if (d > 2730)
                        d = 2730;
                } else if (d < -2730) {
                    d = -2730;
                }
                o->rot.y = (unsigned short)(o->rot.y + d);
                len = math_signed_sqrt((x = v.x) * x + (z = v.z) * z);
                if (len == 0.0f)
                    len = 1e-6f;
                d = math_atan2_angle16(-v.y, len);
                d = (unsigned short)(d - o->rot.x);
                if (d & 0x8000)
                    d |= 0xFFFF0000;
                if (d > 0) {
                    if (d > 1820)
                        d = 1820;
                } else if (d < -1820) {
                    d = -1820;
                }
                o->rot.x = (unsigned short)(o->rot.x + d);
                o->count_a = 1;
                o->acc.x += 0.27777776f;
                o->vel.y = math_sin_angle16(-o->rot.x) * o->acc.x;
                o->vel.x = math_cos_angle16(-o->rot.y + 0x14000) * o->acc.x;
                o->vel.z = math_sin_angle16(-o->rot.y + 0x14000) * o->acc.x;
            }
        }
        math_vec3_add(&o->pos, &o->pos, &o->vel);
        o->timer--;
        if (o->timer == 0) {
            o->hit_a = 0;
            o->hit_b = 0;
            o->state = 2;
            o->timer = 10;
        }
        if (o->hit_count || o->hit_effect_on) {
            o->hit_a = 0;
            o->hit_b = 0;
            o->state = 3;
        }
        if (game_should_end_effects())
            o->state = 4;
        break;
    case 2:
        o->scale.y = o->scale.z = (o->scale.x -= 0.099999994f);
        if (--o->timer == 0)
            o->state = 4;
        break;
    case 3:
        fx_spawn_ryoma_spray_fade(o);
    default:
        obj_destroy(o);
        break;
    }
}
