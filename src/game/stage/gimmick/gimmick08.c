/* @unit 0c0af4ec-0c0af644 -macsave=1 -extra=a=400 */
#include "game/game.h"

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

void stage_gimmick_08_spawn(void)
{
    GameObject *o;
    signed char i;
    signed char id;

    if ((o = obj_create(5, 1, 8, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = 2;
        o->flags = 15;
        o->prio = 25;
        o->state = 0;
        o->timer = 0;
        o->update = stage_gimmick_08_update;
        o->kind = 13;
        o->pos = k_gimmick_08_pos;
        o->rot = k_gimmick_08_rot;
        o->scale = k_gimmick_08_scale;
        for (i = 0; i < 8; i++) {
            id = k_stage_gimmick_08_part_ids[i];
            obj_part_set_model(o->part[i], &(*(char **)g_res_stage_b), id);
            o->part[i]->active = 1;
            o->part[i]->pos = g_stage_obj_pos_tbl[g_game_state.stage].pos[id];
            o->part[i]->rot = g_stage_obj_pos_tbl[g_game_state.stage].rot[id];
            o->part[i]->flags = 15;
        }
        o->part[3]->active = 0;
    }
}
