/* @unit 0c05ca54-0c05cd68 -extra=a=400 */
#include "game/globals.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_tick_power_stone_burst(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern void mdl_slot_set_model(void *slot, void *res, char id);
extern float math_cos_angle16(int angle);
extern float math_sin_angle16(int angle);
extern void fx_spawn_projectile_glitter_row(GameObject *o);
extern void snd_play_side_se(int side, int id);
void obj_launch_power_stone(Vec3 *pos, int angle, float power, char kind, char owner);

GameObject *obj_spawn_power_stone_burst(char kind)
{
    GameObject *o;

    if ((o = obj_create(3, 1, 4, 0)) != 0) {
        o->active = 1;
        o->visible = 0;
        o->slot = 2;
        o->kind = 5;
        o->flags = 1;
        o->prio = 32;
        o->mode = 3;
        o->state = 0;
        o->sub = 0;
        o->step = 0;
        o->step2 = 0;
        o->f0c = 0;
        o->f0d = -1;
        o->f0e = kind;
        o->f30f = 1;
        o->scale = k_obj_power_stone_fly_scale;
        o->update = obj_tick_power_stone_burst;
        o->special_flag = 0;
        o->hit_a = 0;
        o->hit_b = 5;
        o->hit_on[0] = 1;
        o->hit_on[1] = 1;
        o->hit_on[2] = 1;
        obj_part_set_model(o->part[0], &g_res_kyoutsuu, kind + 89);
        obj_part_set_model(o->part[1], &g_res_kyoutsuu, 53);
        obj_part_set_model(o->part[2], &g_res_kyoutsuu, 54);
        obj_part_set_model(o->part[3], &g_res_kyoutsuu, 55);
        o->part[0]->flags = 21;
        o->part[1]->flags = 7;
        o->part[2]->flags = 32;
        o->part[3]->flags = 17;
        o->part[3]->pos.y = -50.0f;
        return o;
    }
    return 0;
}

void obj_spawn_power_stone_knocked_out(Vec3 *pos, int angle, char kind, float power)
{
    obj_launch_power_stone(pos, angle, power, kind, -1);
}

void obj_spawn_power_stone_at(Vec3 *pos, char kind, char owner)
{
    obj_launch_power_stone(pos, 0, 0.0f, kind, owner);
}

void obj_launch_power_stone(Vec3 *pos, int angle, float power, char kind, char owner)
{
    GameObject *o;
    int i;
    float vy;

    if (g_item_state.count > 3) {
        for (i = 0; i < g_item_state.count; i++) {
            if (g_item_state.items[i]->mode != 0) {
                o = g_item_state.items[i];
                break;
            }
        }
    } else {
        o = g_item_state.items[kind];
    }
    o->visible = 0;
    o->mode = 0;
    o->state = 0;
    o->sub = 0;
    o->step = 0;
    o->step2 = 0;
    o->f0c = 0;
    o->f0d = owner;
    o->f0e = kind;
    o->timer = 0;
    o->count_a = 0;
    o->pos = *pos;
    mdl_slot_set_model(&o->part[0]->model, &g_res_kyoutsuu, kind + 89);
    if (owner == -1) {
        o->pos.x += math_cos_angle16(0x14000 - angle) * 100.0f;
        o->pos.z += math_sin_angle16(0x14000 - angle) * 100.0f;
        vy = power / 20.0f;
        o->vel.x = math_cos_angle16(0x14000 - angle) * 20.0f;
        o->vel.y = vy * 0.599999964f;
        o->vel.z = math_sin_angle16(0x14000 - angle) * 20.0f;
        o->part[0]->scale = k_obj_power_stone_idle_vel;
    } else {
        o->vel = k_obj_power_stone_idle_vel;
        o->vel.y = 20.0f;
        o->part[0]->scale = k_obj_power_stone_fly_scale;
    }
    o->acc = k_obj_launch_power_stone_acc;
    o->hit_on[2] = 0;
    o->part[0]->active = 1;
    o->part[1]->active = 0;
    o->part[2]->active = 0;
    o->part[3]->active = 0;
    fx_spawn_projectile_glitter_row(o);
    snd_play_side_se(o->slot, 17);
}
