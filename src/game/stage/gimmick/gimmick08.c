/* @unit 0c0af4ec-0c0af644 -macsave=1 -extra=a=400 */
/* Gimmick 8: eight moving parts, creation. */
#include "game/game.h"
#include "../include/ps1_constants.h"

extern GameState g_game_state;
extern StagePos g_stage_obj_pos_tbl[20];
extern Vec3 k_gimmick_08_pos;
extern Rot3 k_gimmick_08_rot;
extern Vec3 k_gimmick_08_scale;
extern signed char k_stage_gimmick_08_part_ids[8];
extern char g_res_stage_b[];
extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_part_set_model(ObjPart *p, char **res, char id);
extern void stage_gimmick_08_update(GameObject *o);

/* Gimmick 8: creates the parts at their stage positions. */
void stage_gimmick_08_spawn(void)
{
    GameObject *obj;
    signed char i;
    signed char id;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 8, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = SLOT_NONE;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->timer = 0;
        obj->update = stage_gimmick_08_update;
        obj->kind = 13;
        obj->pos = k_gimmick_08_pos;
        obj->rot = k_gimmick_08_rot;
        obj->scale = k_gimmick_08_scale;
        for (i = 0; i < 8; i++) {
            id = k_stage_gimmick_08_part_ids[i];
            obj_part_set_model(obj->part[i], &(*(char **)g_res_stage_b), id);
            obj->part[i]->active = 1;
            obj->part[i]->pos = g_stage_obj_pos_tbl[g_game_state.stage].pos[id];
            obj->part[i]->rot = g_stage_obj_pos_tbl[g_game_state.stage].rot[id];
            obj->part[i]->flags = DRAW_POS_ROT;
        }
        obj->part[3]->active = 0;
    }
}
