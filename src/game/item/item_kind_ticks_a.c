/* @unit 0c05d8c4-0c05dc20 -extra=a=400 -macsave=1 */
/* Items: kind 11, which blocks hits while it is held (hit_apply_to_player). */

#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    char pad0[0x840];
    char f840;
    char pad841[3520 - 0x841];
} PlSub;

typedef struct Player {
    char pad0[3];
    char slot;
    char pad4[0x300 - 4];
    PlSub sub[2];
    char pad[0x71cc - 0x300 - 2 * 3520];
    GameObject *held_obj;
    char pad71d0[0x71f1 - 0x71d0];
    char power_form;
    char pad71f2[0x7236 - 0x71f2];
    char held_kind;
} Player;


/* Tick of item kind 11 */
void item_kind11_tick(GameObject *obj)
{
    if (game_should_end_effects()) {
        obj_destroy(obj);
        return;
    }
    if (obj->mode == ITEM_MODE_HELD) {
        item_draw_marker(obj);
        if (--obj->count_c < 0) {
            obj->count_c = 0;
        }
    }
    if (obj->mode == ITEM_MODE_FALLING || obj->mode == ITEM_MODE_FREE) {
        g_item_player_flags[obj->work_b] = 1;
    }
    switch (obj->mode) {
    case ITEM_MODE_FALLING:
        item_tick_falling(obj);
        break;
    case ITEM_MODE_FREE:
        item_kind11_tick_free(obj);
        break;
    case ITEM_MODE_THROWN:
        item_tick_thrown(obj);
        break;
    case ITEM_MODE_HELD:
        item_kind11_tick_held(obj);
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

/* Item kind 11: free mode dispatcher. */
void item_kind11_tick_free(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        item_kind11_free_init(obj);
        break;
    case 1:
        item_kind11_free_idle(obj);
        break;
    }
}

/* Item kind 11: starts lying on the ground */
void item_kind11_free_init(GameObject *obj)
{
    obj->state++;
    obj->count_a = 0;
    obj->rot.x = 0;
    obj->rot.z = 0;
    obj->vel = k_item_kind11_free_vel;
    obj->acc = k_item_kind11_free_acc;
    obj->hit_on[0] = 1;
    obj->hit_on[2] = 0;
}

/* Item kind 11: lying on the ground */
void item_kind11_free_idle(GameObject *obj)
{
    obj->timer++;
    obj->part[0]->pos.y =
        math_sin_angle16((int)((float)(obj->timer * 6) * ANGLE_TURN / DEGREES_TURN + 0.5f) &
                         ANGLE_MASK) *
            10.0f +
        50.0f;
    obj->part[0]->rot.y += ANGLE_1;
    if (obj->timer % 30 == math_rand_next() % 30) {
        fx_spawn_item_sparkle(&obj->pos);
    }
    if (obj->ground_contact > 0.0f) {
        obj->vel.y = 0.0f;
    }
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

/* Item kind 11: held mode dispatcher */
void item_kind11_tick_held(GameObject *obj)
{
    Player *owner = (Player *)obj->owner;

    if (!owner->held_kind) {
        obj_set_mode_owner(obj, ITEM_MODE_THROWN, obj->slot);
        return;
    }
    switch (obj->state) {
    case 0:
        item_kind11_held_init(obj);
        break;
    case 1:
        item_kind11_held_noop(obj);
        break;
    }
    owner->held_obj = obj;
}

/* Item kind 11: starts the held mode */
void item_kind11_held_init(GameObject *obj)
{
    Player *owner = (Player *)obj->owner;

    obj->state++;
    obj->slot = ((Player *)obj->owner)->slot;
    obj->visible = 1;
    obj->part[0]->flags = DRAW_POS_ROT;
    obj->hit_on[0] = 1;
    obj->hit_on[2] = 1;
    item_init_hold_pose(obj);
    obj_reset_part_transforms(obj);
    obj->attach_mtx = (void *)(&owner->sub[owner->power_form].f840);
    if (!obj->step2) {
        g_item_state.last_spot = obj->work_b;
        g_item_state.spot_used = 1;
        obj->step2 = 1;
    }
}

/* Item kind 11: empty held step */
void item_kind11_held_noop(GameObject *obj)
{
}
