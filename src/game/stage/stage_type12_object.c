/* @unit 0c0ae894-0c0ae9d0 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    signed char f0, f1, f2, f3, f4, f5, f6, kind, f8, f9;
} GimmickRec;

void stage_type12_mode_00_noop(GameObject *o)
{
}

void stage_type12_mode_02(GameObject *o)
{
    switch (o->state) {
    case 0:
        stage_obj_on_break(o);
        o->hit_on[1] = 1;
        o->hit_on[2] = 1;
        o->state++;
        break;
    case 1:
        obj_destroy(o);
        break;
    }
}

void stage_type12_update(GameObject *o)
{
    switch (o->mode) {
    case 0:
        stage_type12_mode_00_noop(o);
        break;
    case 2:
        stage_type12_mode_02(o);
        break;
    }
}

void stage_spawn_type12(GimmickRec *a)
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
        o->step = 0;
        o->step2 = 0;
        o->mode = 0;
        o->update = stage_type12_update;
        o->kind = 12;
        o->rec = (StageRec *)a;
        o->f30e = a->f1;
        o->special_flag = a->f8;
        o->f2da = a->f9;
        o->hit_on[0] = 1;
        o->hit_b = a->f5;
        stage_obj_load_layout_pos(o);
        o->scale = k_stage_spawn_type12_scale;
        obj_part_set_model(o->part[0], g_res_stage_b, a->f2);
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
    }
}
