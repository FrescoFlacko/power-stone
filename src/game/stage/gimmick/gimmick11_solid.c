/* @unit 0c0b0314-0c0b04d4 -extra=a=400 */
#include "game/globals.h"

extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_part_set_model(ObjPart *p, void *res, char id);
typedef struct {
    char p0[2];
    signed char model, f3, f4, f5, f6, f7, f8, f9;
} Cfg;
extern void obj_set_record(GameObject *o, int n);
extern void stage_obj_load_layout_pos(GameObject *o);
void stage_gimmick_11_spawn_b(Cfg *c, char k);
void stage_gimmick_11_update_b(GameObject *o);

void stage_gimmick_11_spawn_pair(Cfg *c)
{
    stage_gimmick_11_spawn_b(c, 0);
    stage_gimmick_11_spawn_b(c, 1);
}

void stage_gimmick_11_spawn_b(Cfg *c, char k)
{
    GameObject *o;

    if ((o = obj_create(2, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = 2;
        o->flags = 15;
        o->prio = 25;
        o->state = 0;
        o->sub = 0;
        o->timer = 0;
        o->count_a = k * 8;
        o->update = stage_gimmick_11_update_b;
        o->kind = 13;
        o->rec = (StageRec *)c;
        o->special_flag = 1;
        o->hit_a = c->f4;
        o->hit_b = c->f5;
        o->rec_index = c->f6;
        obj_set_record(o, o->rec_index);
        o->hit_on[1] = 1;
        o->hit_on[2] = 1;
        stage_obj_load_layout_pos(o);
        o->pos = k_gimmick_11_spawn_b_pos[k];
        o->scale = k_gimmick_11_spawn_b_scale;
        obj_part_set_model(o->part[0], g_res_stage_b, c->model);
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
    }
}

void stage_gimmick_11_update_b(GameObject *o)
{
    if (++o->count_a >= 16)
        o->count_a = 0;
    obj_part_set_model(o->part[0], g_res_stage_b,
                       ((Cfg *)((void *)o->rec))->model + (signed char)o->count_a);
    switch (o->state) {
    case 0:
        if (o->hit_count) {
            o->state++;
            o->timer = 0;
        } else if (++o->timer >= 30) {
            o->timer = 0;
            obj_set_record(o, o->rec_index);
        }
        break;
    default:
        if (++o->timer >= 60) {
            o->state = 0;
            o->timer = 0;
            obj_set_record(o, o->rec_index);
        }
        break;
    }
}
