/* @unit 0c0b4494-0c0b45dc -macsave=1 -extra=a=400 */
#include "game/game.h"

extern GameState g_game_state;
extern StagePos g_stage_obj_pos_tbl[20];
extern Vec3 k_gimmick_32_scale;
extern char g_res_stage_b[];
extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern void stage_gimmick_32_update(GameObject *o);

void stage_gimmick_32_spawn(StageRec *rec)
{
    GameObject *o;

    if ((o = obj_create(2, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = 2;
        o->flags = 9;
        o->prio = 25;
        o->state = 0;
        o->sub = 0;
        if (rec->f1 == 0) {
            o->timer = 0;
        } else {
            o->timer = 60;
        }
        o->count_a = 0;
        o->count_b = 1200;
        o->update = stage_gimmick_32_update;
        o->kind = 8;
        o->rec = rec;
        o->hit_a = rec->hit_a;
        o->hit_b = rec->hit_b;
        o->hit_on[0] = 1;
        o->hit_on[1] = 1;
        o->hit_on[2] = 0;
        o->special_flag = rec->f8;
        o->f2da = rec->f9;
        o->pos = g_stage_obj_pos_tbl[g_game_state.stage].pos[rec->model];
        o->rot = g_stage_obj_pos_tbl[g_game_state.stage].rot[rec->model];
        o->scale = k_gimmick_32_scale;
        obj_part_set_model(o->part[0], &g_res_stage_b, rec->model);
        o->part[0]->active = 1;
        o->part[0]->flags = 9;
    }
}
