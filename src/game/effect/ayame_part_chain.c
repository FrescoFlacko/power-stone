/* @unit 0c039424-0c0396bc -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"


/* Spawns a trail of ten tinted billboards that starts at the owner's position. The owner is
   another effect object, not the fighter. */
void fx_spawn_ayame_part_chain(GameObject *owner)
{
    GameObject *obj;
    ObjPart *part;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 10, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = owner->slot;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->step2 = obj->step = obj->sub = obj->state = 0;
        obj->timer = 0;
        obj->count_a = 0;
        obj->owner = owner;
        obj->pos = k_ayame_part_chain_pos;
        obj->rot = k_ayame_part_chain_rot;
        obj->scale = k_ayame_part_chain_scale_one;
        obj->vel = k_ayame_part_chain_pos;
        obj->attach_mtx = 0;
        obj->update = fx_tick_ayame_part_chain;
        for (i = 0; i < 10; i++) {
            part = obj->part[i];
            obj_part_set_model(
                part, ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * SPR_BANK_SIZE),
                6);
            part->active = 1;
            part->flags = DRAW_POS | DRAW_SCALE | DRAW_BILLBOARD | DRAW_TINT;
            part->scale.x = k_ayame_part_chain_scale_b[i];
            part->scale.y = k_ayame_part_chain_scale_b[i];
            part->color.r = 1.0f;
            part->color.g = 1.0f;
            part->color.b = 1.0f;
        }
        obj->part[0]->pos = owner->pos;
        for (i = 1; i < 10; i++)
            obj->part[i]->pos = obj->part[0]->pos;
    }
}

/* Moves each billboard to where the one ahead of it was, with the first on the owner's position.
   When the owner's state changes, the trail stops and darkens over 20 frames. */
void fx_tick_ayame_part_chain(GameObject *obj)
{
    int i;

    if (obj->owner == 0) {
        obj_destroy(obj);
        return;
    }
    switch (obj->state) {
    case 0:
        for (i = 9; i >= 1; i--)
            obj->part[i]->pos = obj->part[i - 1]->pos;
        obj->part[0]->pos = obj->owner->pos;
        if (obj->owner->state) {
            obj->state++;
            obj->timer = 0;
        }
        break;
    case 1:
        for (i = 0; i < 10; i++) {
            obj->part[i]->color.r -= 0.049999997f;
            obj->part[i]->color.g -= 0.049999997f;
            obj->part[i]->color.b -= 0.049999997f;
            if (obj->part[i]->color.r <= 0.0f)
                obj->part[i]->color.r = 0.0f;
            if (obj->part[i]->color.g <= 0.0f)
                obj->part[i]->color.g = 0.0f;
            if (obj->part[i]->color.b <= 0.0f)
                obj->part[i]->color.b = 0.0f;
        }
        if (++obj->timer >= 20)
            obj->state++;
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
