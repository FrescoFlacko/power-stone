/* @unit 0c0b0e04-0c0b1028 -macsave=1 -extra=a=400 */
#include "game/game.h"

extern GameState g_game_state;
extern StagePos g_stage_obj_pos_tbl[12];
extern int g_res_stage_b;
extern Vec3 k_gimmick_18_pos_zero;
extern Vec3 k_gimmick_18_scale;
extern Rot3 k_gimmick_18_rot_a;
extern Vec3 k_gimmick_18_pos_b[4];
extern int k_gimmick_18_rot_b[4];
extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern void stage_gimmick_18_update(GameObject *o);

void stage_gimmick_18_spawn(void)
{
    GameObject *o;
    int i;

    if ((o = obj_create(5, 1, 9, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = 2;
        o->flags = 1;
        o->prio = 25;
        o->timer = 0;
        o->count_a = 0;
        o->count_b = 0;
        o->update = stage_gimmick_18_update;
        o->kind = 13;
        o->pos = k_gimmick_18_pos_zero;
        o->rot = k_gimmick_18_rot_a;
        o->scale = k_gimmick_18_scale;
        for (i = 0; i < 4; i++) {
            obj_part_set_model(o->part[i], &g_res_stage_b, 10);
            o->part[i]->active = 1;
            o->part[i]->flags = 5;
            o->part[i]->pos = k_gimmick_18_pos_b[i];
            o->part[i]->rot.y = k_gimmick_18_rot_b[i];
        }
        obj_part_set_model(o->part[4], &g_res_stage_b, 9);
        o->part[4]->active = 0;
        obj_part_set_model(o->part[5], &g_res_stage_b, 35);
        o->part[5]->active = 1;
        o->part[5]->flags = 5;
        o->part[5]->pos = g_stage_obj_pos_tbl[g_game_state.stage].pos[35];
        o->part[5]->rot = g_stage_obj_pos_tbl[g_game_state.stage].rot[35];
        obj_part_set_model(o->part[6], &g_res_stage_b, 34);
        o->part[6]->active = 0;
        obj_part_set_model(o->part[7], &g_res_stage_b, 42);
        o->part[7]->active = 1;
        o->part[7]->flags = 5;
        o->part[7]->pos = g_stage_obj_pos_tbl[g_game_state.stage].pos[42];
        o->part[7]->rot = g_stage_obj_pos_tbl[g_game_state.stage].rot[42];
        obj_part_set_model(o->part[8], &g_res_stage_b, 41);
        o->part[8]->active = 0;
    }
}
