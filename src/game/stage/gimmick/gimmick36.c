/* @unit 0c0b4dc4-0c0b5298 -macsave=1 -extra=a=400 */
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
extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
#define ABS(x) ((x) < 0.0f ? -(x) : (x))
extern CamRecord g_cam_records[];
extern signed char g_cam_focus_player;
extern Vec3 k_gimmick_36_scale;
extern int game_is_boss_event_active(void);
extern void cam_set_priority(int a, int b);
extern int cam_request_mode_with_args(char, unsigned char, Vec3 *, Vec3 *);
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
void stage_gimmick_36_update(GameObject *o);
void stage_gimmick_36_update_b(GameObject *o);
void stage_gimmick_36_spawn_b(GameObject *src);

void stage_gimmick_36_spawn(StageRec *rec)
{
    GameObject *o;
    ObjPart *part;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = 2;
        o->flags = 31;
        o->prio = 25;
        o->state = 0;
        o->timer = 0;
        o->update = stage_gimmick_36_update;
        o->pos = g_stage_obj_pos_tbl[g_game_state.stage].pos[rec->model];
        o->rot = g_stage_obj_pos_tbl[g_game_state.stage].rot[rec->model];
        o->scale = k_gimmick_36_scale;
        o->count_c = rec->model;
        part = o->part[0];
        obj_part_set_model(part, &g_res_stage_b, o->count_c);
        part->active = 1;
        part->flags = 31;
    }
}

void stage_gimmick_36_update(GameObject *o)
{
    char id;
    Fighter *pl;
    float b, a;
    Vec3 v;

    id = -g_cam_focus_player;
    id += 2;
    o->rot.y += 0x100;
    o->rot.y &= 0xFFFF;
    switch (o->state) {
    case 0:
        if (game_is_boss_event_active()) {
            o->state++;
            o->sub = 0;
            o->timer = 0;
            o->count_a = 0;
        }
        break;
    case 1:
        o->timer++;
        if (o->timer >= 410) {
            cam_set_priority(0, 64);
            cam_request_mode_with_args(4, 64, &o->pos, &g_players[id].pos);
            g_cam_records->step = 4;
        }
        if (o->timer >= 420) {
            o->state++;
            o->sub = 0;
            o->timer = 0;
            o->count_a = 0;
        }
        break;
    case 2:
        o->timer++;
        switch (o->sub) {
        case 0:
            o->count_a++;
            o->pos.x += 20.0f;
            o->pos.z += 20.0f;
            if (o->pos.x >= 200.0f) {
                o->sub++;
                o->count_a = 0;
                o->pos.x = 200.0f;
                o->pos.z = 200.0f;
            }
            break;
        case 1:
            o->pos.y -= 20.0f;
            if (o->pos.y < 150.0f) {
                o->pos.y = 150.0f;
                o->sub++;
                o->count_a = 0;
            }
            break;
        case 2:
            thunk_math_mat_get_translate(&(pl = PLAYER(id))->body[pl->power_form][1], &v);
            v.y += 30.0f;
            o->pos.x += (v.x - o->pos.x) / 40.0f;
            o->pos.y += (v.y - o->pos.y) / 40.0f;
            o->pos.z += (v.z - o->pos.z) / 40.0f;
            if ((((a = v.x) - (b = o->pos.x)) < 0.0f ? -(a - b) : (a - b)) < 40.0f &&
                ABS(v.z - o->pos.z) < 40.0f)
                o->state++;
            if (0U) {
                v.y = a + a;
            }
            o->scale.x -= 0.049999997f;
            o->scale.y -= 0.049999997f;
            o->scale.z -= 0.049999997f;
            if (o->scale.x < 0.199999988f) {
                o->scale.x = 0.199999988f;
                o->scale.y = 0.199999988f;
                o->scale.z = 0.199999988f;
            }
            break;
        default:
            o->state++;
            o->sub = 0;
            break;
        }
        if (o->timer % 2 == 0)
            stage_gimmick_36_spawn_b(o);
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void stage_gimmick_36_update_b(GameObject *o)
{
    Vec3 v;

    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 20;
    case 1:
        if (--o->timer == 0)
            o->state++;
        o->rot.y += 0x100;
        o->rot.y &= 0xFFFF;
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void stage_gimmick_36_spawn_b(GameObject *src)
{
    GameObject *o;
    ObjPart *part;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = 2;
        o->flags = 31;
        o->prio = 25;
        o->state = 0;
        o->timer = 0;
        o->update = stage_gimmick_36_update_b;
        o->pos = src->pos;
        o->rot = src->rot;
        o->scale = src->scale;
        o->owner = src;
        part = o->part[0];
        obj_part_set_model(part, &g_res_stage_b, o->owner->count_c);
        part->active = 1;
        part->flags = 0x21F;
        part->color.r = 1.0f;
        part->color.g = 1.0f;
        part->color.b = 0.5f;
    }
}
