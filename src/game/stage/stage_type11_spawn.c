/* @unit 0c0aeee8-0c0af000 -extra=a=400 */
/* Stage objects of type 11: conveyor belts, creation. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"


/* Creates a belt. It has two parts because the moving texture needs a copy of the model to start from. */
void stage_spawn_type11(StageRec *rec)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_STAGE, 1, 2, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = SLOT_NONE;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->step = 0;
        obj->step2 = 0;
        obj->mode = OBJ_MODE_FREE;
        obj->update = stage_type11_update;
        obj->kind = 11;
        obj->rec = rec;
        obj->variant = rec->variant;
        obj->special_flag = rec->special_flag;
        obj->slide_off = rec->slide_off;
        obj->timer = 0;
        obj->count_a = 0;
        obj->hit_a = 0;
        obj->hit_b = rec->hit_b;
        stage_obj_load_layout_pos(obj);
        obj->scale = k_stage_spawn_type11_scale;
        obj->pos.y += 1.0f;
        obj_part_set_model(obj->part[0], g_res_stage_b, k_stage_type11_models[obj->variant][0]);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
        obj_part_set_model(obj->part[1], g_res_stage_b, k_stage_type11_models[obj->variant][1]);
        obj->part[1]->active = 0;
    }
}
