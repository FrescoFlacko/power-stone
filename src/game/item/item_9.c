/* @unit 0c05cd68-0c05d254 -extra=a=400 */

#include "game/globals.h"

extern float math_sin_angle16(int);
extern void math_vec3_accumulate(Vec3 *, Vec3 *);
extern int game_should_end_effects(GameObject *);
extern void obj_destroy(GameObject *);
extern void item_director_queue_kind(int);
extern void fx_spawn_item_grow_shrink(Vec3 *, signed char);
extern void obj_set_mode_owner(GameObject *, int, int);
extern float math_vec3_distance(Vec3 *, Vec3 *);

void obj_power_stone_tick_free(GameObject *o);
void obj_power_stone_fly(GameObject *o);
void obj_power_stone_idle(GameObject *o);
void obj_power_stone_vanish(GameObject *o);
void obj_power_stone_noop(GameObject *o);
signed char obj_power_stone_is_near_fighter(GameObject *o);

void obj_tick_power_stone_burst(GameObject *o)
{
    if (game_should_end_effects(o)) {
        obj_destroy(o);
        return;
    }
    switch (o->mode) {
    case 0:
        obj_power_stone_tick_free(o);
        break;
    case 3:
        obj_power_stone_noop(o);
        break;
    }
    if (o->f0d != -1) {
        g_item_player_flags[o->f0d] = 1;
    }
}

static void case0(GameObject *o);
static void case1(GameObject *o);

void obj_power_stone_tick_free(GameObject *o)
{
    switch (o->state) {
    case 0:
        case0(o);
        break;
    case 1:
        case1(o);
        break;
    case 2:
        obj_power_stone_vanish(o);
        break;
    }
}

static void case0(GameObject *o)
{
    if (o->f0d == -1 || ++o->timer > 120) {
        o->state++;
        o->timer = 0;
        o->count_a = 0;
        o->visible = 1;
    }
}

static void case1(GameObject *o)
{
    o->timer++;
    if (o->f0d == -1) {
        if (o->timer >= 40) {
            o->f0c = 1;
        }
    } else {
        if (o->timer >= 10) {
            o->f0c = 1;
        }
    }
    if (obj_power_stone_is_near_fighter(o)) {
        o->part[0]->active = 1;
        o->count_a = 0;
    } else {
        if (++o->count_a >= 900) {
            if (++o->count_a >= 1080) {
                o->f0d = -1;
                item_director_queue_kind(o->f0e);
                o->hit_on[2] = 1;
                o->visible = 0;
                obj_set_mode_owner(o, 3, 2);
                return;
            }
            o->part[0]->active = o->timer % 2;
        }
    }
    switch (o->sub) {
    case 0:
        obj_power_stone_fly(o);
        break;
    case 1:
        obj_power_stone_idle(o);
        break;
    }
    math_vec3_accumulate(&o->pos, &o->vel);
    math_vec3_accumulate(&o->vel, &o->acc);
}

void obj_power_stone_fly(GameObject *o)
{
    if (o->timer >= 40) {
        o->part[0]->scale = k_obj_power_stone_fly_scale;
    } else {
        o->part[0]->scale.x += 0.0249999985f;
        if (o->part[0]->scale.x > 1.0f) {
            o->part[0]->scale.x = 1.0f;
        }
        o->part[0]->scale.y = o->part[0]->scale.x;
        o->part[0]->scale.z = o->part[0]->scale.x;
    }
    if (o->ground_contact > 0.0f) {
        o->sub++;
        o->step = 1;
        o->part[1]->active = 1;
        o->part[2]->active = 1;
        o->part[3]->active = 1;
        o->part[0]->scale = k_obj_power_stone_fly_scale;
    }
    if (o->nwalls) {
        if (o->f270 != 0.0f) {
            o->vel.x *= -0.5f;
        }
        if (o->f278 != 0.0f) {
            o->vel.z *= -0.5f;
        }
    }
}

void obj_power_stone_idle(GameObject *o)
{
    float s;

    o->part[0]->pos.y =
        math_sin_angle16((int)(o->timer * 6 * 65536.0f / 360.0f + 0.5f) & 0xFFFF) * 10.0f;
    o->part[1]->pos = o->part[0]->pos;
    o->part[2]->pos = o->part[0]->pos;
    o->part[1]->rot.x += 182;
    o->part[1]->rot.y += 364;
    o->part[2]->active = g_game_work.frame % 2;
    s = (g_game_work.frame % 7 + 1) * 0.099999994f;
    o->part[3]->scale.x = s;
    o->part[3]->scale.y = s;
    o->part[3]->scale.z = s;
    if (o->ground_contact > 0.0f) {
        o->vel = k_obj_power_stone_idle_vel;
    }
}

void obj_power_stone_vanish(GameObject *o)
{
    float s;

    switch (o->sub) {
    case 0:
        o->sub++;
        o->timer = 0;
        o->hit_on[2] = 1;
        o->part[0]->active = 1;
        o->part[1]->active = 0;
        o->part[2]->active = 0;
        o->part[3]->active = 0;
        o->step = 1;
        fx_spawn_item_grow_shrink(&o->pos, o->f0e);
        break;
    case 1:
        o->part[0]->pos.y += 2.0f;
        o->part[0]->rot.y += 0xEAAC;
        s = o->part[0]->scale.x * 1.03999996f;
        o->part[0]->scale.x = s;
        o->part[0]->scale.y = s;
        o->part[0]->scale.z = s;
        if (++o->timer == 20) {
            o->visible = 0;
            o->f0d = -1;
            obj_set_mode_owner(o, 3, 2);
        }
        break;
    }
}

void obj_power_stone_noop(GameObject *o)
{
}

int obj_power_stone_is_available(GameObject *o)
{
    if (!o->mode && o->state < 2) {
        return 1;
    }
    return 0;
}

signed char obj_power_stone_is_near_fighter(GameObject *o)
{
    float d0, d1;

    d0 = math_vec3_distance(&o->pos, &g_players[0].pos);
    d1 = math_vec3_distance(&o->pos, &g_players[1].pos);
    if (d0 < 300.0f || d1 < 300.0f) {
        return 1;
    }
    return 0;
}
