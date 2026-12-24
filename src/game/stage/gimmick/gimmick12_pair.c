/* @unit 0c0b04d4-0c0b0600 -extra=a=400 */
/* Gimmick 12: a hazard sprite, creation. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

#define SPR(n) (g_spr_bank_player_fx + (signed char)((n)*24))

/* Spawns an animated hazard sprite that deals damage */
void stage_gimmick_spawn_hazard_sprite(GameObject *parent)
{
    GameObject *obj;
    ObjPart *part;
    float scale;

    if ((obj = obj_create(OBJ_CLASS_STAGE, 1, 2, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = SLOT_NONE;
        obj->flags = DRAW_POS;
        obj->prio = LIGHTS_DEFAULT;
        obj->sub = obj->state = 0;
        obj->timer = 0;
        obj->count_a = 0;
        obj->update = stage_gimmick_update_hazard_sprite;
        obj->kind = 13;
        obj->variant = parent->variant;
        obj->hit_a = 21;
        obj->hit_b = 2;
        obj->hit_on[1] = 1;
        obj_set_record(obj, 55);
        obj->pos = parent->pos;
        obj->scale = k_gimmick_spawn_hazard_sprite_scale;
        part = obj->part[0];
        obj_part_set_model(part, g_res_stage_b, g_gimmick_frame_tbl[obj->variant][0]);
        part->active = 1;
        part->flags = DRAW_POS | DRAW_SCALE | DRAW_BILLBOARD;
        switch (obj->variant) {
        case 0:
        case 2:
            scale = 4.0f;
            goto set;
        case 1:
            scale = 2.0f;
        set:
            part->scale.x = scale;
            part->scale.y = scale;
            break;
        }
        part = obj->part[1];
        obj_part_set_model(part, g_res_stage_b, k_stage_hazard_sprite_models[obj->variant]);
        part->active = 1;
        part->flags = DRAW_POS | DRAW_SCALE;
    }
}
