/* @unit 0c05eb84-0c05eea0 -extra=a=400 */
/* Items: the pickups (kinds 15 to 17), which act at once and are not held. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"


/* Tick of the pickup items (kinds 15-17) */
void item_pickup_tick(GameObject *obj)
{
    if (game_should_end_effects()) {
        obj_destroy(obj);
        return;
    }
    if (obj->mode == ITEM_MODE_HELD) {
        item_draw_marker(obj);
        if (--obj->count_c < 0)
            obj->count_c = 0;
    }
    if (obj->mode == ITEM_MODE_FALLING || obj->mode == ITEM_MODE_FREE)
        g_item_player_flags[obj->work_b] = 1;
    switch (obj->mode) {
    case ITEM_MODE_FALLING:
        item_tick_falling(obj);
        break;
    case ITEM_MODE_FREE:
        item_pickup_tick_free(obj);
        break;
    case ITEM_MODE_CONSUMED:
        item_pickup_tick_consumed(obj);
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

/* Pickup: free mode dispatcher. */
void item_pickup_tick_free(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        item_pickup_free_init(obj);
        break;
    case 1:
        item_pickup_free_idle(obj);
        break;
    }
}

/* Pickup: starts lying on the ground */
void item_pickup_free_init(GameObject *obj)
{
    obj->state++;
    obj->count_a = 0;
    obj->rot.x = 0;
    obj->rot.z = 0;
    obj->vel = k_item_pickup_free_vel;
    obj->acc = k_item_pickup_free_acc;
    obj->hit_on[0] = 1;
    obj->hit_on[2] = 0;
}

/* Pickup: lying on the ground */
void item_pickup_free_idle(GameObject *obj)
{
    obj->timer++;
    obj->part[0]->pos.y =
        math_sin_angle16((int)(obj->timer * 6 * ANGLE_TURN / DEGREES_TURN + 0.5f) & ANGLE_MASK) *
        10.0f;
    obj->part[0]->rot.y += 0xB6;
    if (obj->timer % 30 == math_rand_next() % 30)
        fx_spawn_item_sparkle(&obj->pos);
    if (obj->ground_contact > 0.0f)
        obj->vel.y = 0.0f;
    if (!obj->touched[0] && !obj->touched[1]) {
        if (++obj->count_a >= 300) {
            if (obj->count_a >= 360) {
                g_item_state.last_spot = obj->work_b;
                g_item_state.spot_used = 1;
                obj_set_mode_owner(obj, ITEM_MODE_GONE, SLOT_NONE);
                return;
            }
            obj->visible = obj->timer % 2;
        }
    } else {
        obj->visible = 1;
        obj->count_a = 0;
    }
    math_vec3_accumulate(&obj->pos, &obj->vel);
    math_vec3_accumulate(&obj->vel, &obj->acc);
}

/* Pickup: applies its effect and disappears */
void item_pickup_tick_consumed(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        item_pickup_consumed_init(obj);
        break;
    case 1:
        item_pickup_consumed_grow(obj);
        break;
    }
}

/* Pickup: gives its spawn spot back when it is taken. */
void item_pickup_consumed_init(GameObject *obj)
{
    obj->state++;
    obj->timer = 0;
    obj->part[0]->flags |= DRAW_SCALE;
    obj->hit_on[2] = 1;
    if (obj->step2 == 0) {
        g_item_state.last_spot = obj->work_b;
        g_item_state.spot_used = 1;
        obj->step2 = 1;
    }
}

/* Pickup: rises, spins and grows for 20 frames, then disappears. */
void item_pickup_consumed_grow(GameObject *obj)
{
    float scale;

    obj->part[0]->pos.y += 2.0f;
    obj->part[0]->rot.y += 0xEAAC;
    scale = obj->part[0]->scale.x * 1.04f;
    obj->part[0]->scale.x = scale;
    obj->part[0]->scale.y = scale;
    obj->part[0]->scale.z = scale;
    if (++obj->timer == 20)
        obj_set_mode_owner(obj, ITEM_MODE_GONE, SLOT_NONE);
}
