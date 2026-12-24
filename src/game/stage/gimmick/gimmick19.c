/* @unit 0c0b110c-0c0b1264 -macsave=1 -extra=a=400 */
/* Gimmick 19: a moving texture, creation. */
#include "game/game.h"
#include "../include/ps1_constants.h"

typedef struct {
    short f0;
    short f2;
    int f4;
} Entry19;
extern GameState g_game_state;
extern StagePos g_stage_obj_pos_tbl[20];
extern Vec3 k_gimmick_19_pos;
extern Rot3 k_gimmick_19_rot;
extern Vec3 k_gimmick_19_scale;
extern Entry19 k_stage_gimmick_19_defs[];
extern char g_res_stage_b[];
extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern void stage_gimmick_19_update(GameObject *o);

/* Gimmick 19: creates the part that is drawn and the copy from which the texture is taken. */
void stage_gimmick_19_spawn(StageRec *rec)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 2, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = SLOT_NONE;
        obj->flags = DRAW_POS;
        obj->prio = LIGHTS_DEFAULT;
        obj->timer = 0;
        obj->count_a = 0;
        obj->update = stage_gimmick_19_update;
        obj->kind = rec->variant;
        obj->pos = k_gimmick_19_pos;
        obj->rot = k_gimmick_19_rot;
        obj->scale = k_gimmick_19_scale;
        obj_part_set_model(obj->part[0], &g_res_stage_b, k_stage_gimmick_19_defs[obj->kind].f2);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS;
        obj->part[0]->pos =
            g_stage_obj_pos_tbl[g_game_state.stage].pos[k_stage_gimmick_19_defs[obj->kind].f2];
        obj->part[0]->rot =
            g_stage_obj_pos_tbl[g_game_state.stage].rot[k_stage_gimmick_19_defs[obj->kind].f2];
        obj_part_set_model(obj->part[1], &g_res_stage_b, k_stage_gimmick_19_defs[obj->kind].f0);
        obj->part[1]->active = 1;
    }
}
