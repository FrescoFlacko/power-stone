/* @unit 0c05ad7c-0c05b6dc -macsave=1 -extra=a=400 */
/* Items: the kinds with ammunition (0, 2, 14) and the steps that most kinds share: fall, lie on the stage, be
   held, be thrown away. */
#include "game/globals.h"
#include "../include/ps1_constants.h"

typedef struct {
    char p0[0x580];
    char f580;
    char p581[3520 - 0x581];
} PlForm;
typedef struct {
    char p0000[3];
    signed char slot; /* 0x0003 */
    char p0004[0x20 - 4];
    Vec3 pos; /* 0x0020 */
    Rot3 rot; /* 0x002C */
    char p0038[0x300 - 0x38];
    PlForm forms[2]; /* 0x0300 */
    char p1e80[0x71CC - 0x300 - 2 * 3520];
    GameObject *held_obj; /* 0x71CC */
    char p71d0[0x71F1 - 0x71D0];
    signed char power_form; /* 0x71F1 */
    char p71f2[0x7236 - 0x71F2];
    signed char held_kind; /* 0x7236 */
    char p7237[0x7298 - 0x7237];
    float body_scale; /* 0x7298 */
} Pl;


extern int game_should_end_effects(void);
extern void obj_destroy(GameObject *o);
extern void item_draw_marker(GameObject *o);
extern void math_vec3_accumulate(Vec3 *dst, Vec3 *src);
extern int math_rand_next(void);
extern void fx_spawn_item_sparkle(Vec3 *pos);
extern void obj_set_mode_owner(GameObject *o, int mode, int id);
extern void item_init_hold_pose(GameObject *o);
extern void snd_play_side_se(int id, int n);
extern void fx_spawn_01(Vec3 *, int, char);
extern void fx_spawn_02(Vec3 *, int, signed char);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);
extern void fx_spawn_05(Vec3 *, int, signed char);

void item_tick_falling(GameObject *o);
static void item_falling_init(GameObject *o);
static void item_falling_update(GameObject *o);
void item_tick_free(GameObject *o);
void item_free_init(GameObject *o);
void item_free_update(GameObject *o);
void item_tick_held(GameObject *o);
void item_attach_to_hand(GameObject *o);
void item_held_noop(GameObject *o);
void item_tick_mode15_action(GameObject *o);
void obj_launch_owner_projectile(GameObject *o);
void item_tick_mode15_emit(GameObject *o);
void item_tick_thrown(GameObject *o);
void item_thrown_launch(GameObject *o);
void item_thrown_fly(GameObject *o);
void item_thrown_blink_out(GameObject *o);

/* Update of these items: runs the handler of the item mode. Items disappear when the round is over. */
void item_tick_by_mode(GameObject *obj)
{
    if (game_should_end_effects()) {
        obj_destroy(obj);
        return;
    }
    if (obj->mode == ITEM_MODE_HELD || obj->mode == ITEM_MODE_FIRE) {
        item_draw_marker(obj);
    }
    if (obj->item_kind == ITEM_KIND_BURST_GUN_B && obj->mode != ITEM_MODE_FIRE) {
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
        item_tick_free(obj);
        break;
    case ITEM_MODE_THROWN:
        item_tick_thrown(obj);
        break;
    case ITEM_MODE_HELD:
        item_tick_held(obj);
        break;
    case ITEM_MODE_FIRE:
        item_tick_mode15_action(obj);
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

/* Mode FALLING: comes out of a chest. */
void item_tick_falling(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        item_falling_init(obj);
        break;
    case 1:
        item_falling_update(obj);
        break;
    }
}

static void item_falling_init(GameObject *obj)
{
    obj->state++;
    obj->vel = k_item_falling_vel;
    obj->acc = k_item_falling_acc;
}

/* Falls for at least 5 frames, then lies on the ground. */
static void item_falling_update(GameObject *obj)
{
    if (++obj->timer > 5 && obj->ground_contact > 0.0f) {
        obj_set_mode_owner(obj, ITEM_MODE_FREE, obj->slot);
        return;
    }
    math_vec3_accumulate(&obj->pos, &obj->vel);
    math_vec3_accumulate(&obj->vel, &obj->acc);
}

/* Mode FREE: lies on the stage. */
void item_tick_free(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        item_free_init(obj);
        break;
    case 1:
        item_free_update(obj);
        break;
    }
}

