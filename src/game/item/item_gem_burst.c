/* @unit 0c05ca54-0c05cd68 -extra=a=400 */
/* Creation of the power stones: from the item director, or knocked out of a fighter. */
#include "game/globals.h"
#include "../include/ps1_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_tick_power_stone_burst(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern void mdl_slot_set_model(void *slot, void *res, char id);
extern float math_cos_angle16(int angle);
extern float math_sin_angle16(int angle);
extern void fx_spawn_projectile_glitter_row(GameObject *o);
extern void snd_play_side_se(int side, int id);
void obj_launch_power_stone(Vec3 *pos, int angle, float power, char kind, char owner);

/* Creates a stone of colour `kind`, still hidden, with its glow parts. */
GameObject *obj_spawn_power_stone_burst(char kind)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_SHOT, 1, 4, 0)) != 0) {
        obj->active = 1;
        obj->visible = 0;
        obj->slot = SLOT_NONE;
        obj->kind = 5;
        obj->flags = DRAW_POS;
        obj->prio = 32;
        obj->mode = ITEM_MODE_GONE;
        obj->state = 0;
        obj->sub = 0;
        obj->step = 0;
        obj->step2 = 0;
        obj->work_a = 0;
        obj->work_b = -1;
        obj->work_c = kind;
        obj->shadow_size = 1;
        obj->scale = k_obj_power_stone_fly_scale;
        obj->update = obj_tick_power_stone_burst;
        obj->special_flag = PUSH_NORMAL;
        obj->hit_a = 0;
        obj->hit_b = 5;
        obj->hit_on[0] = 1;
        obj->hit_on[1] = 1;
        obj->hit_on[2] = 1;
        obj_part_set_model(obj->part[0], &g_res_kyoutsuu, kind + 89);
        obj_part_set_model(obj->part[1], &g_res_kyoutsuu, 53);
        obj_part_set_model(obj->part[2], &g_res_kyoutsuu, 54);
        obj_part_set_model(obj->part[3], &g_res_kyoutsuu, 55);
        obj->part[0]->flags = DRAW_POS | DRAW_ROT_Y | DRAW_SCALE;
        obj->part[1]->flags = DRAW_POS | DRAW_ROT_X | DRAW_ROT_Y;
        obj->part[2]->flags = DRAW_BILLBOARD;
        obj->part[3]->flags = DRAW_POS | DRAW_SCALE;
        obj->part[3]->pos.y = -50.0f;
        return obj;
    }
    return 0;
}

/* Spawns a power stone knocked out of a fighter */
void obj_spawn_power_stone_knocked_out(Vec3 *pos, int angle, char kind, float power)
{
    obj_launch_power_stone(pos, angle, power, kind, -1);
}

/* Spawns a power stone at a position */
void obj_spawn_power_stone_at(Vec3 *pos, char kind, char owner)
{
    obj_launch_power_stone(pos, 0, 0.0f, kind, owner);
}

/* Launches a power stone with a velocity */
void obj_launch_power_stone(Vec3 *pos, int angle, float power, char kind, char owner)
{
    GameObject *obj;
    int i;
    float launch_speed;

    if (g_item_state.count > 3) {
        for (i = 0; i < g_item_state.count; i++) {
            if (g_item_state.items[i]->mode != ITEM_MODE_FREE) {
                obj = g_item_state.items[i];
                break;
            }
        }
    } else {
        obj = g_item_state.items[kind];
    }
    obj->visible = 0;
    obj->mode = ITEM_MODE_FREE;
    obj->state = 0;
    obj->sub = 0;
    obj->step = 0;
    obj->step2 = 0;
    obj->work_a = 0;
    obj->work_b = owner;
    obj->work_c = kind;
    obj->timer = 0;
    obj->count_a = 0;
    obj->pos = *pos;
    mdl_slot_set_model(&obj->part[0]->model, &g_res_kyoutsuu, kind + 89);
    if (owner == -1) {
        obj->pos.x += math_cos_angle16(HEADING_BASE - angle) * 100.0f;
        obj->pos.z += math_sin_angle16(HEADING_BASE - angle) * 100.0f;
        launch_speed = power / 20.0f;
        obj->vel.x = math_cos_angle16(HEADING_BASE - angle) * 20.0f;
        obj->vel.y = launch_speed * 0.599999964f;
        obj->vel.z = math_sin_angle16(HEADING_BASE - angle) * 20.0f;
        obj->part[0]->scale = k_obj_power_stone_idle_vel;
    } else {
        obj->vel = k_obj_power_stone_idle_vel;
        obj->vel.y = 20.0f;
        obj->part[0]->scale = k_obj_power_stone_fly_scale;
    }
    obj->acc = k_obj_launch_power_stone_acc;
    obj->hit_on[2] = 0;
    obj->part[0]->active = 1;
    obj->part[1]->active = 0;
    obj->part[2]->active = 0;
    obj->part[3]->active = 0;
    fx_spawn_projectile_glitter_row(obj);
    snd_play_side_se(obj->slot, SE_STONES_OUT);
}
