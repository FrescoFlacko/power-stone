/* @unit 0c0b4c0c-0c0b4d54 -macsave=1 -extra=a=400 */
#include "game/game.h"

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

void stage_gimmick_35_spawn(void)
{
    GameObject *o;
    ObjPart *p;
    signed char i, n;

    if ((o = obj_create(5, 1, 2, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = 2;
        if (0U) {
            o->slot = 2;
            o->flags = 15;
        }
        o->flags = 15;
        o->prio = 25;
        o->state = 0;
        o->timer = 0;
        o->update = stage_gimmick_35_update;
        o->kind = 13;
        o->pos = k_gimmick_35_pos;
        o->rot = k_gimmick_35_rot;
        o->scale = k_gimmick_35_scale;
        for (i = 0; i < 2; i++) {
            n = k_stage_gimmick_35_part_ids[i];
            p = o->part[i];
            obj_part_set_model(p, g_res_stage_b, n);
            p->active = 1;
            if (0U)
                p->active = 1;
            p->flags = 15;
            if (0U)
                p->flags = 3;
            p->pos = g_stage_obj_pos_tbl[g_game_state.stage].pos[n];
            p->rot = g_stage_obj_pos_tbl[g_game_state.stage].rot[n];
        }
    }
}
