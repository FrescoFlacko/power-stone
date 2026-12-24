/* @unit 0c0b0314-0c0b04d4 -extra=a=400 */
/* Gimmick 11, fixed pair: two animated parts that hurt. */
#include "game/globals.h"
#include "../include/ps1_constants.h"

extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_part_set_model(ObjPart *p, void *res, char id);
typedef struct {
    char p0[2];
    signed char model, f3, hit_a, hit_b, rec_index, gimmick, f8, f9;
} Cfg;
extern void obj_set_record(GameObject *o, int n);
extern void stage_obj_load_layout_pos(GameObject *o);
void stage_gimmick_11_spawn_b(Cfg *c, char k);
void stage_gimmick_11_update_b(GameObject *o);

/* Gimmick 11: spawns both halves */
void stage_gimmick_11_spawn_pair(Cfg *rec)
{
    stage_gimmick_11_spawn_b(rec, 0);
    stage_gimmick_11_spawn_b(rec, 1);
}

/* Gimmick 11: creates one half; the second starts half an animation later. */
void stage_gimmick_11_spawn_b(Cfg *rec, char k)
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
        obj->timer = 0;
        obj->count_a = k * 8;
        obj->update = stage_gimmick_11_update_b;
        obj->kind = 13;
        obj->rec = (StageRec *)rec;
        obj->special_flag = PUSH_FIXED;
        obj->hit_a = rec->hit_a;
        obj->hit_b = rec->hit_b;
        obj->rec_index = rec->rec_index;
        obj_set_record(obj, obj->rec_index);
        obj->hit_on[1] = 1;
        obj->hit_on[2] = 1;
        stage_obj_load_layout_pos(obj);
        obj->pos = k_gimmick_11_spawn_b_pos[k];
        obj->scale = k_gimmick_11_spawn_b_scale;
        obj_part_set_model(obj->part[0], g_res_stage_b, rec->model);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
    }
}

/* Gimmick 11: steps through 16 models. After a hit it is harmless for 60 frames. */
void stage_gimmick_11_update_b(GameObject *obj)
{
    if (++obj->count_a >= 16)
        obj->count_a = 0;
    obj_part_set_model(obj->part[0], g_res_stage_b,
                       ((Cfg *)((void *)obj->rec))->model + (signed char)obj->count_a);
    switch (obj->state) {
    case 0:
        if (obj->hit_count) {
            obj->state++;
            obj->timer = 0;
        } else if (++obj->timer >= 30) {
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
}
