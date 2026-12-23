/* @unit 0c0af2f4-0c0af448 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"


void stage_gimmick_06_spawn(StageRec *rec)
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
        o->update = stage_gimmick_06_update;
        o->kind = 13;
        o->rec = rec;
        o->f30e = rec->f1;
        o->special_flag = rec->f8;
        o->f2da = rec->f9;
        o->hit_a = rec->hit_a;
        o->hit_b = rec->hit_b;
        o->rec_index = rec->rec_index;
        obj_set_record(o, o->rec_index);
        stage_obj_load_layout_pos(o);
        o->scale = k_gimmick_06_scale;
        obj_part_set_model(o->part[0], g_res_stage_b, rec->model);
        o->part[0]->active = 1;
        o->part[0]->flags = 3;
    }
}

void stage_gimmick_06_update(GameObject *o)
{
    switch (o->state) {
    case 0:
        if (o->hit_count) {
            o->state++;
            o->timer = 0;
        } else if (++o->timer >= 60) {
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
    o->part[0]->rot.x -= 0x16C;
}
