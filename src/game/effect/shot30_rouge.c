/* @unit 0c0c2e5c-0c0c3268 -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#define OWN_math_cos_angle16
#define OWN_math_sin_angle16
#define OWN_obj_part_set_model
#define OWN_obj_set_record_char
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"

extern void obj_part_set_model(ObjPart *, void *, int);
extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern ResModel g_spr_bank_player_fx[];
#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*24))
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void obj_set_record_char(GameObject *o, int n);

void fx_spawn_30(GameObject *owner)
{
    GameObject *o;

    if ((o = obj_create(1, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        o->update = fx_update_30;
        o->scale.x = o->scale.y = o->scale.z = 0.19999999f;
        o->rot = owner->rot;
        thunk_math_mat_get_translate(&PLAYER(owner->slot)->body[PLAYER(owner->slot)->power_form][4],
                                     &o->pos);
        o->part[0]->active = 1;
        o->part[0]->flags = 31;
        obj_part_set_model(o->part[0], SPR(owner->slot), 9);
        o->part[0]->scale.x = 1.0f;
        o->part[0]->scale.y = 1.0f;
        o->part[0]->scale.z = 1.0f;
        o->owner = owner;
        o->hit_a = 3;
        o->hit_b = 3;
        obj_set_record_char(o, 119);
        o->hit_on[1] = 1;
        o->hit_on[2] = 1;
    }
}

void fx_update_30(GameObject *o)
{
    Fighter *pl;
    short a;

    pl = (Fighter *)o->owner;
    if (!game_is_battle_active()) {
        obj_destroy(o);
        return;
    }
    if (!o->owner) {
        obj_destroy(o);
        return;
    }
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 120;
        o->vel.x = math_sin_angle16(o->rot.y) * 8.0f;
        o->vel.z = math_cos_angle16(o->rot.y) * 8.0f;
        o->vel.y = o->pos.y;
    case 1:
        if (--o->timer == 0 || o->hit_count || o->nwalls || pl->state_id != 11 || pl->ctrl == 2 ||
            pl->step >= 2) {
            o->state++;
            o->timer = 10;
            o->hit_on[0] = 1;
            o->hit_on[1] = 1;
            o->hit_on[2] = 1;
            o->part[0]->flags = 543;
            o->part[0]->color.r = 1.0f;
            o->part[0]->color.g = 1.0f;
            o->part[0]->color.b = 1.0f;
        }
        o->rot.y += 546;
        o->rot.y &= 0xFFFF;
        o->vel.x = math_sin_angle16(o->rot.y) * 10.0f;
        o->vel.z = math_cos_angle16(o->rot.y) * 10.0f;
        o->count_a += 0x200;
        a = o->count_a;
        o->pos.y = math_sin_angle16(a) * 20.0f;
        o->pos.x += o->vel.x;
        o->pos.y += o->vel.y;
        o->pos.z += o->vel.z;
        o->part[0]->rot.y += 0x1111;
        o->part[0]->rot.y &= 0xFFFF;
        if (o->timer % 8 == 0) {
            fx_spawn_rouge_shot_marker(o, 0);
        }
        break;
    case 2:
        if (--o->timer == 0) {
            o->state++;
        }
        o->part[0]->color.r -= 0.099999994f;
        o->part[0]->color.g -= 0.099999994f;
        o->part[0]->color.b -= 0.099999994f;
        if (o->part[0]->color.r < 0.0f) {
            o->part[0]->color.r = 0.0f;
        }
        if (o->part[0]->color.g < 0.0f) {
            o->part[0]->color.g = 0.0f;
        }
        if (o->part[0]->color.b < 0.0f) {
            o->part[0]->color.b = 0.0f;
        }
        o->count_a += 0x200;
        a = o->count_a;
        o->pos.y = math_sin_angle16(a) * 20.0f;
        o->pos.x += o->vel.x;
        o->pos.y += o->vel.y;
        o->pos.z += o->vel.z;
        o->rot.y += 0x1111;
        o->rot.y &= 0xFFFF;
        break;
    default:
        obj_destroy(o);
        break;
    }
}
