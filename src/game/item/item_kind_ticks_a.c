/* @unit 0c05d8c4-0c05dc20 -extra=a=400 -macsave=1 */

#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    char pad0[0x840];
    char f840;
    char pad841[3520 - 0x841];
} PlSub;

typedef struct Player {
    char pad0[3];
    char f3;
    char pad4[0x300 - 4];
    PlSub sub[2];
    char pad[0x71cc - 0x300 - 2 * 3520];
    GameObject *f71cc;
    char pad71d0[0x71f1 - 0x71d0];
    char f71f1;
    char pad71f2[0x7236 - 0x71f2];
    char f7236;
} Player;


void item_kind11_tick(GameObject *o)
{
    if (game_should_end_effects()) {
        obj_destroy(o);
        return;
    }
    if (o->mode == 5) {
        item_draw_marker(o);
        if (--o->count_c < 0) {
            o->count_c = 0;
        }
    }
    if (o->mode == 16 || o->mode == 0) {
        g_item_player_flags[o->f0d] = 1;
    }
    switch (o->mode) {
    case 16:
        item_tick_falling(o);
        break;
    case 0:
        item_kind11_tick_free(o);
        break;
    case 4:
        item_tick_thrown(o);
        break;
    case 5:
        item_kind11_tick_held(o);
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void item_kind11_tick_free(GameObject *o)
{
    switch (o->state) {
    case 0:
        item_kind11_free_init(o);
        break;
    case 1:
        item_kind11_free_idle(o);
        break;
    }
}

void item_kind11_free_init(GameObject *o)
{
    o->state++;
    o->count_a = 0;
    o->rot.x = 0;
    o->rot.z = 0;
    o->vel = k_item_kind11_free_vel;
    o->acc = k_item_kind11_free_acc;
    o->hit_on[0] = 1;
    o->hit_on[2] = 0;
}

void item_kind11_free_idle(GameObject *o)
{
    o->timer++;
    o->part[0]->pos.y =
        math_sin_angle16((int)((float)(o->timer * 6) * 65536.0f / 360.0f + 0.5f) & 0xFFFF) * 10.0f +
        50.0f;
    o->part[0]->rot.y += 182;
    if (o->timer % 30 == math_rand_next() % 30) {
        fx_spawn_item_sparkle(&o->pos);
    }
    if (o->ground_contact > 0.0f) {
        o->vel.y = 0.0f;
    }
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

void item_kind11_tick_held(GameObject *o)
{
    Player *owner = (Player *)o->owner;

    if (!owner->f7236) {
        obj_set_mode_owner(o, 4, o->slot);
        return;
    }
    switch (o->state) {
    case 0:
        item_kind11_held_init(o);
        break;
    case 1:
        item_kind11_held_noop(o);
        break;
    }
    owner->f71cc = o;
}

void item_kind11_held_init(GameObject *o)
{
    Player *owner = (Player *)o->owner;

    o->state++;
    o->slot = ((Player *)o->owner)->f3;
    o->visible = 1;
    o->part[0]->flags = 15;
    o->hit_on[0] = 1;
    o->hit_on[2] = 1;
    item_init_hold_pose(o);
    obj_reset_part_transforms(o);
    o->attach_mtx = (void *)(&owner->sub[owner->f71f1].f840);
    if (!o->step2) {
        g_item_state.f315 = o->f0d;
        g_item_state.f316 = 1;
        o->step2 = 1;
    }
}

void item_kind11_held_noop(GameObject *o)
{
}
