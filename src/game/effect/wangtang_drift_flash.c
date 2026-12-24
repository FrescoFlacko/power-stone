/* @unit 0c0372a8-0c03743c -extra=a=400 */

#define OWN_game_should_end_effects
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

extern int game_should_end_effects(GameObject *o);


/* Leaves a flash model at Wang-Tang's position and angle. */
void fx_spawn_wangtang_drift_flash(GameObject *owner)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = owner->slot;
        obj->update = fx_tick_wangtang_drift_flash;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->owner = owner;
        obj->pos.x = owner->pos.x;
        obj->pos.y = owner->pos.y;
        obj->pos.z = owner->pos.z;
        obj->rot.x = owner->rot.x;
        obj->rot.y = owner->rot.y;
        obj->rot.z = owner->rot.z;
        obj->vel.x = 0.0f;
        obj->vel.y = 0.0f;
        obj->vel.z = 0.0f;
        obj_part_set_model(
            obj->part[0],
            ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * SPR_BANK_SIZE), 15);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE;
    }
}

/* Darkens the flash over 30 frames and destroys it. */
void fx_tick_wangtang_drift_flash(GameObject *obj)
{
    if (game_should_end_effects(obj)) {
        obj->state = 4;
    }
    switch (obj->state) {
    case 0:
        obj->part[0]->scale.x = 1.0f;
        obj->part[0]->scale.y = 1.0f;
        obj->part[0]->scale.z = 1.0f;
        obj->timer = 1;
        obj->state++;
    case 1:
        if (--obj->timer == 0) {
            obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_TINT;
            obj->part[0]->color.r = 1.0f;
            obj->part[0]->color.g = 1.0f;
            obj->part[0]->color.b = 1.0f;
            obj->timer = 30;
            obj->state++;
        }
        break;
    case 2:
        obj->part[0]->color.r -= 0.0333333313f;
        obj->part[0]->color.g -= 0.0333333313f;
        obj->part[0]->color.b -= 0.0333333313f;
        if (--obj->timer == 0) {
            obj->state++;
        }
        break;
    case 3:
    case 4:
        obj_destroy(obj);
        break;
    }
}
