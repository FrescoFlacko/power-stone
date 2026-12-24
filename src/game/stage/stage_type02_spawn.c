/* @unit 0c0ae77c-0c0ae894 -extra=a=400 */
/* Stage objects of type 2: creation. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"


/* Creates one from its layout record. */
void stage_spawn_type02(StageRec *rec)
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
        obj->update = stage_type02_update;
        obj->kind = 2;
        obj->rec = rec;
        obj->variant = rec->variant;
        obj->special_flag = rec->special_flag;
        obj->slide_off = rec->slide_off;
        obj->hit_a = rec->hit_a;
        obj->hit_b = rec->hit_b;
        obj->rec_index = rec->rec_index;
        obj_set_record(obj, rec->rec_index);
        obj->hit_on[0] = 1;
        obj->hit_on[1] = 1;
        stage_obj_load_layout_pos(obj);
        obj->scale = k_stage_spawn_type02_scale;
        obj_part_set_model(obj->part[0], g_res_stage_b, rec->model);
        obj->part[0]->active = 1;
        obj->part[0]->flags = 0x1001;
        obj->part[0]->size = 1.39999998f;
    }
}
