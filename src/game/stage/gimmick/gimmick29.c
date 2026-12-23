/* @unit 0c0b3d30-0c0b3ea0 -macsave=1 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    char m[4];
} ModelBank;


void stage_gimmick_29_spawn(StageRec *rec)
{
    GameObject *o;

    if ((o = obj_create(2, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = 2;
        o->flags = 15;
        o->prio = 25;
        o->state = 0;
        o->timer = 0;
        o->count_a = 0;
        o->update = stage_gimmick_29_update;
        o->kind = 13;
        o->rec = rec;
        o->hit_a = rec->hit_a;
        o->hit_b = rec->hit_b;
        obj_set_record(o, rec->rec_index);
        stage_obj_load_layout_pos(o);
        o->scale = k_gimmick_29_scale;
        o->hit_on[0] = 0;
        o->hit_on[1] = 1;
        o->hit_on[2] = 1;
        obj_part_set_model(o->part[0], &g_res_stage_b, 9);
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
    }
}

void stage_gimmick_29_update(GameObject *o)
{
    o->part[0]->rot.x += 0x100;
    o->part[0]->rot.x &= 0xFFFF;
    switch (o->state) {
    case 0:
        if (o->hit_count != 0) {
            o->state++;
            o->timer = 0;
        } else if (++o->timer >= 60) {
            o->timer = 0;
            o->hit_a = o->rec->hit_a;
            o->hit_b = o->rec->hit_b;
            obj_set_record(o, o->rec->rec_index);
        }
        break;
    default:
        if (++o->timer >= 60) {
            o->state = 0;
            o->timer = 0;
            o->hit_a = o->rec->hit_a;
            o->hit_b = o->rec->hit_b;
            obj_set_record(o, o->rec->rec_index);
        }
        break;
    }
}
