/* @unit 0c0b0e04-0c0b1028 -macsave=1 -extra=a=400 */
/* Gimmick 18: moving textures, creation. */
#include "game/game.h"
#include "../include/ps1_constants.h"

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

/* Gimmick 18: creates its nine parts. */
void stage_gimmick_18_spawn(void)
{
    GameObject *obj;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 9, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = SLOT_NONE;
        obj->flags = DRAW_POS;
        obj->prio = LIGHTS_DEFAULT;
        obj->timer = 0;
        obj->count_a = 0;
        obj->count_b = 0;
        obj->update = stage_gimmick_18_update;
        obj->kind = 13;
        obj->pos = k_gimmick_18_pos_zero;
        obj->rot = k_gimmick_18_rot_a;
        obj->scale = k_gimmick_18_scale;
        for (i = 0; i < 4; i++) {
            obj_part_set_model(obj->part[i], &g_res_stage_b, 10);
            obj->part[i]->active = 1;
            obj->part[i]->flags = DRAW_POS | DRAW_ROT_Y;
            obj->part[i]->pos = k_gimmick_18_pos_b[i];
            obj->part[i]->rot.y = k_gimmick_18_rot_b[i];
        }
        obj_part_set_model(obj->part[4], &g_res_stage_b, 9);
        obj->part[4]->active = 0;
        obj_part_set_model(obj->part[5], &g_res_stage_b, 35);
        obj->part[5]->active = 1;
        obj->part[5]->flags = DRAW_POS | DRAW_ROT_Y;
        obj->part[5]->pos = g_stage_obj_pos_tbl[g_game_state.stage].pos[35];
        obj->part[5]->rot = g_stage_obj_pos_tbl[g_game_state.stage].rot[35];
        obj_part_set_model(obj->part[6], &g_res_stage_b, 34);
        obj->part[6]->active = 0;
        obj_part_set_model(obj->part[7], &g_res_stage_b, 42);
        obj->part[7]->active = 1;
        obj->part[7]->flags = DRAW_POS | DRAW_ROT_Y;
        obj->part[7]->pos = g_stage_obj_pos_tbl[g_game_state.stage].pos[42];
        obj->part[7]->rot = g_stage_obj_pos_tbl[g_game_state.stage].rot[42];
        obj_part_set_model(obj->part[8], &g_res_stage_b, 41);
        obj->part[8]->active = 0;
    }
}
