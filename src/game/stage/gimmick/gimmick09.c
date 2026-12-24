/* @unit 0c0af7e8-0c0af9f0 -macsave=1 -extra=a=400 */
/* Gimmick 9: an animated effect that grows, stays and fades, over and over. */
#include "game/game.h"
#include "../include/ps1_constants.h"

extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_part_set_model(ObjPart *p, char *res, char id);
extern GameState g_game_state;
extern StagePos g_stage_obj_pos_tbl[20];
extern Vec3 k_gimmick_09_scale;
extern char g_res_stage_b[];
extern int math_rand_next(void);
void stage_gimmick_09_update(GameObject *o);

/* Gimmick 9: creates it. */
void stage_gimmick_09_spawn(void)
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
        obj->count_a = 0;
        obj->update = stage_gimmick_09_update;
        obj->kind = 13;
        obj->pos = g_stage_obj_pos_tbl[g_game_state.stage].pos[39];
        obj->rot = g_stage_obj_pos_tbl[g_game_state.stage].rot[39];
        obj->scale = k_gimmick_09_scale;
        obj_part_set_model(obj->part[0], (char *)&g_res_stage_b, 39);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
    }
}

/* Gimmick 9: steps through eight models; grows, stays until frame 60, fades and starts again. */
void stage_gimmick_09_update(GameObject *obj)
{
    int model;

    obj->timer++;
    model = obj->timer % 8 + 39;
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->alpha = 1.0f;
        obj->scale.x = 0.0f;
        obj->scale.z = 0.0f;
        break;
    case 1:
        obj_part_set_model(obj->part[0], (char *)&g_res_stage_b, model);
        obj->scale.x += 0.19999999f;
        obj->scale.z += 0.19999999f;
        if (obj->scale.x >= 1.0f)
            obj->state++;
        break;
    case 2:
        obj_part_set_model(obj->part[0], (char *)&g_res_stage_b, model);
        if (obj->timer > 60)
            obj->state++;
        break;
    case 3:
        obj_part_set_model(obj->part[0], (char *)&g_res_stage_b, model);
        obj->alpha -= 0.099999994f;
        if (obj->timer > 70) {
            obj->state++;
            obj->visible = 0;
            obj->count_a = math_rand_next() % 60 + 120;
            return;
        }
        break;
    case 4:
        if (obj->timer > obj->count_a) {
            obj->state = 0;
            obj->timer = 0;
            obj->visible = 1;
        }
        break;
    }
}
