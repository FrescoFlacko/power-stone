/* @unit 0c0aeee8-0c0af000 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"


void stage_spawn_type11(StageRec *rec)
{
    GameObject *o;

    if ((o = obj_create(2, 1, 2, 0)) != 0) {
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
        o->update = stage_type11_update;
        o->kind = 11;
        o->rec = rec;
        o->f30e = rec->f1;
        o->special_flag = rec->f8;
        o->f2da = rec->f9;
        o->timer = 0;
        o->count_a = 0;
        o->hit_a = 0;
        o->hit_b = rec->hit_b;
        stage_obj_load_layout_pos(o);
        o->scale = k_stage_spawn_type11_scale;
        o->pos.y += 1.0f;
        obj_part_set_model(o->part[0], g_res_stage_b, k_stage_type11_models[o->f30e][0]);
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
        obj_part_set_model(o->part[1], g_res_stage_b, k_stage_type11_models[o->f30e][1]);
        o->part[1]->active = 0;
    }
}
