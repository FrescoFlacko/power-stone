/* @unit 0c0b4494-0c0b45dc -macsave=1 -extra=a=400 */
/* Gimmick 32: a gun of the stage, creation. */
#include "game/game.h"
#include "../include/ps1_constants.h"

extern GameState g_game_state;
extern StagePos g_stage_obj_pos_tbl[20];
extern Vec3 k_gimmick_32_scale;
extern char g_res_stage_b[];
extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern void stage_gimmick_32_update(GameObject *o);

/* Gimmick 32: creates it; the second one starts 60 frames ahead, so that they do not fire together. */
void stage_gimmick_32_spawn(StageRec *rec)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_STAGE, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = SLOT_NONE;
        obj->flags = DRAW_POS | DRAW_ROT_Z;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        if (rec->variant == 0) {
            obj->timer = 0;
        } else {
            obj->timer = 60;
        }
        obj->count_a = 0;
        obj->count_b = 1200;
        obj->update = stage_gimmick_32_update;
        obj->kind = 8;
        obj->rec = rec;
        obj->hit_a = rec->hit_a;
        obj->hit_b = rec->hit_b;
        obj->hit_on[0] = 1;
        obj->hit_on[1] = 1;
        obj->hit_on[2] = 0;
        obj->special_flag = rec->special_flag;
        obj->slide_off = rec->slide_off;
        obj->pos = g_stage_obj_pos_tbl[g_game_state.stage].pos[rec->model];
        obj->rot = g_stage_obj_pos_tbl[g_game_state.stage].rot[rec->model];
        obj->scale = k_gimmick_32_scale;
        obj_part_set_model(obj->part[0], &g_res_stage_b, rec->model);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS | DRAW_ROT_Z;
    }
}
