/* @unit 0c0b0150-0c0b0314 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    char m[4];
} ModelBank;

void stage_gimmick_11_spawn(void)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = 2;
        o->flags = 0x41F;
        o->prio = 25;
        o->state = 0;
        o->timer = 0;
        o->update = stage_gimmick_11_update;
        o->kind = 13;
        o->rot = k_gimmick_11_rot;
        o->scale = k_gimmick_11_scale;
        obj_part_set_model(o->part[0], &g_res_stage_b, 14);
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
    }
}

void stage_gimmick_11_update(GameObject *o)
{
    int model;

    o->timer++;
    model = o->timer % 8 + 14;
    switch (o->state) {
    case 0:
        o->state++;
        o->alpha = 1.0f;
        o->scale.y = 0.0f;
        o->pos = k_gimmick_11_pos[math_rand_next() % 6];
        break;
    case 1:
        obj_part_set_model(o->part[0], &g_res_stage_b, model);
        o->scale.y += 0.19999999f;
        if (o->scale.y >= 1.0f)
            o->state++;
        break;
    case 2:
        obj_part_set_model(o->part[0], &g_res_stage_b, model);
        if (o->timer > 60)
            o->state++;
        break;
    case 3:
        obj_part_set_model(o->part[0], &g_res_stage_b, model);
        if (0U)
            o->state = model;
        o->alpha -= 0.099999994f;
        if (o->timer > 70) {
            o->state++;
            o->visible = 0;
        }
        break;
    case 4:
        if (o->timer > 120) {
            o->state = 0;
            o->timer = 0;
            o->visible = 1;
        }
        break;
    }
}