/* Makes it touchable again and resets the time it has left. */
void item_free_init(GameObject *obj)
{
    obj->state++;
    obj->count_a = 0;
    obj->rot.x = 0;
    obj->rot.z = 0;
    obj->vel = k_item_free_vel;
    obj->acc = k_item_free_acc;
    obj->hit_on[0] = 1;
    obj->hit_on[2] = 0;
}

/* Floats, turns and sparkles. If no fighter is near for 240 frames it starts to blink, after 360 it disappears and
   gives its spawn spot back to the item director. */
void item_free_update(GameObject *obj)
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
        if (++obj->count_a >= 240) {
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

/* Mode HELD: follows the hand. When the owner lets go it is thrown away. */
void item_tick_held(GameObject *obj)
{
    Pl *fighter = (Pl *)obj->owner;

    if (!fighter->held_kind) {
        obj_set_mode_owner(obj, ITEM_MODE_THROWN, obj->slot);
        return;
    }
    switch (obj->state) {
    case 0:
        item_attach_to_hand(obj);
        break;
    case 1:
        item_held_noop(obj);
        break;
    }
    fighter->held_obj = obj;
}

/* Attaches the model to the hand joint. The first pick-up gives the spawn spot back to the item director. */
void item_attach_to_hand(GameObject *obj)
{
    Pl *fighter = (Pl *)obj->owner;

    obj->state++;
    obj->slot = obj->owner->slot;
    obj->visible = 1;
    obj->hit_on[0] = 1;
    obj->hit_on[2] = 1;
    item_init_hold_pose(obj);
    obj->part[0]->pos = k_item_free_vel;
    obj->part[0]->rot = k_item_attach_to_hand_rot;
    if (obj->item_kind == ITEM_KIND_BURST_GUN_B) {
        snd_play_side_se(obj->slot, SE_BURST_GUN_B_MOVED);
    }
    if (obj->item_kind == ITEM_KIND_BURST_GUN_A) {
        obj->part[0]->flags = DRAW_POS_ROT;
    }
    obj->attach_mtx = &fighter->forms[fighter->power_form].f580;
    if (!obj->step2) {
        g_item_state.last_spot = obj->work_b;
        g_item_state.spot_used = 1;
        obj->step2 = 1;
    }
}

/* Empty held step shared by items */
void item_held_noop(GameObject *obj)
{
}

/* Runs the special use (mode 15) of an item */
void item_tick_mode15_action(GameObject *obj)
{
    Pl *fighter = (Pl *)obj->owner;

    if (!fighter->held_kind) {
        obj_set_mode_owner(obj, ITEM_MODE_THROWN, obj->slot);
        return;
    }
    switch (obj->state) {
    case 0:
        obj_launch_owner_projectile(obj);
        break;
    case 1:
        item_tick_mode15_emit(obj);
        break;
    }
    fighter->held_obj = obj;
}

/* Uses the item: takes one shot off the count and fires in front of the owner, scaled with its body. Kinds 0 and 2
   fire their own projectile, kind 14 opens its second part. */
void obj_launch_owner_projectile(GameObject *obj)
{
    Pl *fighter = (Pl *)obj->owner;
    Vec3 pos;
    float body_scale;

    obj->state++;
    obj->timer = 0;
    if (--obj->count_c < 0) {
        obj->count_c = 0;
    }
    body_scale = fighter->body_scale;
    pos = fighter->pos;
    switch (obj->item_kind) {
    case ITEM_KIND_BURST_GUN_A:
        pos.x += math_cos_angle16(-fighter->rot.y + HEADING_BASE) * body_scale * 100.0f;
        pos.y += body_scale * 160.0f;
        pos.z += math_sin_angle16(-fighter->rot.y + HEADING_BASE) * body_scale * 100.0f;
        fx_spawn_01(&pos, fighter->rot.y, fighter->slot);
        snd_play_side_se(obj->slot, SE_BURST_GUN_A);
        break;
    case ITEM_KIND_RECOIL_GUN:
        pos.x += math_cos_angle16(-fighter->rot.y + HEADING_BASE) * body_scale * 100.0f;
        pos.y += body_scale * 160.0f;
        pos.z += math_sin_angle16(-fighter->rot.y + HEADING_BASE) * body_scale * 100.0f;
        fx_spawn_02(&pos, fighter->rot.y, fighter->slot);
        snd_play_side_se(obj->slot, SE_RECOIL_GUN);
        break;
    case ITEM_KIND_BURST_GUN_B:
        obj->part[1]->active = 1;
        obj->part[1]->rot.z = math_rand_next() % ANGLE_360;
        obj->part[1]->scale.x = 0.0f;
        obj->part[1]->scale.y = 0.0f;
        obj->part[1]->scale.z = 0.0f;
        obj->part[1]->color.r = 1.0f;
        obj->part[1]->color.g = 1.0f;
        obj->part[1]->color.b = 1.0f;
        pos.x += math_cos_angle16(-fighter->rot.y + HEADING_BASE) * body_scale * 100.0f;
        pos.y += body_scale * 160.0f;
        pos.z += math_sin_angle16(-fighter->rot.y + HEADING_BASE) * body_scale * 100.0f;
        fx_spawn_05(&pos, fighter->rot.y, fighter->slot);
        snd_play_side_se(obj->slot, SE_BURST_GUN_B);
        break;
    }
}

/* Emits the effects of an item in mode 15 */
void item_tick_mode15_emit(GameObject *obj)
{
    Pl *fighter = (Pl *)obj->owner;
    Vec3 pos;
    float body_scale;

    if (obj->item_kind == ITEM_KIND_BURST_GUN_B) {
        obj->timer++;
        if (obj->timer == 5 || obj->timer == 10 || obj->timer == 15 || obj->timer == 20) {
            body_scale = fighter->body_scale;
            pos = fighter->pos;
            pos.x += math_cos_angle16(-fighter->rot.y + HEADING_BASE) * body_scale * 100.0f;
            pos.y += body_scale * 160.0f;
            pos.z += math_sin_angle16(-fighter->rot.y + HEADING_BASE) * body_scale * 100.0f;
            fx_spawn_05(&pos, fighter->rot.y, fighter->slot);
        }
        if (obj->part[1]->color.r > 0.0f) {
            obj->part[1]->scale.x += 0.049999997f;
            obj->part[1]->scale.y += 0.049999997f;
            obj->part[1]->scale.z += 0.049999997f;
            obj->part[1]->color.r -= 0.049999997f;
            obj->part[1]->color.g -= 0.049999997f;
            obj->part[1]->color.b -= 0.049999997f;
            return;
        } else {
            obj->part[1]->active = 0;
        }
    }
}

/* Mode THROWN: an item that was used up or dropped. */
void item_tick_thrown(GameObject *obj)
{
    if (obj->item_kind == ITEM_KIND_BURST_GUN_B) {
        snd_play_side_se(obj->slot, SE_BURST_GUN_B_MOVED);
    }
    switch (obj->state) {
    case 0:
        item_thrown_launch(obj);
        break;
    case 1:
        item_thrown_fly(obj);
        break;
    case 2:
        item_thrown_blink_out(obj);
        break;
    }
}

/* Throws it over the shoulder of the owner. */
void item_thrown_launch(GameObject *obj)
{
    GameObject *owner = obj->owner;

    obj->slot = SLOT_NONE;
    obj->state++;
    obj->pos = owner->pos;
    obj->pos.y += 180.0f;
    obj->vel.x = -(math_cos_angle16(-owner->rot.y + HEADING_BASE) * 5.0f);
    obj->vel.y = 10.0f;
    obj->vel.z = -(math_sin_angle16(-owner->rot.y + HEADING_BASE) * 5.0f);
    obj->acc.x = -obj->vel.x / 180.0f;
    obj->acc.y = -2.0f;
    obj->acc.z = -obj->vel.z / 180.0f;
    obj->attach_mtx = 0;
    obj->hit_on[2] = 0;
}

/* Tumbles until it touches the ground. */
void item_thrown_fly(GameObject *obj)
{
    if (obj->ground_contact > 0.0f) {
        obj->state++;
        obj->timer = 0;
        return;
    }
    math_vec3_accumulate(&obj->pos, &obj->vel);
    math_vec3_accumulate(&obj->vel, &obj->acc);
    obj->part[0]->rot.x += 0xB6;
    obj->part[0]->rot.y += 0x16C;
}

/* Blinks for 30 frames and is gone. */
void item_thrown_blink_out(GameObject *obj)
{
    obj->visible = obj->timer % 2;
    if (++obj->timer > 30) {
        obj_destroy(obj);
    }
}
