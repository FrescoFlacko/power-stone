/* @unit 0c05e118-0c05eb84 -extra=a=400 -macsave=1 */
/* Orbiting item effect: start, run (parts follow a key path, a burst every 5 frames), throw away. */

#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    signed char on; /* 0x00 */
    char _01[3];
    float x, y, z; /* 0x04 */
    int rx, ry, rz; /* 0x10 */
    char _1C[0x9C - 0x1C];
    char tex[4]; /* 0x9C */
} Model;

typedef struct {
    signed char active; /* 0x00 */
    signed char visible; /* 0x01 */
    char _02;
    signed char side; /* 0x03 */
    char _04[4];
    signed char state; /* 0x08 */
    char _09[2];
    signed char step2; /* 0x0B */
    char _0C;
    signed char slot; /* 0x0D */
    char _0E[0x1C - 0xE];
    Fighter *owner; /* 0x1C */
    Vec3 pos; /* 0x20 */
    int rot[3]; /* 0x2C */
    Vec3 vel; /* 0x38 */
    Vec3 acc; /* 0x44 */
    char _50[0xEC - 0x50];
    short timer; /* 0xEC */
    short count_a; /* 0xEE */
    short count_b; /* 0xF0 */
    short count_c; /* 0xF2 */
    char _F4[0x105 - 0xF4];
    signed char f105; /* 0x105 */
    char _106;
    signed char held; /* 0x107 */
    char _108[0x118 - 0x108];
    void *attach_mtx; /* 0x118 */
    char _11C[0x274 - 0x11C];
    float ground_contact; /* 0x274 */
    char _278[0x2E0 - 0x278];
    Model *part[6]; /* 0x2E0 */
    char _2F8[0x30D - 0x2F8];
    signed char mode; /* 0x30D */
    char _30E[2];
    signed char touched[2]; /* 0x310 */
} Effect;

extern void mdl_slot_set_model(char *tex, char *res, char no);

/* a quarter of the way per frame between two entries of a key table */
#define LERP(a, b) ((a) + ((b) - (a)) / 4.0f * (float)tween)
#define PATH(m)                                                                                  \
    k = phase / 4;                                                                               \
    tween = phase % 4;                                                                           \
    (m)->x = LERP(k_item_gun_recoil_pos[k].x, k_item_gun_recoil_pos[k + 1].x);                   \
    (m)->y = LERP(k_item_gun_recoil_pos[k].y, k_item_gun_recoil_pos[k + 1].y);                   \
    (m)->z = LERP(k_item_gun_recoil_pos[k].z, k_item_gun_recoil_pos[k + 1].z);                   \
    (m)->rx = (int)(LERP(*(k_item_gun_recoil_angles + k), *(k_item_gun_recoil_angles + k + 1)) * \
                        ANGLE_TURN / DEGREES_TURN +                                              \
                    0.5f) &                                                                      \
              ANGLE_MASK

static void idle(Effect *e);
void item_gun_free_init(Effect *e);
void item_gun_free_idle(Effect *e);
void item_gun_tick_held(Effect *e);
void item_gun_held_init(Effect *e);
void item_gun_held_noop(Effect *e);
void item_gun_tick_firing(Effect *e);
void item_gun_firing_init(Effect *e);
void item_gun_firing_step(Effect *e);
void item_gun_tick_thrown(Effect *e);

/* Tick of the gun item (kind 13) */
void item_gun_tick(Effect *effect)
{
    int i;

    if (game_should_end_effects()) {
        snd_play_side_se(effect->side, 50);
        obj_destroy((GameObject *)effect);
        return;
    }
    if (effect->mode != ITEM_MODE_FIRE) {
        for (i = 2; i < 6; i++)
            effect->part[i]->on = 0;
    }
    if (effect->mode == ITEM_MODE_HELD || effect->mode == ITEM_MODE_FIRE)
        item_draw_marker((GameObject *)effect);
    if (effect->mode == ITEM_MODE_FALLING || effect->mode == ITEM_MODE_FREE)
        g_item_player_flags[effect->slot] = 1;
    switch (effect->mode) {
    case ITEM_MODE_FALLING:
        item_tick_falling((GameObject *)effect);
        break;
    case ITEM_MODE_FREE:
        idle(effect);
        break;
    case ITEM_MODE_THROWN:
        item_gun_tick_thrown(effect);
        break;
    case ITEM_MODE_HELD:
        item_gun_tick_held(effect);
        break;
    case ITEM_MODE_FIRE:
        item_gun_tick_firing(effect);
        break;
    default:
        obj_destroy((GameObject *)effect);
        break;
    }
}

