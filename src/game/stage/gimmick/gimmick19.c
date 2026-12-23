/* @unit 0c0b110c-0c0b1264 -macsave=1 -extra=a=400 */
#include "game/game.h"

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

void stage_gimmick_19_spawn(StageRec *rec)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 2, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = 2;
        o->flags = 1;
        o->prio = 25;
        o->timer = 0;
        o->count_a = 0;
        o->update = stage_gimmick_19_update;
        o->kind = rec->f1;
        o->pos = k_gimmick_19_pos;
        o->rot = k_gimmick_19_rot;
        o->scale = k_gimmick_19_scale;
        obj_part_set_model(o->part[0], &g_res_stage_b, k_stage_gimmick_19_defs[o->kind].f2);
        o->part[0]->active = 1;
        o->part[0]->flags = 1;
        o->part[0]->pos = g_stage_obj_pos_tbl[g_game_state.stage].pos[k_stage_gimmick_19_defs[o->kind].f2];
        o->part[0]->rot = g_stage_obj_pos_tbl[g_game_state.stage].rot[k_stage_gimmick_19_defs[o->kind].f2];
        obj_part_set_model(o->part[1], &g_res_stage_b, k_stage_gimmick_19_defs[o->kind].f0);
        o->part[1]->active = 1;
    }
}
