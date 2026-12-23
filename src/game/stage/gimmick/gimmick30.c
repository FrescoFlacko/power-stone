/* @unit 0c0b3ea0-0c0b4010 -macsave=1 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    char m[4];
} ModelBank;
extern signed char obj_is_touched_by_landing_player(GameObject *);


void stage_gimmick_30_spawn(StageRec *rec)
{
    GameObject *o;

    if ((o = obj_create(4, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = 2;
        o->flags = 15;
        o->prio = 25;
        o->state = 0;
        o->sub = 0;
        o->update = stage_gimmick_30_update;
        o->kind = 15;
        o->rec = rec;
        o->hit_a = rec->hit_a;
        o->hit_b = rec->hit_b;
        o->hit_on[0] = 1;
        o->hit_on[1] = 1;
        o->hit_on[2] = 0;
        stage_obj_load_layout_pos(o);
        o->scale = k_gimmick_30_scale;
        obj_part_set_model(o->part[0], &g_res_stage_b, rec->model);
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
    }
}

void stage_gimmick_30_update(GameObject *o)
{
    switch (o->state) {
    case 0:
        if (obj_is_touched_by_landing_player(o) != 0) {
            o->state++;
            o->timer = 15;
        }
        break;
    case 1:
        if (o->timer % 2 != 0) {
            o->part[0]->pos.y = (float)o->timer * 5.0f / 15.0f;
        } else {
            o->part[0]->pos.y = -((float)o->timer * 5.0f) / 15.0f;
        }
        if (--o->timer <= 0) {
            o->part[0]->pos.y = 0.0f;
            o->state = 0;
        }
        break;
    }
}
