/* @unit 0c05dc20-0c05e118 -extra=a=400 -macsave=1 */
/* Items: kind 12, a striking weapon that stretches in use. */
#define OWN_game_should_end_effects
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern int game_should_end_effects(void *);

#define ANG(deg) ((int)((deg)*ANGLE_TURN / DEGREES_TURN + 0.5f) & 0xffff)

typedef struct {
    char pad0[0x580];
    char f580[0xdc0 - 0x580];
} Form;

typedef struct {
    char pad0[3];
    char slot;
    char pad4[0x10b - 4];
    char hitstop;
    char pad10c[0x300 - 0x10c];
    Form forms[2];
    char pad1e80[0x71cc - 0x1e80];
    void *held_obj;
    char pad71d0[0x71f1 - 0x71d0];
    char power_form;
    char pad71f2[0x7236 - 0x71f2];
    char held_kind;
} Player;


/* Tick of item kind 12 */
void item_kind12_tick(GameObject *obj)
{
    if (game_should_end_effects(obj)) {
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
        item_kind12_tick_free(obj);
        break;
    case ITEM_MODE_THROWN:
        item_tick_thrown(obj);
        break;
    case ITEM_MODE_HELD:
        item_kind12_tick_held(obj);
        break;
    case ITEM_MODE_USE:
        item_kind12_tick_use(obj);
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

/* Item kind 12: free mode dispatcher. */
void item_kind12_tick_free(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        item_kind12_free_init(obj);
        break;
    case 1:
        item_kind12_free_idle(obj);
        break;
    }
}

/* Item kind 12: starts lying on the ground */
void item_kind12_free_init(GameObject *obj)
{
    obj->state++;
    obj->count_a = 0;
    obj->rot.x = 0;
    obj->rot.z = 0;
    obj->vel = k_item_kind12_free_vel;
    obj->acc = k_item_kind12_free_acc;
    obj->hit_on[0] = 1;
    obj->hit_on[2] = 0;
}

/* Item kind 12: lying on the ground */
void item_kind12_free_idle(GameObject *obj)
{
    obj->timer++;
    obj->part[0]->pos.y = -30.0f + 10.0f * math_sin_angle16(ANG(obj->timer * 6));
    obj->part[0]->rot.y += 0xb6;
    if (obj->timer % 30 == math_rand_next() % 30) {
        fx_spawn_item_sparkle(&obj->pos);
    }
    if (obj->ground_contact > 0.0f) {
        obj->vel.y = 0.0f;
    }
    if (!obj->touched[0] && !obj->touched[1]) {
        if (++obj->count_a >= 300) {
            if (++obj->count_a >= 360) {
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

/* Item kind 12: held mode dispatcher */
void item_kind12_tick_held(GameObject *obj)
{
    Player *owner = (Player *)obj->owner;

    if (owner->held_kind == 0) {
        obj_set_mode_owner(obj, ITEM_MODE_THROWN, obj->slot);
        return;
    }
    switch (obj->state) {
    case 0:
        item_kind12_held_init(obj);
        break;
    case 1:
        item_kind12_held_noop(obj);
        break;
    }
    owner->held_obj = obj;
}

/* Item kind 12: starts the held mode */
void item_kind12_held_init(GameObject *obj)
{
    Player *owner = (Player *)obj->owner;

    obj->state++;
    obj->slot = ((Player *)obj->owner)->slot;
    obj->visible = 1;
    obj->hit_on[0] = 1;
    obj->hit_on[2] = 1;
    item_init_hold_pose(obj);
    obj->part[0]->pos = k_item_kind12_free_vel;
    obj->part[0]->rot = k_item_kind12_held_rot;
    obj->part[0]->scale.x = 1.0f;
    obj->part[0]->scale.y = 0.19999999f;
    obj->part[0]->scale.z = 1.0f;
    obj->attach_mtx = owner->forms[owner->power_form].f580;
    if (obj->step2 == 0) {
        g_item_state.last_spot = obj->work_b;
        g_item_state.spot_used = 1;
        obj->step2 = 1;
    }
}

/* Item kind 12: empty held step */
void item_kind12_held_noop(GameObject *obj)
{
}

/* Item kind 12: use mode dispatcher */
void item_kind12_tick_use(GameObject *obj)
{
    Player *fighter = (Player *)obj->owner;

    if (!fighter->held_kind) {
        obj_set_mode_owner(obj, ITEM_MODE_THROWN, obj->slot);
        return;
    }
    switch (obj->state) {
    case 0:
        item_kind12_use_init(obj);
        break;
    case 1:
        item_kind12_use_stretch(obj);
        break;
    }
    fighter->held_obj = obj;
}

/* Item kind 12: starts the use mode */
void item_kind12_use_init(GameObject *obj)
{
    Player *fighter = (Player *)obj->owner;

    obj->state++;
    ((char *)&obj->sub)[0] = 0;
    obj->slot = fighter->slot;
    obj->timer = 0;
    item_init_hold_pose(obj);
    obj->attach_mtx = fighter->forms[fighter->power_form].f580;
    fx_spawn_06((GameObject *)fighter);
}

/* Item kind 12: stretches the model while in use */
void item_kind12_use_stretch(GameObject *obj)
{
    Player *fighter = (Player *)obj->owner;

    if (fighter->hitstop) {
        return;
    }
    switch (((char *)&obj->sub)[0]) {
    case 0:
        obj->part[0]->scale.y += 0.06f;
        if (obj->part[0]->scale.y > 1.0f) {
            obj->part[0]->scale.y = 1.0f;
        }
        if (++obj->timer >= 15) {
            ((char *)&obj->sub)[0]++;
        }
        break;
    default:
        obj->part[0]->scale.y -= 0.17999999f;
        if (obj->part[0]->scale.y < 0.19999999f) {
            obj->part[0]->scale.y = 0.19999999f;
        }
        break;
    }
}
