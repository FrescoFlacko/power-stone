/* @unit 0c0af7e8-0c0af9f0 -macsave=1 -extra=a=400 */
#include "game/game.h"

extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_part_set_model(ObjPart *p, char *res, char id);
extern GameState g_game_state;
extern StagePos g_stage_obj_pos_tbl[20];
extern Vec3 k_gimmick_09_scale;
extern char g_res_stage_b[];
extern int math_rand_next(void);
void stage_gimmick_09_update(GameObject *o);

void stage_gimmick_09_spawn(void)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = 2;
        o->flags = 1055;
        o->prio = 25;
        o->state = 0;
        o->timer = 0;
        o->count_a = 0;
        o->update = stage_gimmick_09_update;
        o->kind = 13;
        o->pos = g_stage_obj_pos_tbl[g_game_state.stage].pos[39];
        o->rot = g_stage_obj_pos_tbl[g_game_state.stage].rot[39];
        o->scale = k_gimmick_09_scale;
        obj_part_set_model(o->part[0], (char *)&g_res_stage_b, 39);
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
    }
}

void stage_gimmick_09_update(GameObject *o)
{
    int m;

    o->timer++;
    m = o->timer % 8 + 39;
    switch (o->state) {
    case 0:
        o->state++;
        o->alpha = 1.0f;
        o->scale.x = 0.0f;
        o->scale.z = 0.0f;
        break;
    case 1:
        obj_part_set_model(o->part[0], (char *)&g_res_stage_b, m);
        o->scale.x += 0.19999999f;
        o->scale.z += 0.19999999f;
        if (o->scale.x >= 1.0f)
            o->state++;
        break;
    case 2:
        obj_part_set_model(o->part[0], (char *)&g_res_stage_b, m);
        if (o->timer > 60)
            o->state++;
        break;
    case 3:
        obj_part_set_model(o->part[0], (char *)&g_res_stage_b, m);
        o->alpha -= 0.099999994f;
        if (o->timer > 70) {
            o->state++;
            o->visible = 0;
            o->count_a = math_rand_next() % 60 + 120;
            return;
        }
        break;
    case 4:
        if (o->timer > o->count_a) {
            o->state = 0;
            o->timer = 0;
            o->visible = 1;
        }
        break;
    }
}
