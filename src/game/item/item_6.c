/* @unit 0c05c118-0c05c6e0 -macsave=1 -extra=a=400 */
/* Items: kind 1, a weapon that fires a stream of shots. */

#define OWN_game_should_end_effects
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    char pad0[3];
    signed char slot;
    char pad4[0x2c - 4];
    Rot3 rot;
    char pad38[0x300 - 0x38];
    struct {
        Joint a[8];
        Joint b;
        Joint c[11];
    } mats[8];
    char pad7100[0x71cc - 0x7100];
    GameObject *held_obj;
    char pad71d0[0x71f1 - 0x71d0];
    signed char power_form;
    char pad71f2[0x7236 - 0x71f2];
    signed char held_kind;
} Player;

extern int game_should_end_effects(GameObject *);


/* Tick of item kind 1 */
void item_kind1_tick(GameObject *obj)
{
    if (game_should_end_effects(obj)) {
        obj_destroy(obj);
        return;
    }
    if (obj->mode != ITEM_MODE_FIRE) {
        obj->part[1]->active = 0;
    }
    if (obj->mode == ITEM_MODE_FALLING || obj->mode == ITEM_MODE_FREE) {
        g_item_player_flags[obj->work_b] = 1;
    }
    switch (obj->mode) {
    case ITEM_MODE_FALLING:
        item_tick_falling(obj);
        break;
    case ITEM_MODE_FREE:
        item_kind1_tick_free(obj);
        break;
    case ITEM_MODE_THROWN:
        item_tick_thrown(obj);
        break;
    case ITEM_MODE_HELD:
        item_kind1_tick_held(obj);
        break;
    case ITEM_MODE_FIRE:
        item_kind1_tick_use(obj);
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

/* Item kind 1: free mode dispatcher. */
void item_kind1_tick_free(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        item_kind1_free_init(obj);
        break;
    case 1:
        item_kind1_free_idle(obj);
        break;
    }
}

/* Item kind 1: starts lying on the ground */
void item_kind1_free_init(GameObject *obj)
{
    obj->state++;
    obj->count_a = 0;
    obj->rot.x = 0;
    obj->rot.z = 0;
    obj->vel = k_item_kind1_free_vel;
    obj->acc = k_item_kind1_free_acc;
    obj->hit_on[0] = 1;
    obj->hit_on[2] = 0;
}

/* Item kind 1: lying on the ground */
void item_kind1_free_idle(GameObject *obj)
{
    obj->timer++;
    obj->part[0]->pos.y =
        math_sin_angle16((int)((float)(obj->timer * 6) * ANGLE_TURN / DEGREES_TURN + 0.5f) &
                         ANGLE_MASK) *
        10.0f;
    obj->part[0]->rot.y += ANGLE_1;
    if (obj->timer % 30 == math_rand_next() % 30) {
        fx_spawn_item_sparkle(&obj->pos);
    }
    if (obj->ground_contact > 0.0f) {
        obj->vel.y = 0.0f;
    }
    if (obj->touched[0] == 0 && obj->touched[1] == 0) {
        if (0U) { /* no effect: steers SHC's registers */
        }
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

/* Item kind 1: held mode dispatcher */
void item_kind1_tick_held(GameObject *obj)
{
    Player *fighter = (Player *)obj->owner;

    item_draw_marker(obj);
    if (!fighter->held_kind) {
        obj_set_mode_owner(obj, ITEM_MODE_THROWN, obj->slot);
        return;
    }
    switch (obj->state) {
    case 0:
        item_kind1_held_init(obj);
        break;
    case 1:
        item_kind1_held_noop(obj);
        break;
    }
    fighter->held_obj = obj;
}

/* Item kind 1: starts the held mode */
void item_kind1_held_init(GameObject *obj)
{
    Player *fighter = (Player *)obj->owner;

    obj->state++;
    obj->slot = ((Player *)obj->owner)->slot;
    obj->flags = DRAW_POS_ROT;
    obj->visible = 1;
    obj->hit_on[0] = 1;
    obj->hit_on[2] = 1;
    item_init_hold_pose(obj);
    obj->part[0]->pos = k_item_kind1_free_vel;
    obj->part[0]->rot = k_item_kind1_held_rot;
    obj->attach_mtx = (void *)(&fighter->mats[fighter->power_form].b);
    if (!obj->step2) {
        g_item_state.last_spot = obj->work_b;
        g_item_state.spot_used = 1;
        obj->step2 = 1;
    }
}

/* Item kind 1: empty held step */
void item_kind1_held_noop(GameObject *obj)
{
}

/* Item kind 1: use mode dispatcher */
void item_kind1_tick_use(GameObject *obj)
{
    Player *fighter = (Player *)obj->owner;

    item_draw_marker(obj);
    obj->count_c -= 3;
    if (obj->count_c < 0) {
        obj->count_c = 0;
        obj_set_mode_owner(obj, ITEM_MODE_THROWN, obj->slot);
        return;
    }
    if (!fighter->held_kind) {
        obj_set_mode_owner(obj, ITEM_MODE_THROWN, obj->slot);
        return;
    }
    switch (obj->state) {
    case 0:
        item_kind1_use_init(obj);
        break;
    case 1:
        fx_tick_pulsing_emitter(obj);
        break;
    }
    fighter->held_obj = obj;
}

/* Item kind 1: starts the use mode */
void item_kind1_use_init(GameObject *obj)
{
    obj->state++;
    obj->part[1]->active = 1;
    obj->part[1]->scale.x = 0.199999988f;
    obj->part[1]->scale.y = 0.199999988f;
    obj->part[1]->scale.z = 0.199999988f;
    obj->timer = 0;
    obj->count_a = 0;
    obj->count_b = 0;
    snd_play_side_se(obj->slot, SE_STREAM_GUN);
}

/* Item kind 1 in use: the glow at the muzzle grows and then pulses; every fourth step fires a shot along the
   owner's heading. */
void fx_tick_pulsing_emitter(GameObject *obj)
{
    Vec3 local_pos;
    Vec3 world_pos;
    Player *fighter = (Player *)obj->owner;

    obj->part[1]->rot.z += 0x31C7;
    switch (obj->sub) {
    case 0:
        obj->part[1]->scale.x += 0.199999988f;
        obj->part[1]->scale.y += 0.199999988f;
        obj->part[1]->scale.z += 0.199999988f;
        if (++obj->timer >= 3) {
            obj->sub++;
            obj->timer = 0;
        }
        break;
    case 1:
        obj->part[1]->scale.x = math_sin_angle16(obj->timer * 30) * 0.5f + 1.0f;
        obj->part[1]->scale.y = math_sin_angle16(obj->timer * 30) * 0.5f + 1.0f;
        obj->part[1]->scale.z = math_sin_angle16(obj->timer * 15) * 0.25f + 1.0f;
        if (++obj->timer >= 12) {
            obj->timer = 0;
        }
        break;
    }
    nlSelectMatrixStack(1);
    nlLoadMatrix(obj->mtx);
    local_pos.x = 0.0f;
    local_pos.y = 12.3999996f;
    local_pos.z = 76.0f;
    nlCalcPoint(&local_pos, &world_pos);
    if (obj->count_a == 0) {
        fx_spawn_heading_shot(&world_pos, &fighter->rot, fighter->slot, 1);
    } else if (obj->count_a % 4 == 0) {
        fx_spawn_heading_shot(&world_pos, &fighter->rot, fighter->slot, 0);
    }
    if (++obj->count_a >= 16) {
        obj->count_a = 0;
    }
}
