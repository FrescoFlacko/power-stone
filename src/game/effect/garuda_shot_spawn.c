/* @unit 0c0bf488-0c0bf86e -extra=a=400 -macsave=1 */

#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#define OWN_obj_part_set_model
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"

extern Fighter g_players[2];
extern ResModel g_spr_bank_player_fx[2];

extern void obj_part_set_model(ObjPart *, void *, int);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);

void fx_spawn_garuda_throw_fx(Fighter *owner, signed char kind)
{
    GameObject *o;
    Fighter *q;

    if ((o = obj_create(1, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        o->update = fx_update_garuda_throw_fx;
        o->pos = owner->pos;
        o->rot = owner->rot;
        o->vel.x = o->vel.y = o->vel.z = 0.0f;
        o->scale.x = o->scale.y = o->scale.z = 0.0f;
        o->state = kind;
        o->sub = 0;
        switch (kind) {
        case 0:
            obj_part_set_model(o->part[0], &g_spr_bank_player_fx[owner->slot], 10);
            o->part[0]->active = 1;
            o->part[0]->flags = 0x21F;
            o->part[0]->color.a = 1.0f;
            o->part[0]->color.r = o->part[0]->color.g = o->part[0]->color.b = 1.0f;
            o->scale.x = 1.0f;
            o->scale.y = 1.0f;
            o->scale.z = 1.0f;
            o->owner = (GameObject *)owner;
            o->timer = 61;
            break;
        case 1:
            obj_part_set_model(o->part[0], &g_spr_bank_player_fx[owner->slot], 11);
            o->part[0]->active = 1;
            o->part[0]->flags = 0x21F;
            o->part[0]->color.a = 1.0f;
            o->part[0]->color.r = o->part[0]->color.g = o->part[0]->color.b = 1.0f;
            o->owner = (GameObject *)owner;
            o->scale.x = 0.599999964f;
            o->scale.y = 0.599999964f;
            o->scale.z = 0.599999964f;
            thunk_math_mat_get_translate(&(q = &g_players[owner->slot])->body[q->power_form][2],
                                         &o->pos);
            o->timer = 20;
            break;
        case 2:
            obj_part_set_model(o->part[0], &g_spr_bank_player_fx[owner->slot], 8);
            o->part[0]->active = 1;
            o->part[0]->flags = 0x21F;
            o->part[0]->color.a = 1.0f;
            o->part[0]->color.r = o->part[0]->color.g = o->part[0]->color.b = 1.0f;
            o->scale.x = 1.0f;
            o->scale.y = 1.0f;
            o->scale.z = 1.0f;
            o->owner = (GameObject *)owner;
            o->timer = 60;
            break;
        case 3:
            obj_part_set_model(o->part[0], &g_spr_bank_player_fx[owner->slot], 9);
            o->part[0]->active = 1;
            o->part[0]->flags = 0x21F;
            o->part[0]->color.a = 1.0f;
            o->part[0]->color.r = o->part[0]->color.g = o->part[0]->color.b = 1.0f;
            o->scale.x = 1.0f;
            o->scale.y = 1.0f;
            o->scale.z = 1.0f;
            o->owner = (GameObject *)owner;
            o->timer = 60;
            break;
        case 4:
            obj_part_set_model(o->part[0], &g_spr_bank_player_fx[owner->slot], 8);
            o->part[0]->active = 1;
            o->part[0]->flags = 0x41F;
            o->part[0]->color.a = 1.0f;
            o->owner = (GameObject *)owner;
            o->scale.x = 1.0f;
            o->scale.y = 1.0f;
            o->scale.z = 1.0f;
            o->timer = 30;
            break;
        case 5:
            obj_part_set_model(o->part[0], &g_spr_bank_player_fx[owner->slot], 19);
            o->part[0]->active = 1;
            o->part[0]->flags = 0x41F;
            o->part[0]->color.a = 1.0f;
            o->owner = (GameObject *)owner;
            o->scale.x = 0.199999988f;
            o->scale.y = 1.0f;
            o->scale.z = 0.199999988f;
            o->timer = 60;
            break;
        case 6:
            obj_part_set_model(o->part[0], &g_spr_bank_player_fx[owner->slot], 18);
            o->part[0]->active = 1;
            o->part[0]->flags = 0x41F;
            o->part[0]->color.a = 1.0f;
            o->owner = (GameObject *)owner;
            o->scale.x = 1.0f;
            o->scale.y = 1.0f;
            o->scale.z = 1.0f;
            o->timer = 60;
            break;
        case 7:
            obj_part_set_model(o->part[0], &g_spr_bank_player_fx[owner->slot], 14);
            o->part[0]->active = 1;
            o->part[0]->flags = 0x21F;
            o->part[0]->color.a = 1.0f;
            o->part[0]->color.r = o->part[0]->color.g = o->part[0]->color.b = 1.0f;
            o->owner = (GameObject *)owner;
            o->scale.x = 0.0f;
            o->scale.y = 0.0f;
            o->scale.z = 0.0f;
            o->timer = 60;
            break;
        case 8:
            obj_part_set_model(o->part[0], &g_spr_bank_player_fx[owner->slot], 13);
            o->part[0]->active = 1;
            o->part[0]->flags = 0x21F;
            o->part[0]->color.a = 1.0f;
            o->part[0]->color.r = o->part[0]->color.g = o->part[0]->color.b = 1.0f;
            o->owner = (GameObject *)owner;
            o->scale.x = o->scale.y = o->scale.z = 1.0f;
            o->timer = 20;
            break;
        }
    }
}
