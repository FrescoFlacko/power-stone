/* @unit 0c03743c-0c0375d4 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*SPR_BANK_SIZE))

/* Leaves a ring behind Wang-Tang's shot, at its position and angle. */
void fx_spawn_wangtang_shot_trail(GameObject *owner)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) == 0)
        return;
    obj->active = 1;
    obj->visible = 1;
    obj->slot = owner->slot;
    obj->update = fx_tick_wangtang_shot_trail;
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
    obj_part_set_model(obj->part[0],
                       ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * SPR_BANK_SIZE),
                       5);
    obj->part[0]->active = 1;
    obj->part[0]->flags = DRAW_POS_ROT_SCALE;
    obj->part[0]->scale.x = 1.5f;
    obj->part[0]->scale.y = 1.5f;
    obj->part[0]->scale.z = 1.5f;
}

/* Widens the ring and fades it out over 30 frames. */
void fx_tick_wangtang_shot_trail(GameObject *obj)
{
    if (game_should_end_effects()) {
        obj->state = 4;
    }
    switch (obj->state) {
    case 0:
        obj->timer = 1;
        obj->state++;
    case 1:
        if (--obj->timer == 0) {
            obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
            obj->part[0]->color.a = 1.0f;
            obj->timer = 30;
            obj->state++;
        }
        break;
    case 2:
        obj->part[0]->scale.x += 0.099999994f;
        obj->part[0]->scale.y += 0.099999994f;
        {
            ObjPart **part_slot = &obj->part[0];
            (*part_slot)->color.a -= 0.033333331f;
        }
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
