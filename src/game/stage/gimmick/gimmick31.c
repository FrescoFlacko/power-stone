/* @unit 0c0b4010-0c0b4494 -macsave=1 -extra=a=400 */
#include "game/game.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *part, void *res, int id);
typedef struct {
    char m[4];
} ModelBank;
extern char g_res_stage_b[];
#define RND(n) ((unsigned int)(math_rand_float() * 255.0f) % (n))
extern float math_rand_float(void);
extern StagePos g_stage_obj_pos_tbl[10];
extern GameState g_game_state;
#define ANG(d) ((int)((float)(d)*65536.0f / 360.0f + 0.5f) & 0xFFFF)
extern void mdl_vtx_iter_begin(void *, void *);
extern int mdl_vtx_iter_next(void);
extern void mdl_vtx_get_pos(Vec3 *v);
extern void mdl_vtx_set_pos(Vec3 *v);
extern float math_sin_angle16(int a);

void stage_gimmick_31_update(GameObject *o)
{
    void *mdl;
    Vec3 v;

    switch (o->f0c) {
    case 0:
        switch (o->state) {
        case 0:
            o->state++;
            o->timer = 0;
            mdl_vtx_iter_begin(mdl, mdl = ((void *)o->part[0]->model));
            while (!mdl_vtx_iter_next()) {
                mdl_vtx_get_pos(&v);
                v.y = 0.0f;
                mdl_vtx_set_pos(&v);
            }
            break;
        case 1:
            o->count_a = 0;
            mdl_vtx_iter_begin(mdl, mdl = ((void *)o->part[0]->model));
            while (!mdl_vtx_iter_next()) {
                mdl_vtx_get_pos(&v);
                v.y = math_sin_angle16(ANG(o->timer + o->count_a)) * 25.0f;
                mdl_vtx_set_pos(&v);
                o->count_a += 30;
            }
            o->timer += 2;
            if (o->timer >= 360)
                o->timer = 0;
            break;
        }
        break;
    case 1:
        switch (o->state) {
        case 0:
            o->state++;
            o->timer = 0;
            mdl_vtx_iter_begin(mdl, mdl = ((void *)o->part[0]->model));
            while (!mdl_vtx_iter_next()) {
                mdl_vtx_get_pos(&v);
                v.z = 0.0f;
                mdl_vtx_set_pos(&v);
            }
            break;
        case 1:
            o->count_a = 0;
            mdl_vtx_iter_begin(mdl, mdl = ((void *)o->part[0]->model));
            while (!mdl_vtx_iter_next()) {
                mdl_vtx_get_pos(&v);
                v.z = v.x * math_sin_angle16(ANG(o->timer + o->count_a)) * 0.049999997f;
                mdl_vtx_set_pos(&v);
                o->count_a += 30;
            }
            o->timer += 30;
            if (o->timer >= 360)
                o->timer = 0;
            break;
        }
        break;
    case 2:
        switch (o->state) {
        case 0:
            o->state++;
            o->timer = 0;
            mdl_vtx_iter_begin(mdl, mdl = ((void *)o->part[0]->model));
            while (!mdl_vtx_iter_next()) {
                mdl_vtx_get_pos(&v);
                v.x = 0.0f;
                mdl_vtx_set_pos(&v);
            }
            break;
        case 1:
            o->count_a = 0;
            mdl_vtx_iter_begin(mdl, mdl = ((void *)o->part[0]->model));
            while (!mdl_vtx_iter_next()) {
                mdl_vtx_get_pos(&v);
                v.x = v.y * (math_sin_angle16(ANG(o->timer + o->count_a)) + 1.0f) * 0.01f;
                mdl_vtx_set_pos(&v);
                o->count_a += 30;
            }
            o->timer += 2;
            if (o->timer >= 360)
                o->timer = 0;
            break;
        }
        break;
    case 3:
        switch (o->state) {
        case 0:
            o->state++;
            o->timer = 0;
            mdl_vtx_iter_begin(mdl, mdl = ((void *)o->part[0]->model));
            while (!mdl_vtx_iter_next()) {
                mdl_vtx_get_pos(&v);
                v.z = 0.0f;
                mdl_vtx_set_pos(&v);
            }
            break;
        case 1:
            o->count_a = 0;
            mdl_vtx_iter_begin(mdl, mdl = ((void *)o->part[0]->model));
            while (!mdl_vtx_iter_next()) {
                mdl_vtx_get_pos(&v);
                v.z = v.x * math_sin_angle16(ANG(o->timer + o->count_a)) * 0.03f;
                mdl_vtx_set_pos(&v);
                o->count_a += 30;
            }
            o->timer += 5;
            if (o->timer >= 360)
                o->timer = 0;
            break;
        }
        break;
    }
}

void stage_gimmick_31_spawn(StageRec *rec)
{
    GameObject *o;
    ObjPart *part;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = 2;
        o->flags = 1;
        o->prio = 25;
        o->state = 0;
        o->sub = 0;
        o->f0c = rec->f1;
        o->timer = 0;
        o->count_a = 0;
        o->count_b = 0;
        o->update = stage_gimmick_31_update;
        o->kind = 13;
        o->pos = g_stage_obj_pos_tbl[g_game_state.stage].pos[rec->model];
        o->rot = g_stage_obj_pos_tbl[g_game_state.stage].rot[rec->model];
        part = o->part[0];
        obj_part_set_model(part, &g_res_stage_b, rec->model);
        part->active = 1;
        part->flags = 1;
    }
}
