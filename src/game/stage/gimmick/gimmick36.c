/* @unit 0c0b4dc4-0c0b5298 -macsave=1 -extra=a=400 */
/* Gimmick 36: a part of the stage that flies to the last boss during the boss event. */
#include "game/game.h"
#include "../include/ps1_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *part, void *res, int id);
typedef struct {
    char m[4];
} ModelBank;
extern char g_res_stage_b[];
#define RND(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))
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

/* Gimmick 36: creates it at its place on the stage. */
void stage_gimmick_36_spawn(StageRec *rec)
{
    GameObject *obj;
    ObjPart *part;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = SLOT_NONE;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->timer = 0;
        obj->update = stage_gimmick_36_update;
        obj->pos = g_stage_obj_pos_tbl[g_game_state.stage].pos[rec->model];
        obj->rot = g_stage_obj_pos_tbl[g_game_state.stage].rot[rec->model];
        obj->scale = k_gimmick_36_scale;
        obj->count_c = rec->model;
        part = obj->part[0];
        obj_part_set_model(part, &g_res_stage_b, obj->count_c);
        part->active = 1;
        part->flags = DRAW_POS_ROT_SCALE;
    }
}

/* Gimmick 36: turns until the boss event starts. After 410 frames the camera goes there. It then moves
   aside, sinks to 150 and glides to the chest of the boss while it shrinks, and is gone when it is within 40
   units. It leaves an afterimage every other frame. */
void stage_gimmick_36_update(GameObject *obj)
{
    char id;
    Fighter *fighter;
    float obj_x, target_x;
    Vec3 target;

    id = -g_cam_focus_player;
    id += 2;
    obj->rot.y += 0x100;
    obj->rot.y &= ANGLE_MASK;
    switch (obj->state) {
    case 0:
        if (game_is_boss_event_active()) {
            obj->state++;
            obj->sub = 0;
            obj->timer = 0;
            obj->count_a = 0;
        }
        break;
    case 1:
        obj->timer++;
        if (obj->timer >= 410) {
            cam_set_priority(0, 64);
            cam_request_mode_with_args(4, 64, &obj->pos, &g_players[id].pos);
            g_cam_records->step = 4;
        }
        if (obj->timer >= 420) {
            obj->state++;
            obj->sub = 0;
            obj->timer = 0;
            obj->count_a = 0;
        }
        break;
    case 2:
        obj->timer++;
        switch (obj->sub) {
        case 0:
            obj->count_a++;
            obj->pos.x += 20.0f;
            obj->pos.z += 20.0f;
            if (obj->pos.x >= 200.0f) {
                obj->sub++;
                obj->count_a = 0;
                obj->pos.x = 200.0f;
                obj->pos.z = 200.0f;
            }
            break;
        case 1:
            obj->pos.y -= 20.0f;
            if (obj->pos.y < 150.0f) {
                obj->pos.y = 150.0f;
                obj->sub++;
                obj->count_a = 0;
            }
            break;
        case 2:
            thunk_math_mat_get_translate(&(fighter = PLAYER(id))->body[fighter->power_form][1],
                                         &target);
            target.y += 30.0f;
            obj->pos.x += (target.x - obj->pos.x) / 40.0f;
            obj->pos.y += (target.y - obj->pos.y) / 40.0f;
            obj->pos.z += (target.z - obj->pos.z) / 40.0f;
            if ((((target_x = target.x) - (obj_x = obj->pos.x)) < 0.0f
                     ? -(target_x - obj_x)
                     : (target_x - obj_x)) < 40.0f &&
                ABS(target.z - obj->pos.z) < 40.0f)
                obj->state++;
            if (0U) { /* no effect: steers SHC's registers */
                target.y = target_x + target_x;
            }
            obj->scale.x -= 0.049999997f;
            obj->scale.y -= 0.049999997f;
            obj->scale.z -= 0.049999997f;
            if (obj->scale.x < 0.199999988f) {
                obj->scale.x = 0.199999988f;
                obj->scale.y = 0.199999988f;
                obj->scale.z = 0.199999988f;
            }
            break;
        default:
            obj->state++;
            obj->sub = 0;
            break;
        }
        if (obj->timer % 2 == 0)
            stage_gimmick_36_spawn_b(obj);
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

/* Gimmick 36: an afterimage, for 20 frames. */
void stage_gimmick_36_update_b(GameObject *obj)
{
    Vec3 target;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 20;
    case 1:
        if (--obj->timer == 0)
            obj->state++;
        obj->rot.y += 0x100;
        obj->rot.y &= ANGLE_MASK;
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

/* Gimmick 36: creates an afterimage. */
void stage_gimmick_36_spawn_b(GameObject *parent)
{
    GameObject *obj;
    ObjPart *part;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = SLOT_NONE;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->timer = 0;
        obj->update = stage_gimmick_36_update_b;
        obj->pos = parent->pos;
        obj->rot = parent->rot;
        obj->scale = parent->scale;
        obj->owner = parent;
        part = obj->part[0];
        obj_part_set_model(part, &g_res_stage_b, obj->owner->count_c);
        part->active = 1;
        part->flags = DRAW_POS_ROT_SCALE | DRAW_TINT;
        part->color.r = 1.0f;
        part->color.g = 1.0f;
        part->color.b = 0.5f;
    }
}
