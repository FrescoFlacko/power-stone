/* @unit 0c05eb84-0c05eea0 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"


void item_pickup_tick(GameObject *o)
{
    if (game_should_end_effects()) {
        obj_destroy(o);
        return;
    }
    if (o->mode == 5) {
        item_draw_marker(o);
        if (--o->count_c < 0)
            o->count_c = 0;
    }
    if (o->mode == 16 || o->mode == 0)
        g_item_player_flags[o->f0d] = 1;
    switch (o->mode) {
    case 16:
        item_tick_falling(o);
        break;
    case 0:
        item_pickup_tick_free(o);
        break;
    case 21:
        item_pickup_tick_consumed(o);
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void item_pickup_tick_free(GameObject *o)
{
    switch (o->state) {
    case 0:
        item_pickup_free_init(o);
        break;
    case 1:
        item_pickup_free_idle(o);
        break;
    }
}

void item_pickup_free_init(GameObject *o)
{
    o->state++;
    o->count_a = 0;
    o->rot.x = 0;
    o->rot.z = 0;
    o->vel = k_item_pickup_free_vel;
    o->acc = k_item_pickup_free_acc;
    o->hit_on[0] = 1;
    o->hit_on[2] = 0;
}

void item_pickup_free_idle(GameObject *o)
{
    o->timer++;
    o->part[0]->pos.y =
        math_sin_angle16((int)(o->timer * 6 * 65536.0f / 360.0f + 0.5f) & 0xFFFF) * 10.0f;
    o->part[0]->rot.y += 0xB6;
    if (o->timer % 30 == math_rand_next() % 30)
        fx_spawn_item_sparkle(&o->pos);
    if (o->ground_contact > 0.0f)
        o->vel.y = 0.0f;
    if (!o->touched[0] && !o->touched[1]) {
        if (++o->count_a >= 300) {
            if (o->count_a >= 360) {
                g_item_state.f315 = o->f0d;
                g_item_state.f316 = 1;
                obj_set_mode_owner(o, 3, 2);
                return;
            }
            o->visible = o->timer % 2;
        }
    } else {
        o->visible = 1;
        o->count_a = 0;
    }
    math_vec3_accumulate(&o->pos, &o->vel);
    math_vec3_accumulate(&o->vel, &o->acc);
}

void item_pickup_tick_consumed(GameObject *o)
{
    switch (o->state) {
    case 0:
        item_pickup_consumed_init(o);
        break;
    case 1:
        item_pickup_consumed_grow(o);
        break;
    }
}

void item_pickup_consumed_init(GameObject *o)
{
    o->state++;
    o->timer = 0;
    o->part[0]->flags |= 0x10;
    o->hit_on[2] = 1;
    if (o->step2 == 0) {
        g_item_state.f315 = o->f0d;
        g_item_state.f316 = 1;
        o->step2 = 1;
    }
}

void item_pickup_consumed_grow(GameObject *o)
{
    float s;

    o->part[0]->pos.y += 2.0f;
    o->part[0]->rot.y += 0xEAAC;
    s = o->part[0]->scale.x * 1.04f;
    o->part[0]->scale.x = s;
    o->part[0]->scale.y = s;
    o->part[0]->scale.z = s;
    if (++o->timer == 20)
        obj_set_mode_owner(o, 3, 2);
}
