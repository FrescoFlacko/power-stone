/* @unit 0c0bf488-0c0bf86e -extra=a=400 -macsave=1 */

#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#define OWN_obj_part_set_model
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

extern Fighter g_players[2];
extern ResModel g_spr_bank_player_fx[2];

extern void obj_part_set_model(ObjPart *, void *, int);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);

/* Spawns one of the nine effect kinds of Garuda's throws */
void fx_spawn_garuda_throw_fx(Fighter *owner, signed char kind)
{
    GameObject *obj;
    Fighter *fighter;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_update_garuda_throw_fx;
        obj->pos = owner->pos;
        obj->rot = owner->rot;
        obj->vel.x = obj->vel.y = obj->vel.z = 0.0f;
        obj->scale.x = obj->scale.y = obj->scale.z = 0.0f;
        obj->state = kind;
        obj->sub = 0;
        switch (kind) {
        case 0:
            obj_part_set_model(obj->part[0], &g_spr_bank_player_fx[owner->slot], 10);
            obj->part[0]->active = 1;
            obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_TINT;
            obj->part[0]->color.a = 1.0f;
            obj->part[0]->color.r = obj->part[0]->color.g = obj->part[0]->color.b = 1.0f;
            obj->scale.x = 1.0f;
            obj->scale.y = 1.0f;
            obj->scale.z = 1.0f;
            obj->owner = (GameObject *)owner;
            obj->timer = 61;
            break;
        case 1:
            obj_part_set_model(obj->part[0], &g_spr_bank_player_fx[owner->slot], 11);
            obj->part[0]->active = 1;
            obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_TINT;
            obj->part[0]->color.a = 1.0f;
            obj->part[0]->color.r = obj->part[0]->color.g = obj->part[0]->color.b = 1.0f;
            obj->owner = (GameObject *)owner;
            obj->scale.x = 0.599999964f;
            obj->scale.y = 0.599999964f;
            obj->scale.z = 0.599999964f;
            thunk_math_mat_get_translate(
                &(fighter = &g_players[owner->slot])->body[fighter->power_form][2], &obj->pos);
            obj->timer = 20;
            break;
        case 2:
            obj_part_set_model(obj->part[0], &g_spr_bank_player_fx[owner->slot], 8);
            obj->part[0]->active = 1;
            obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_TINT;
            obj->part[0]->color.a = 1.0f;
            obj->part[0]->color.r = obj->part[0]->color.g = obj->part[0]->color.b = 1.0f;
            obj->scale.x = 1.0f;
            obj->scale.y = 1.0f;
            obj->scale.z = 1.0f;
            obj->owner = (GameObject *)owner;
            obj->timer = 60;
            break;
        case 3:
            obj_part_set_model(obj->part[0], &g_spr_bank_player_fx[owner->slot], 9);
            obj->part[0]->active = 1;
            obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_TINT;
            obj->part[0]->color.a = 1.0f;
            obj->part[0]->color.r = obj->part[0]->color.g = obj->part[0]->color.b = 1.0f;
            obj->scale.x = 1.0f;
            obj->scale.y = 1.0f;
            obj->scale.z = 1.0f;
            obj->owner = (GameObject *)owner;
            obj->timer = 60;
            break;
        case 4:
            obj_part_set_model(obj->part[0], &g_spr_bank_player_fx[owner->slot], 8);
            obj->part[0]->active = 1;
            obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
            obj->part[0]->color.a = 1.0f;
            obj->owner = (GameObject *)owner;
            obj->scale.x = 1.0f;
            obj->scale.y = 1.0f;
            obj->scale.z = 1.0f;
            obj->timer = 30;
            break;
        case 5:
            obj_part_set_model(obj->part[0], &g_spr_bank_player_fx[owner->slot], 19);
            obj->part[0]->active = 1;
            obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
            obj->part[0]->color.a = 1.0f;
            obj->owner = (GameObject *)owner;
            obj->scale.x = 0.199999988f;
            obj->scale.y = 1.0f;
            obj->scale.z = 0.199999988f;
            obj->timer = 60;
            break;
        case 6:
            obj_part_set_model(obj->part[0], &g_spr_bank_player_fx[owner->slot], 18);
            obj->part[0]->active = 1;
            obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
            obj->part[0]->color.a = 1.0f;
            obj->owner = (GameObject *)owner;
            obj->scale.x = 1.0f;
            obj->scale.y = 1.0f;
            obj->scale.z = 1.0f;
            obj->timer = 60;
            break;
        case 7:
            obj_part_set_model(obj->part[0], &g_spr_bank_player_fx[owner->slot], 14);
            obj->part[0]->active = 1;
            obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_TINT;
            obj->part[0]->color.a = 1.0f;
            obj->part[0]->color.r = obj->part[0]->color.g = obj->part[0]->color.b = 1.0f;
            obj->owner = (GameObject *)owner;
            obj->scale.x = 0.0f;
            obj->scale.y = 0.0f;
            obj->scale.z = 0.0f;
            obj->timer = 60;
            break;
        case 8:
            obj_part_set_model(obj->part[0], &g_spr_bank_player_fx[owner->slot], 13);
            obj->part[0]->active = 1;
            obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_TINT;
            obj->part[0]->color.a = 1.0f;
            obj->part[0]->color.r = obj->part[0]->color.g = obj->part[0]->color.b = 1.0f;
            obj->owner = (GameObject *)owner;
            obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
            obj->timer = 20;
            break;
        }
    }
}
