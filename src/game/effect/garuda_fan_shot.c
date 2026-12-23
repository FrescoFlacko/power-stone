/* @unit 0c0bda68-0c0bdf9c -extra=a=400 -macsave=1 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *part, void *res, int id);
extern char g_spr_bank_player_fx[];
#define SPR(n) (g_spr_bank_player_fx + (signed char)((n)*24))
extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern void obj_set_record_char(GameObject *o, int id);
extern int math_atan_angle16(float t);
extern float math_signed_sqrt(float x);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);
extern int game_should_end_effects(void);
extern void fx_spawn_21(GameObject *o, int kind);
void fx_update_garuda_fan_shot(GameObject *o);

void fx_spawn_garuda_fan_shot(GameObject *owner, char kind)
{
    GameObject *o;

    if ((o = obj_create(1, 1, 2, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        o->update = fx_update_garuda_fan_shot;
        o->pos = owner->pos;
        o->rot = owner->rot;
        o->vel.x = o->vel.y = o->vel.z = 0.0f;
        o->scale.x = o->scale.y = o->scale.z = 1.5f;
        thunk_math_mat_get_translate(&PLAYER(owner->slot)->body[PLAYER(owner->slot)->power_form][8],
                                     &o->pos);
        o->part[0]->active = 1;
        o->part[0]->flags = 0x41F;
        obj_part_set_model(o->part[0], SPR(owner->slot), 0);
        o->part[0]->color.a = 1.0f;
        o->part[1]->active = 1;
        o->part[1]->flags = 0x41F;
        obj_part_set_model(o->part[1], SPR(owner->slot), 1);
        o->part[1]->color.a = 1.0f;
        o->owner = owner;
        o->timer = 180;
        o->state = 0;
        o->hit_a = 1;
        o->hit_b = 2;
        obj_set_record_char(o, 112);
        o->count_a = 1;
        o->count_b = 5;
        o->count_c = 20;
        switch (kind) {
        case 0:
            break;
        case 1:
            o->rot.y = (o->rot.y + 5461) & 0xFFFF;
            break;
        case 2:
            o->rot.y = (o->rot.y + 0xEAAB) & 0xFFFF;
            break;
        }
    }
}

void fx_update_garuda_fan_shot(GameObject *o)
{
    Vec3 d;
    float speed;
    int a;

    if (game_should_end_effects() == 1) {
        o->state = -1;
    }
    switch (o->state) {
    case 0:
        if (--o->count_c == 0) {
            o->count_b = 255;
        }
        if (!o->count_b) {
            thunk_math_mat_get_translate(
                &PLAYER(1 - o->slot)->body[PLAYER(1 - o->slot)->power_form][0], &d);
            d.x -= o->pos.x;
            d.y -= o->pos.y;
            d.z -= o->pos.z;
            if (d.x == 0.0f) {
                d.x = 0.000001f;
            }
            a = math_atan_angle16(-d.z / d.x) & 0xFFFF;
            if (d.x < 0.0f) {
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
            o->rot.y = (o->rot.y + a) & 0xFFFF;
            a = math_atan_angle16(-math_signed_sqrt(d.x * d.x + d.z * d.z) / d.y);
            if (d.y < 0.0f) {
                a += 0x8000;
            }
            a = (a + 0x4000) & 0xFFFF;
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
        } else {
            o->count_b--;
        }
        speed = o->count_a * 0.5f + 30.0f;
        o->count_a++;
        o->vel.x =
            math_cos_angle16(0x14000 - o->rot.y) * math_sin_angle16(0x14000 - o->rot.x) * speed;
        o->vel.z =
            math_sin_angle16(0x14000 - o->rot.y) * math_sin_angle16(0x14000 - o->rot.x) * speed;
        o->vel.y = -(math_cos_angle16(0x14000 - o->rot.x) * speed);
        o->pos.x += o->vel.x;
        o->pos.z += o->vel.z;
        o->pos.y += o->vel.y;
        if (!(o->timer & 3)) {
            fx_spawn_21(o, 0);
        }
        a = o->timer;
        a &= 7;
        o->part[1]->scale.x = k_fx_update_garuda_fan_shot_scale[(signed char)a];
        o->part[1]->scale.y = k_fx_update_garuda_fan_shot_scale[(signed char)a];
        o->part[1]->scale.z = k_fx_update_garuda_fan_shot_scale[(signed char)a];
        if (--o->timer == 0 || o->nwalls) {
            o->part[1]->active = 0;
            o->hit_on[0] = o->hit_on[1] = o->hit_on[2] = 1;
            o->timer = 15;
            o->state++;
        }
        break;
    case 1:
        a = o->timer;
        a &= 15;
        o->rot.y += k_fx_update_garuda_fan_shot_rot[(signed char)a];
        o->rot.y &= 0xFFFF;
        if (--o->timer == 0) {
            o->count_a = 10;
            o->state++;
        }
        break;
    case 2:
        if ((o->part[0]->color.a = o->count_a / 10.0f) <= 0.0f) {
            o->part[0]->color.a = 0.0f;
            o->state++;
        }
        o->count_a--;
        break;
    default:
        obj_destroy(o);
        break;
    }
}
