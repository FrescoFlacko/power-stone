/* @unit 0c0aeca8-0c0aed9c -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    signed char f0, f1, f2, f3, f4, f5, f6, kind, f8, f9;
} GimmickRec;
extern void (*g_stage_gimmick_spawn_tbl[])(GimmickRec *);

void stage_spawn_gimmick_by_kind(GimmickRec *a)
{
    g_stage_gimmick_spawn_tbl[a->kind](a);
}

void stage_gimmick_03_04_spawn(GimmickRec *a)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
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
        o->update = stage_gimmick_03_04_update;
        o->kind = 13;
        o->rec = (StageRec *)a;
        o->f30e = a->f1;
        o->special_flag = a->f8;
        o->f2da = a->f9;
        o->hit_a = a->f4;
        o->hit_b = a->f5;
        stage_obj_load_layout_pos(o);
        o->scale = k_gimmick_03_04_scale;
        obj_part_set_model(o->part[0], g_res_stage_b, a->f2);
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
    }
}

void stage_gimmick_03_04_update(GameObject *o)
{
}
