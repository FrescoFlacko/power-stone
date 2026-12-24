/* @unit 0c0ae9d0-0c0aeab8 -extra=a=400 */
/* Stage objects of type 8: solid parts that do nothing else. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    signed char type, f1, model, f3, hit_a, hit_b, rec_index, gimmick, f8, f9;
} GimmickRec;

/* Stage object type 8: empty step of mode 0 */
void stage_type08_mode_00_noop(GameObject *obj)
{
}

/* Stage object type 8: mode dispatcher. */
void stage_type08_update(GameObject *obj)
{
    switch (obj->mode) {
    case OBJ_MODE_FREE:
        stage_type08_mode_00_noop(obj);
        break;
    }
}

/* Creates one from its layout record. */
void stage_spawn_type08(GimmickRec *rec)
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
        obj->update = stage_type08_update;
        obj->kind = 8;
        obj->rec = (StageRec *)rec;
        obj->variant = rec->f1;
        obj->special_flag = PUSH_FIXED;
        obj->slide_off = rec->f9;
        obj->hit_a = 0;
        obj->hit_b = rec->hit_b;
        stage_obj_load_layout_pos(obj);
        obj->scale = k_stage_spawn_type08_scale;
        obj_part_set_model(obj->part[0], g_res_stage_b, rec->model);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
    }
}