/* Gun: free mode dispatcher. */
static void idle(Effect *effect)
{
    switch (effect->state) {
    case 0:
        item_gun_free_init(effect);
        break;
    case 1:
        item_gun_free_idle(effect);
        break;
    }
}

/* Gun: starts lying on the ground */
void item_gun_free_init(Effect *effect)
{
    effect->state++;
    effect->count_a = 0;
    effect->rot[0] = 0;
    effect->rot[2] = 0;
    effect->vel = k_item_gun_free_vel;
    effect->acc = k_item_gun_free_acc;
    effect->f105 = 1;
    effect->held = 0;
}

/* Gun: lying on the ground */
void item_gun_free_idle(Effect *effect)
{
    effect->timer++;
    effect->part[0]->y =
        math_sin_angle16((int)(effect->timer * 6 * ANGLE_TURN / DEGREES_TURN + 0.5f) & ANGLE_MASK) *
        10.0f;
    effect->part[0]->ry += ANGLE_1;
    effect->part[1]->y = effect->part[0]->y;
    effect->part[1]->ry = effect->part[0]->ry;
    if (effect->timer % 30 == math_rand_next() % 30)
        fx_spawn_item_sparkle(&effect->pos);
    if (effect->ground_contact > 0.0f)
        effect->vel.y = 0.0f;
    if (!effect->touched[0] && !effect->touched[1]) {
        if (++effect->count_a >= 300) {
            if (effect->count_a >= 360) {
                g_item_state.last_spot = effect->slot;
                g_item_state.spot_used = 1;
                obj_set_mode_owner((GameObject *)effect, ITEM_MODE_GONE, SLOT_NONE);
                return;
            }
            effect->visible = effect->timer % 2;
        }
    } else {
        effect->visible = 1;
        effect->count_a = 0;
    }
    math_vec3_accumulate(&effect->pos, &effect->vel);
    math_vec3_accumulate(&effect->vel, &effect->acc);
}

/* Gun: held mode dispatcher */
void item_gun_tick_held(Effect *effect)
{
    Fighter *fighter = effect->owner;

    snd_play_side_se(effect->side, 50);
    if (fighter->held_kind == 0) {
        obj_set_mode_owner((GameObject *)effect, ITEM_MODE_THROWN, effect->side);
        return;
    }
    switch (effect->state) {
    case 0:
        item_gun_held_init(effect);
        break;
    case 1:
        item_gun_held_noop(effect);
        break;
    }
    fighter->held_obj = (GameObject *)effect;
}

/* Gun: starts the held mode */
void item_gun_held_init(Effect *effect)
{
    Fighter *fighter = effect->owner;
    int i;

    effect->state++;
    effect->side = effect->owner->slot;
    effect->visible = 1;
    effect->f105 = 1;
    effect->held = 1;
    item_init_hold_pose((GameObject *)effect);
    for (i = 0; i < 2; i++) {
        *(Vec3 *)&effect->part[i]->x = k_item_gun_free_vel;
        *(Rot3 *)&effect->part[i]->rx = k_item_gun_held_rot;
    }
    for (i = 2; i < 6; i++)
        effect->part[i]->on = 0;
    effect->attach_mtx = &fighter->body[fighter->power_form][8];
    if (effect->step2 == 0) {
        g_item_state.last_spot = effect->slot;
        g_item_state.spot_used = 1;
        effect->step2 = 1;
    }
}

/* Gun: empty held step */
void item_gun_held_noop(Effect *effect)
{
}

/* Gun: firing mode dispatcher */
void item_gun_tick_firing(Effect *effect)
{
    Fighter *fighter = effect->owner;

    if (fighter->held_kind == 0) {
        obj_set_mode_owner((GameObject *)effect, ITEM_MODE_THROWN, effect->side);
        return;
    }
    switch (effect->state) {
    case 0:
        item_gun_firing_init(effect);
        break;
    case 1:
        item_gun_firing_step(effect);
        break;
    }
    fighter->held_obj = (GameObject *)effect;
}

