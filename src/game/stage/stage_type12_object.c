/* @unit 0c0ae894-0c0ae9d0 -extra=a=400 */
/* Stage objects of type 12: solid parts that a hit destroys. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    signed char type, f1, model, f3, hit_a, hit_b, rec_index, gimmick, f8, f9;
} GimmickRec;

/* Stage object type 12: empty step of mode 0 */
void stage_type12_mode_00_noop(GameObject *obj)
{
}

/* Stage object type 12: breaks and disappears for good. */
void stage_type12_mode_02(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        stage_obj_on_break(obj);
        obj->hit_on[1] = 1;
        obj->hit_on[2] = 1;
        obj->state++;
        break;
    case 1:
        obj_destroy(obj);
        break;
    }
}

/* Stage object type 12: mode dispatcher. */
void stage_type12_update(GameObject *obj)
{
    switch (obj->mode) {
    case OBJ_MODE_FREE:
        stage_type12_mode_00_noop(obj);
        break;
    case OBJ_MODE_BREAK:
        stage_type12_mode_02(obj);
        break;
    }
}

/* Creates one from its layout record. */
void stage_spawn_type12(GimmickRec *rec)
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
        obj->update = stage_type12_update;
        obj->kind = 12;
        obj->rec = (StageRec *)rec;
        obj->variant = rec->f1;
        obj->special_flag = rec->f8;
        obj->slide_off = rec->f9;
        obj->hit_on[0] = 1;
        obj->hit_b = rec->hit_b;
        stage_obj_load_layout_pos(obj);
        obj->scale = k_stage_spawn_type12_scale;
        obj_part_set_model(obj->part[0], g_res_stage_b, rec->model);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
    }
}
