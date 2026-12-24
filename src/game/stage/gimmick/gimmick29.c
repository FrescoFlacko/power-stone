/* @unit 0c0b3d30-0c0b3ea0 -macsave=1 -extra=a=400 */
/* Gimmick 29: a turning part that hurts, with a fixed model. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    char m[4];
} ModelBank;


/* Gimmick 29: creates it with its attack record. */
void stage_gimmick_29_spawn(StageRec *rec)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_STAGE, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = SLOT_NONE;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->timer = 0;
        obj->count_a = 0;
        obj->update = stage_gimmick_29_update;
        obj->kind = 13;
        obj->rec = rec;
        obj->hit_a = rec->hit_a;
        obj->hit_b = rec->hit_b;
        obj_set_record(obj, rec->rec_index);
        stage_obj_load_layout_pos(obj);
        obj->scale = k_gimmick_29_scale;
        obj->hit_on[0] = 0;
        obj->hit_on[1] = 1;
        obj->hit_on[2] = 1;
        obj_part_set_model(obj->part[0], &g_res_stage_b, 9);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
    }
}

/* Gimmick 29: turns; after a hit it is harmless for 60 frames. */
void stage_gimmick_29_update(GameObject *obj)
{
    obj->part[0]->rot.x += 0x100;
    obj->part[0]->rot.x &= ANGLE_MASK;
    switch (obj->state) {
    case 0:
        if (obj->hit_count != 0) {
            obj->state++;
            obj->timer = 0;
        } else if (++obj->timer >= 60) {
            obj->timer = 0;
            obj->hit_a = obj->rec->hit_a;
            obj->hit_b = obj->rec->hit_b;
            obj_set_record(obj, obj->rec->rec_index);
        }
        break;
    default:
        if (++obj->timer >= 60) {
            obj->state = 0;
            obj->timer = 0;
            obj->hit_a = obj->rec->hit_a;
            obj->hit_b = obj->rec->hit_b;
            obj_set_record(obj, obj->rec->rec_index);
        }
        break;
    }
}
