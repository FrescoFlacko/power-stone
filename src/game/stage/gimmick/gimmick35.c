/* @unit 0c0b4c0c-0c0b4d54 -macsave=1 -extra=a=400 */
/* Gimmick 35: two turning decorations, creation. */
#include "game/game.h"
#include "../include/ps1_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *part, void *res, char id);
extern ResModel g_spr_bank_player_fx[2];
extern GameState g_game_state;
extern StagePos g_stage_obj_pos_tbl[16];
extern char g_res_stage_b[];
extern Vec3 k_gimmick_35_pos;
extern Vec3 k_gimmick_35_scale;
extern Rot3 k_gimmick_35_rot;
extern signed char k_stage_gimmick_35_part_ids[];
extern void stage_gimmick_35_update(GameObject *o);

/* Gimmick 35: creates the two parts. */
void stage_gimmick_35_spawn(void)
{
    GameObject *obj;
    ObjPart *part;
    signed char i, model;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 2, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = SLOT_NONE;
        if (0U) { /* no effect: steers SHC's registers */
            obj->slot = SLOT_NONE;
            obj->flags = DRAW_POS_ROT;
        }
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->timer = 0;
        obj->update = stage_gimmick_35_update;
        obj->kind = 13;
        obj->pos = k_gimmick_35_pos;
        obj->rot = k_gimmick_35_rot;
        obj->scale = k_gimmick_35_scale;
        for (i = 0; i < 2; i++) {
            model = k_stage_gimmick_35_part_ids[i];
            part = obj->part[i];
            obj_part_set_model(part, g_res_stage_b, model);
            part->active = 1;
            if (0U) /* no effect: steers SHC's registers */
                part->active = 1;
            part->flags = DRAW_POS_ROT;
            if (0U) /* no effect: steers SHC's registers */
                part->flags = DRAW_POS | DRAW_ROT_X;
            part->pos = g_stage_obj_pos_tbl[g_game_state.stage].pos[model];
            part->rot = g_stage_obj_pos_tbl[g_game_state.stage].rot[model];
        }
    }
}
