/* @unit 0c0aeca8-0c0aed9c -extra=a=400 */
/* Gimmicks 3 and 4: static decoration. Also the creation of all gimmicks. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    signed char type, f1, model, f3, hit_a, hit_b, rec_index, gimmick, f8, f9;
} GimmickRec;
extern void (*g_stage_gimmick_spawn_tbl[])(GimmickRec *);

/* Calls the spawn function of the gimmick number in the layout record. */
void stage_spawn_gimmick_by_kind(GimmickRec *rec)
{
    g_stage_gimmick_spawn_tbl[rec->gimmick](rec);
}

/* Gimmicks 3 and 4: creates the model. */
void stage_gimmick_03_04_spawn(GimmickRec *rec)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = SLOT_NONE;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->step = 0;
        obj->step2 = 0;
        obj->mode = 0;
        obj->update = stage_gimmick_03_04_update;
        obj->kind = 13;
        obj->rec = (StageRec *)rec;
        obj->variant = rec->f1;
        obj->special_flag = rec->f8;
        obj->slide_off = rec->f9;
        obj->hit_a = rec->hit_a;
        obj->hit_b = rec->hit_b;
        stage_obj_load_layout_pos(obj);
        obj->scale = k_gimmick_03_04_scale;
        obj_part_set_model(obj->part[0], g_res_stage_b, rec->model);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
    }
}

/* Gimmicks 3 and 4: nothing to do. */
void stage_gimmick_03_04_update(GameObject *obj)
{
}
