/* @unit 0c0b476c-0c0b4a18 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    char p0[2];
    signed char model;
} Cfg;

void stage_gimmick_33_spawn(Cfg *c)
{
    GameObject *o;
    register ObjPart *p;
    int i;

    if ((o = obj_create(5, 1, 3, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = 2;
        o->flags = 1;
        o->prio = 25;
        o->state = 0;
        o->sub = 0;
        o->update = stage_gimmick_33_update;
        o->kind = 13;
        o->pos.y = 1500.0f;
        for (i = 0; i < 3; i++) {
            p = o->part[i];
            obj_part_set_model(p, g_res_stage_b, c->model + i);
            p->active = 1;
            p->flags = 561;
            p->color.r = 1.0f;
            p->color.g = 1.0f;
            p->color.b = 1.0f;
            p->scale.x = 20.0f;
            p->scale.y = 20.0f;
            p->scale.z = 20.0f;
        }
    }
}

void stage_gimmick_33_update(GameObject *o)
{
    ObjPart *p;
    int i;

    if (game_should_end_effects()) {
        o->visible = 0;
        return;
    }
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 0;
        o->pos.x = math_rand_float() * 4000.0f + 6000.0f;
        o->pos.z = math_rand_float() * 5000.0f;
        for (i = 0; i < 3; i++) {
            p = o->part[i];
            p->color.r = 1.0f;
            p->color.g = 1.0f;
            p->color.b = 1.0f;
        }
        o->part[2]->active = 1;
        if (math_rand_next() % 3) {
            o->part[0]->active = 1;
            o->part[1]->active = 0;
            snd_play_stage_obj_se(g_stage_id, 2, 7);
        } else {
            o->part[0]->active = 0;
            o->part[1]->active = 1;
        }
        break;
    case 1:
        o->state++;
        o->part[2]->active = 0;
        break;
    case 2:
        p = o->part[0];
        p->color.r -= p->color.r * 0.0399999991f;
        p->color.g -= p->color.g * 0.0399999991f;
        p->color.b -= p->color.b * 0.02f;
        o->part[1]->color.r = p->color.r;
        o->part[1]->color.g = p->color.g;
        o->part[1]->color.b = p->color.b;
        if (++o->timer > 120) {
            o->state++;
            o->timer = math_rand_next() % 60;
            o->part[0]->active = 0;
            o->part[1]->active = 0;
        }
        break;
    case 3:
        if (--o->timer < 0)
            o->state = 0;
        break;
    }
}
