/* @unit 0c05c118-0c05c6e0 -macsave=1 -extra=a=400 */

#define OWN_game_should_end_effects
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    char pad0[3];
    signed char id;
    char pad4[0x2c - 4];
    Rot3 rot;
    char pad38[0x300 - 0x38];
    struct {
        Joint a[8];
        Joint b;
        Joint c[11];
    } mats[8];
    char pad7100[0x71cc - 0x7100];
    GameObject *item;
    char pad71d0[0x71f1 - 0x71d0];
    signed char form;
    char pad71f2[0x7236 - 0x71f2];
    signed char f7236;
} Player;

extern int game_should_end_effects(GameObject *);


void item_kind1_tick(GameObject *o)
{
    if (game_should_end_effects(o)) {
        obj_destroy(o);
        return;
    }
    if (o->mode != 14) {
        o->part[1]->active = 0;
    }
    if (o->mode == 16 || o->mode == 0) {
        g_item_player_flags[o->f0d] = 1;
    }
    switch (o->mode) {
    case 16:
        item_tick_falling(o);
        break;
    case 0:
        item_kind1_tick_free(o);
        break;
    case 4:
        item_tick_thrown(o);
        break;
    case 5:
        item_kind1_tick_held(o);
        break;
    case 14:
        item_kind1_tick_use(o);
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void item_kind1_tick_free(GameObject *o)
{
    switch (o->state) {
    case 0:
        item_kind1_free_init(o);
        break;
    case 1:
        item_kind1_free_idle(o);
        break;
    }
}

void item_kind1_free_init(GameObject *o)
{
    o->state++;
    o->count_a = 0;
    o->rot.x = 0;
    o->rot.z = 0;
    o->vel = k_item_kind1_free_vel;
    o->acc = k_item_kind1_free_acc;
    o->hit_on[0] = 1;
    o->hit_on[2] = 0;
}

void item_kind1_free_idle(GameObject *o)
{
    o->timer++;
    o->part[0]->pos.y =
        math_sin_angle16((int)((float)(o->timer * 6) * 65536.0f / 360.0f + 0.5f) & 0xFFFF) * 10.0f;
    o->part[0]->rot.y += 182;
    if (o->timer % 30 == math_rand_next() % 30) {
        fx_spawn_item_sparkle(&o->pos);
    }
    if (o->ground_contact > 0.0f) {
        o->vel.y = 0.0f;
    }
    if (o->touched[0] == 0 && o->touched[1] == 0) {
        if (0U) {
        }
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

void item_kind1_tick_held(GameObject *o)
{
    Player *pl = (Player *)o->owner;

    item_draw_marker(o);
    if (!pl->f7236) {
        obj_set_mode_owner(o, 4, o->slot);
        return;
    }
    switch (o->state) {
    case 0:
        item_kind1_held_init(o);
        break;
    case 1:
        item_kind1_held_noop(o);
        break;
    }
    pl->item = o;
}

void item_kind1_held_init(GameObject *o)
{
    Player *pl = (Player *)o->owner;

    o->state++;
    o->slot = ((Player *)o->owner)->id;
    o->flags = 15;
    o->visible = 1;
    o->hit_on[0] = 1;
    o->hit_on[2] = 1;
    item_init_hold_pose(o);
    o->part[0]->pos = k_item_kind1_free_vel;
    o->part[0]->rot = k_item_kind1_held_rot;
    o->attach_mtx = (void *)(&pl->mats[pl->form].b);
    if (!o->step2) {
        g_item_state.f315 = o->f0d;
        g_item_state.f316 = 1;
        o->step2 = 1;
    }
}

void item_kind1_held_noop(GameObject *o)
{
}

void item_kind1_tick_use(GameObject *o)
{
    Player *pl = (Player *)o->owner;

    item_draw_marker(o);
    o->count_c -= 3;
    if (o->count_c < 0) {
        o->count_c = 0;
        obj_set_mode_owner(o, 4, o->slot);
        return;
    }
    if (!pl->f7236) {
        obj_set_mode_owner(o, 4, o->slot);
        return;
    }
    switch (o->state) {
    case 0:
        item_kind1_use_init(o);
        break;
    case 1:
        fx_tick_pulsing_emitter(o);
        break;
    }
    pl->item = o;
}

void item_kind1_use_init(GameObject *o)
{
    o->state++;
    o->part[1]->active = 1;
    o->part[1]->scale.x = 0.199999988f;
    o->part[1]->scale.y = 0.199999988f;
    o->part[1]->scale.z = 0.199999988f;
    o->timer = 0;
    o->count_a = 0;
    o->count_b = 0;
    snd_play_side_se(o->slot, 28);
}

void fx_tick_pulsing_emitter(GameObject *o)
{
    Vec3 src;
    Vec3 dst;
    Player *pl = (Player *)o->owner;

    o->part[1]->rot.z += 0x31C7;
    switch (o->sub) {
    case 0:
        o->part[1]->scale.x += 0.199999988f;
        o->part[1]->scale.y += 0.199999988f;
        o->part[1]->scale.z += 0.199999988f;
        if (++o->timer >= 3) {
            o->sub++;
            o->timer = 0;
        }
        break;
    case 1:
        o->part[1]->scale.x = math_sin_angle16(o->timer * 30) * 0.5f + 1.0f;
        o->part[1]->scale.y = math_sin_angle16(o->timer * 30) * 0.5f + 1.0f;
        o->part[1]->scale.z = math_sin_angle16(o->timer * 15) * 0.25f + 1.0f;
        if (++o->timer >= 12) {
            o->timer = 0;
        }
        break;
    }
    nlSelectMatrixStack(1);
    nlLoadMatrix(o->mtx);
    src.x = 0.0f;
    src.y = 12.3999996f;
    src.z = 76.0f;
    nlCalcPoint(&src, &dst);
    if (o->count_a == 0) {
        fx_spawn_heading_shot(&dst, &pl->rot, pl->id, 1);
    } else if (o->count_a % 4 == 0) {
        fx_spawn_heading_shot(&dst, &pl->rot, pl->id, 0);
    }
    if (++o->count_a >= 16) {
        o->count_a = 0;
    }
}
