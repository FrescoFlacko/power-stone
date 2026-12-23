/* @unit 0c0ae77c-0c0ae894 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"


void stage_spawn_type02(StageRec *rec)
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
        o->update = stage_type02_update;
        o->kind = 2;
        o->rec = rec;
        o->f30e = rec->f1;
        o->special_flag = rec->f8;
        o->f2da = rec->f9;
        o->hit_a = rec->hit_a;
        o->hit_b = rec->hit_b;
        o->rec_index = rec->rec_index;
        obj_set_record(o, rec->rec_index);
        o->hit_on[0] = 1;
        o->hit_on[1] = 1;
        stage_obj_load_layout_pos(o);
        o->scale = k_stage_spawn_type02_scale;
        obj_part_set_model(o->part[0], g_res_stage_b, rec->model);
        o->part[0]->active = 1;
        o->part[0]->flags = 0x1001;
        o->part[0]->size = 1.39999998f;
    }
}
