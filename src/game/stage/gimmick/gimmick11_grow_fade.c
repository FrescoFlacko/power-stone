/* @unit 0c0b0150-0c0b0314 -extra=a=400 */
/* Gimmick 11, visible part: grows, stays and fades at one of six places. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    char m[4];
} ModelBank;

/* Gimmick 11: creates it. */
void stage_gimmick_11_spawn(void)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = SLOT_NONE;
        obj->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->timer = 0;
        obj->update = stage_gimmick_11_update;
        obj->kind = 13;
        obj->rot = k_gimmick_11_rot;
        obj->scale = k_gimmick_11_scale;
        obj_part_set_model(obj->part[0], &g_res_stage_b, 14);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
    }
}

/* Gimmick 11: steps through eight models and picks a new place at random for each round. */
void stage_gimmick_11_update(GameObject *obj)
{
    int model;

    obj->timer++;
    model = obj->timer % 8 + 14;
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->alpha = 1.0f;
        obj->scale.y = 0.0f;
        obj->pos = k_gimmick_11_pos[math_rand_next() % 6];
        break;
    case 1:
        obj_part_set_model(obj->part[0], &g_res_stage_b, model);
        obj->scale.y += 0.19999999f;
        if (obj->scale.y >= 1.0f)
            obj->state++;
        break;
    case 2:
        obj_part_set_model(obj->part[0], &g_res_stage_b, model);
        if (obj->timer > 60)
            obj->state++;
        break;
    case 3:
        obj_part_set_model(obj->part[0], &g_res_stage_b, model);
        if (0U) /* no effect: steers SHC's registers */
            obj->state = model;
        obj->alpha -= 0.099999994f;
        if (obj->timer > 70) {
            obj->state++;
            obj->visible = 0;
        }
        break;
    case 4:
        if (obj->timer > 120) {
            obj->state = 0;
            obj->timer = 0;
            obj->visible = 1;
        }
        break;
    }
}
