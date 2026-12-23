/* @unit 0c05e118-0c05eb84 -extra=a=400 -macsave=1 */
/* Orbiting item effect: start, run (parts follow a key path, a burst every 5 frames), throw away. */

#include "game/globals.h"
#include "game/protos.h"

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
    signed char step; /* 0x08 */
    char _09[2];
    signed char fb; /* 0x0B */
    char _0C;
    signed char slot; /* 0x0D */
    char _0E[0x1C - 0xE];
    Fighter *owner; /* 0x1C */
    Vec3 pos; /* 0x20 */
    int rot[3]; /* 0x2C */
    Vec3 vel; /* 0x38 */
    Vec3 acc; /* 0x44 */
    char _50[0xEC - 0x50];
    short frame; /* 0xEC */
    short burst; /* 0xEE */
    short tex; /* 0xF0 */
    short left; /* 0xF2 */
    char _F4[0x105 - 0xF4];
    signed char f105; /* 0x105 */
    char _106;
    signed char held; /* 0x107 */
    char _108[0x118 - 0x108];
    void *hold; /* 0x118 */
    char _11C[0x274 - 0x11C];
    float ground; /* 0x274 */
    char _278[0x2E0 - 0x278];
    Model *part[6]; /* 0x2E0 */
    char _2F8[0x30D - 0x2F8];
    signed char mode; /* 0x30D */
    char _30E[2];
    signed char f310[2]; /* 0x310 */
} Effect;

extern void mdl_slot_set_model(char *tex, char *res, char no);

/* a quarter of the way per frame between two entries of a key table */
#define LERP(a, b) ((a) + ((b) - (a)) / 4.0f * (float)r)
#define PATH(m)                                                                                  \
    k = t / 4;                                                                                   \
    r = t % 4;                                                                                   \
    (m)->x = LERP(k_item_gun_recoil_pos[k].x, k_item_gun_recoil_pos[k + 1].x);                                   \
    (m)->y = LERP(k_item_gun_recoil_pos[k].y, k_item_gun_recoil_pos[k + 1].y);                                   \
    (m)->z = LERP(k_item_gun_recoil_pos[k].z, k_item_gun_recoil_pos[k + 1].z);                                   \
    (m)->rx =                                                                                    \
        (int)(LERP(*(k_item_gun_recoil_angles + k), *(k_item_gun_recoil_angles + k + 1)) * 65536.0f / 360.0f + 0.5f) & \
        0xFFFF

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

void item_gun_tick(Effect *e)
{
    int i;

    if (game_should_end_effects()) {
        snd_play_side_se(e->side, 50);
        obj_destroy((GameObject *)e);
        return;
    }
    if (e->mode != 14) {
        for (i = 2; i < 6; i++)
            e->part[i]->on = 0;
    }
    if (e->mode == 5 || e->mode == 14)
        item_draw_marker((GameObject *)e);
    if (e->mode == 16 || e->mode == 0)
        g_item_player_flags[e->slot] = 1;
    switch (e->mode) {
    case 16:
        item_tick_falling((GameObject *)e);
        break;
    case 0:
        idle(e);
        break;
    case 4:
        item_gun_tick_thrown(e);
        break;
    case 5:
        item_gun_tick_held(e);
        break;
    case 14:
        item_gun_tick_firing(e);
        break;
    default:
        obj_destroy((GameObject *)e);
        break;
    }
}

static void idle(Effect *e)
{
    switch (e->step) {
    case 0:
        item_gun_free_init(e);
        break;
    case 1:
        item_gun_free_idle(e);
        break;
    }
}

void item_gun_free_init(Effect *e)
{
    e->step++;
    e->burst = 0;
    e->rot[0] = 0;
    e->rot[2] = 0;
    e->vel = k_item_gun_free_vel;
    e->acc = k_item_gun_free_acc;
    e->f105 = 1;
    e->held = 0;
}

void item_gun_free_idle(Effect *e)
{
    e->frame++;
    e->part[0]->y =
        math_sin_angle16((int)(e->frame * 6 * 65536.0f / 360.0f + 0.5f) & 0xFFFF) * 10.0f;
    e->part[0]->ry += 182;
    e->part[1]->y = e->part[0]->y;
    e->part[1]->ry = e->part[0]->ry;
    if (e->frame % 30 == math_rand_next() % 30)
        fx_spawn_item_sparkle(&e->pos);
    if (e->ground > 0.0f)
        e->vel.y = 0.0f;
    if (!e->f310[0] && !e->f310[1]) {
        if (++e->burst >= 300) {
            if (e->burst >= 360) {
                g_item_state.f315 = e->slot;
                g_item_state.f316 = 1;
                obj_set_mode_owner((GameObject *)e, 3, 2);
                return;
            }
            e->visible = e->frame % 2;
        }
    } else {
        e->visible = 1;
        e->burst = 0;
    }
    math_vec3_accumulate(&e->pos, &e->vel);
    math_vec3_accumulate(&e->vel, &e->acc);
}

