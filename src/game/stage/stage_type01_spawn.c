/* @unit 0c0ae09e-0c0ae1b4 -extra=a=400 */
/* Stage objects of type 1: creation. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"


/* Creates one from its layout record. */
void stage_spawn_type01(StageRec *rec)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_STAGE, 1, 1, 0)) != 0) {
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
        obj->update = stage_type01_update;
        obj->kind = 1;
        obj->rec = rec;
        obj->variant = rec->variant;
        obj->special_flag = rec->special_flag;
        obj->slide_off = rec->slide_off;
        obj->rec_index = rec->rec_index;
        obj->hit_a = rec->hit_a;
        obj->hit_b = rec->hit_b;
        /* The older name misleads: this column holds the shadow size (byte 9 of the g_proj_def_tbl row). */
        obj->shadow_size = k_stage_type01_break_counts[rec->rec_index][0];
        stage_obj_load_layout_pos(obj);
        obj->scale = k_stage_spawn_type01_scale;
        obj_part_set_model(obj->part[0], g_res_stage_b, rec->model);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS;
        if (g_stage_id == 9) {
            obj->flags |= 0x800;
        }
    }
}
