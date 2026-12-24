/* @unit 0c05b6dc-0c05ba04 -extra=a=400 -macsave=1 */
/* Bombs: update by mode, lying on the stage, held. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"


#define ANG(deg) ((int)((deg)*ANGLE_TURN / DEGREES_TURN + 0.5f) & 0xffff)

typedef struct {
    char pad0[0x580];
    char f580[0xdc0 - 0x580];
} Form;

typedef struct {
    char pad0[3];
    char slot;
    char pad4[0x300 - 4];
    Form forms[2];
    char pad1e80[0x71cc - 0x1e80];
    void *held_obj;
    char pad71d0[0x71f1 - 0x71d0];
    char power_form;
    char pad71f2[0x7236 - 0x71f2];
    char held_kind;
} Player;


/* Update of an item with a fuse: count_c is the time left, shown above it and counted down while it is held. */
void item_tick(GameObject *obj)
{
    if (game_should_end_effects()) {
        obj_destroy(obj);
        return;
    }
    if (obj->mode == ITEM_MODE_HELD || obj->mode == ITEM_MODE_USE) {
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
        item_free_drop_dispatch(obj);
        break;
    case ITEM_MODE_THROWN:
        item_tick_thrown(obj);
        break;
    case ITEM_MODE_HELD:
        item_tick_held(obj);
        break;
    case ITEM_MODE_USE:
        item_held_dispatch(obj);
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

/* Mode FREE. */
void item_free_drop_dispatch(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        item_free_drop_init(obj);
        break;
    case 1:
        item_free_drop_idle(obj);
        break;
    }
}

/* Makes it touchable again and resets the time it has left. */
void item_free_drop_init(GameObject *obj)
{
    obj->state++;
    obj->count_a = 0;
    obj->rot.x = 0;
    obj->rot.z = 0;
    obj->vel = k_item_free_drop_vel;
    obj->acc = k_item_free_drop_acc;
    obj->hit_on[0] = 1;
    obj->hit_on[2] = 0;
}

/* Floats, turns and sparkles. If no fighter is near for 300 frames it blinks, after 360 it disappears and gives
   its spawn spot back. */
void item_free_drop_idle(GameObject *obj)
{
    obj->timer++;
    obj->part[0]->pos.y = 50.0f + 10.0f * math_sin_angle16(ANG(obj->timer * 6));
    obj->part[0]->rot.y += 0xb6;
    if (obj->timer % 30 == math_rand_next() % 30) {
        fx_spawn_item_sparkle(&obj->pos);
    }
    if (obj->ground_contact > 0.0f) {
        obj->vel.y = 0.0f;
    }
    if (!obj->touched[0] && !obj->touched[1]) {
        if (++obj->count_a >= 300) {
            if (obj->count_a > 360) {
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

/* Mode HELD: follows the hand. When the owner lets go it is thrown away. */
void item_held_dispatch(GameObject *obj)
{
    Player *owner = (Player *)obj->owner;

    if (owner->held_kind == 0) {
        obj_set_mode_owner(obj, ITEM_MODE_THROWN, obj->slot);
        return;
    }
    switch (obj->state) {
    case 0:
        item_bomb_held_init(obj);
        break;
    case 1:
        item_bomb_held_noop(obj);
        break;
    }
    owner->held_obj = obj;
}

/* Bomb: starts the held mode */
void item_bomb_held_init(GameObject *obj)
{
    Player *owner = (Player *)obj->owner;

    obj->state++;
    obj->slot = owner->slot;
    item_init_hold_pose(obj);
    obj->attach_mtx = owner->forms[owner->power_form].f580;
}

/* Bomb: empty held step */
void item_bomb_held_noop(GameObject *obj)
{
}