void item_gun_tick_held(Effect *e)
{
    Fighter *p = e->owner;

    snd_play_side_se(e->side, 50);
    if (p->held_kind == 0) {
        obj_set_mode_owner((GameObject *)e, 4, e->side);
        return;
    }
    switch (e->step) {
    case 0:
        item_gun_held_init(e);
        break;
    case 1:
        item_gun_held_noop(e);
        break;
    }
    p->held_obj = (GameObject *)e;
}

void item_gun_held_init(Effect *e)
{
    Fighter *p = e->owner;
    int i;

    e->step++;
    e->side = e->owner->slot;
    e->visible = 1;
    e->f105 = 1;
    e->held = 1;
    item_init_hold_pose((GameObject *)e);
    for (i = 0; i < 2; i++) {
        *(Vec3 *)&e->part[i]->x = k_item_gun_free_vel;
        *(Rot3 *)&e->part[i]->rx = k_item_gun_held_rot;
    }
    for (i = 2; i < 6; i++)
        e->part[i]->on = 0;
    e->hold = &p->body[p->power_form][8];
    if (e->fb == 0) {
        g_item_state.f315 = e->slot;
        g_item_state.f316 = 1;
        e->fb = 1;
    }
}

void item_gun_held_noop(Effect *e)
{
}

void item_gun_tick_firing(Effect *e)
{
    Fighter *p = e->owner;

    if (p->held_kind == 0) {
        obj_set_mode_owner((GameObject *)e, 4, e->side);
        return;
    }
    switch (e->step) {
    case 0:
        item_gun_firing_init(e);
        break;
    case 1:
        item_gun_firing_step(e);
        break;
    }
    p->held_obj = (GameObject *)e;
}

void item_gun_firing_init(Effect *e)
{
    int i;

    e->step++;
    e->frame = 0;
    e->burst = 0;
    e->tex = 0;
    for (i = 2; i < 5; i++)
        e->part[i]->on = 1;
    snd_play_side_se(e->side, 49);
}

void item_gun_firing_step(Effect *e)
{
    Fighter *p = e->owner;
    Vec3 pos;
    float s;
    int k, r, t;

    e->part[1]->rz += 10923;
    if (g_frame_counter & 1) {
        mdl_slot_set_model(e->part[5]->tex, ((char *)&g_res_item), e->tex + 25);
        if (++e->tex >= 4)
            e->tex = 0;
        e->part[5]->on = 1;
        e->part[5]->rz = math_rand_next() % 0x10000;
    } else {
        e->part[5]->on = 0;
    }
    if (++e->frame >= 20)
        e->frame = 0;
    t = e->frame;
    PATH(e->part[2]);
    t = (e->frame + 7) % 20;
    PATH(e->part[3]);
    t = (e->frame + 14) % 20;
    PATH(e->part[4]);
    if (e->burst == 0) {
        s = p->body_scale;
        pos = p->pos;
        pos.x += s * (math_cos_angle16(0x14000 - p->rot.y) * 185.0f -
                      math_cos_angle16(0x10000 - p->rot.y) * 13.0f);
        pos.z += s * (math_sin_angle16(0x14000 - p->rot.y) * 185.0f -
                      math_sin_angle16(0x10000 - p->rot.y) * 13.0f);
        if (p->ground_mode != 2)
            pos.y += 80.0f * s;
        else
            pos.y += 92.0f * s;
        fx_spawn_07(&pos, p->rot.y, p->slot);
        e->left--;
        if (e->left < 0) {
            e->left = 0;
            obj_set_mode_owner((GameObject *)e, 4, e->side);
            return;
        }
    }
    if (++e->burst >= 5)
        e->burst = 0;
}

static void throw_start(Effect *e);
static void throw_fall(Effect *e);
static void throw_blink(Effect *e);

void item_gun_tick_thrown(Effect *e)
{
    snd_play_side_se(e->side, 50);
    switch (e->step) {
    case 0:
        throw_start(e);
        break;
    case 1:
        throw_fall(e);
        break;
    case 2:
        throw_blink(e);
        break;
    }
}

static void throw_start(Effect *e)
{
    Fighter *p = e->owner;

    e->side = 2;
    e->step++;
    e->pos = p->pos;
    e->pos.y += 180.0f;
    e->vel.x = -(math_cos_angle16(0x14000 - p->rot.y) * 5.0f);
    e->vel.y = 10.0f;
    e->vel.z = -(math_sin_angle16(0x14000 - p->rot.y) * 5.0f);
    e->acc.x = -e->vel.x / 180.0f;
    e->acc.y = -2.0f;
    e->acc.z = -e->vel.z / 180.0f;
    e->hold = 0;
    e->held = 0;
}

static void throw_fall(Effect *e)
{
    if (e->ground > 0.0f) {
        e->step++;
        e->frame = 0;
        return;
    }
    math_vec3_accumulate(&e->pos, &e->vel);
    math_vec3_accumulate(&e->vel, &e->acc);
    e->part[0]->rx += 182;
    e->part[0]->ry += 364;
    *(Rot3 *)&e->part[1]->rx = *(Rot3 *)&e->part[0]->rx;
}

static void throw_blink(Effect *e)
{
    e->visible = e->frame % 2;
    if (++e->frame > 30)
        obj_destroy((GameObject *)e);
}