/* Gun: starts firing */
void item_gun_firing_init(Effect *effect)
{
    int i;

    effect->state++;
    effect->timer = 0;
    effect->count_a = 0;
    effect->count_b = 0;
    for (i = 2; i < 5; i++)
        effect->part[i]->on = 1;
    snd_play_side_se(effect->side, 49);
}

/* Gun: fires shots and counts the ammunition */
void item_gun_firing_step(Effect *effect)
{
    Fighter *fighter = effect->owner;
    Vec3 pos;
    float body_scale;
    int k, tween, phase;

    effect->part[1]->rz += 10923;
    if (g_frame_counter & 1) {
        mdl_slot_set_model(effect->part[5]->tex, ((char *)&g_res_item), effect->count_b + 25);
        if (++effect->count_b >= 4)
            effect->count_b = 0;
        effect->part[5]->on = 1;
        effect->part[5]->rz = math_rand_next() % ANGLE_360;
    } else {
        effect->part[5]->on = 0;
    }
    if (++effect->timer >= 20)
        effect->timer = 0;
    phase = effect->timer;
    PATH(effect->part[2]);
    phase = (effect->timer + 7) % 20;
    PATH(effect->part[3]);
    phase = (effect->timer + 14) % 20;
    PATH(effect->part[4]);
    if (effect->count_a == 0) {
        body_scale = fighter->body_scale;
        pos = fighter->pos;
        pos.x += body_scale * (math_cos_angle16(HEADING_BASE - fighter->rot.y) * 185.0f -
                               math_cos_angle16(ANGLE_360 - fighter->rot.y) * 13.0f);
        pos.z += body_scale * (math_sin_angle16(HEADING_BASE - fighter->rot.y) * 185.0f -
                               math_sin_angle16(ANGLE_360 - fighter->rot.y) * 13.0f);
        if (fighter->ground_mode != GROUND_AIR)
            pos.y += 80.0f * body_scale;
        else
            pos.y += 92.0f * body_scale;
        fx_spawn_07(&pos, fighter->rot.y, fighter->slot);
        effect->count_c--;
        if (effect->count_c < 0) {
            effect->count_c = 0;
            obj_set_mode_owner((GameObject *)effect, ITEM_MODE_THROWN, effect->side);
            return;
        }
    }
    if (++effect->count_a >= 5)
        effect->count_a = 0;
}

static void throw_start(Effect *e);
static void throw_fall(Effect *e);
static void throw_blink(Effect *e);

/* Gun: thrown flight */
void item_gun_tick_thrown(Effect *effect)
{
    snd_play_side_se(effect->side, 50);
    switch (effect->state) {
    case 0:
        throw_start(effect);
        break;
    case 1:
        throw_fall(effect);
        break;
    case 2:
        throw_blink(effect);
        break;
    }
}

/* Gun: thrown over the shoulder of the owner when it is empty or dropped. */
static void throw_start(Effect *effect)
{
    Fighter *fighter = effect->owner;

    effect->side = 2;
    effect->state++;
    effect->pos = fighter->pos;
    effect->pos.y += 180.0f;
    effect->vel.x = -(math_cos_angle16(HEADING_BASE - fighter->rot.y) * 5.0f);
    effect->vel.y = 10.0f;
    effect->vel.z = -(math_sin_angle16(HEADING_BASE - fighter->rot.y) * 5.0f);
    effect->acc.x = -effect->vel.x / 180.0f;
    effect->acc.y = -2.0f;
    effect->acc.z = -effect->vel.z / 180.0f;
    effect->attach_mtx = 0;
    effect->held = 0;
}

/* Gun: tumbles until it touches the ground; the second part turns with it. */
static void throw_fall(Effect *effect)
{
    if (effect->ground_contact > 0.0f) {
        effect->state++;
        effect->timer = 0;
        return;
    }
    math_vec3_accumulate(&effect->pos, &effect->vel);
    math_vec3_accumulate(&effect->vel, &effect->acc);
    effect->part[0]->rx += ANGLE_1;
    effect->part[0]->ry += ANGLE_2;
    *(Rot3 *)&effect->part[1]->rx = *(Rot3 *)&effect->part[0]->rx;
}

/* Gun: blinks for 30 frames and is gone. */
static void throw_blink(Effect *effect)
{
    effect->visible = effect->timer % 2;
    if (++effect->timer > 30)
        obj_destroy((GameObject *)effect);
}
