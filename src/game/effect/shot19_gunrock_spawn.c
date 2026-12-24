/* @unit 0c0bce68-0c0bcfbc -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"


/* Spawns shot 19, a flat wind model at Gunrock. Kind 0 sits 50 units up; kind 1 uses another model
   at ground level. */
void fx_spawn_19(GameObject *owner, char kind)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_update_19;
        obj->pos = owner->pos;
        obj->rot = owner->rot;
        obj->vel.x = obj->vel.y = obj->vel.z = 0.0f;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->state = kind;
        obj->sub = 0;
        switch (kind) {
        case 0:
            obj_part_set_model(
                obj->part[0],
                ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * SPR_BANK_SIZE), 3);
            obj->part[0]->active = 1;
            obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
            obj->part[0]->color.a = 1.0f;
            obj->scale.x = 0.29999998f;
            obj->scale.y = 0.29999998f;
            obj->scale.z = 0.29999998f;
            obj->pos.y += 50.0f;
            obj->owner = owner;
            obj->timer = 60;
            break;
        case 1:
            obj_part_set_model(
                obj->part[0],
                ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * SPR_BANK_SIZE), 4);
            obj->part[0]->active = 1;
            obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
            obj->part[0]->color.a = 1.0f;
            obj->scale.x = 0.29999998f;
            obj->scale.y = 0.29999998f;
            obj->scale.z = 0.29999998f;
            obj->owner = owner;
            obj->timer = 60;
            break;
        }
    }
}
