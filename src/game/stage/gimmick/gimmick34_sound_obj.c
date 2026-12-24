/* @unit 0c0b4a18-0c0b4c0c -extra=a=400 */
/* Gimmick 34: a pendulum that hurts. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    char p0[2];
    signed char model, f3, hit_a, hit_b, rec_index, gimmick, f8, f9;
} Cfg;
#define DEG(x) ((int)((x)*ANGLE_TURN / DEGREES_TURN + 0.5f) & 0xFFFF)

/* Gimmick 34: creates it with its attack record. */
void stage_gimmick_34_spawn(Cfg *rec)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_STAGE, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = SLOT_NONE;
        obj->flags = DRAW_POS | DRAW_ROT_Z;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->timer = 0;
        obj->count_a = 0;
        obj->update = stage_gimmick_34_update;
        obj->kind = 13;
        obj->rec = (StageRec *)rec;
        obj->special_flag = rec->f8;
        obj->slide_off = rec->f9;
        obj->hit_a = rec->hit_a;
        obj->hit_b = rec->hit_b;
        obj->rec_index = rec->rec_index;
        obj_set_record(obj, obj->rec_index);
        stage_obj_load_layout_pos(obj);
        obj->scale = k_gimmick_34_scale;
        obj_part_set_model(obj->part[0], g_res_stage_b, rec->model);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS;
    }
}

/* Gimmick 34: swings on a sine curve, one round in 180 frames, and sounds twice a round. After a hit it is
   harmless for 60 frames. */
void stage_gimmick_34_update(GameObject *obj)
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
    obj->count_a += 2;
    if (obj->count_a >= 360)
        obj->count_a = 0;
    obj->rot.z =
        (int)(math_sin_angle16(DEG(obj->count_a)) * 851968.0f / DEGREES_TURN + 0.5f) & ANGLE_MASK;
    if (obj->count_a == 134 || obj->count_a == 314)
        snd_play_stage_obj_se(g_stage_id, 2, 1);
}
