/* @unit 0c0af2f4-0c0af448 -extra=a=400 */
/* Gimmick 6: a turning part that hurts. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"


/* Gimmick 6: creates it with its attack record. */
void stage_gimmick_06_spawn(StageRec *rec)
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
        obj->update = stage_gimmick_06_update;
        obj->kind = 13;
        obj->rec = rec;
        obj->variant = rec->variant;
        obj->special_flag = rec->special_flag;
        obj->slide_off = rec->slide_off;
        obj->hit_a = rec->hit_a;
        obj->hit_b = rec->hit_b;
        obj->rec_index = rec->rec_index;
        obj_set_record(obj, obj->rec_index);
        stage_obj_load_layout_pos(obj);
        obj->scale = k_gimmick_06_scale;
        obj_part_set_model(obj->part[0], g_res_stage_b, rec->model);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS | DRAW_ROT_X;
    }
}

/* Gimmick 6: turns by 2 degrees a frame. After a hit it is harmless for 60 frames. */
void stage_gimmick_06_update(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        if (obj->hit_count) {
            obj->state++;
            obj->timer = 0;
        } else if (++obj->timer >= 60) {
            obj->timer = 0;
            obj_set_record(obj, obj->rec_index);
        }
        break;
    default:
        if (++obj->timer >= 60) {
            obj->state = 0;
            obj->timer = 0;
            obj_set_record(obj, obj->rec_index);
        }
        break;
    }
    obj->part[0]->rot.x -= 0x16C;
}
