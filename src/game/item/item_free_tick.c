/* @unit 0c05b6dc-0c05ba04 -extra=a=400 -macsave=1 */
#include "game/globals.h"
#include "game/protos.h"


#define ANG(deg) ((int)((deg)*65536.0f / 360.0f + 0.5f) & 0xffff)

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
    void *item;
    char pad71d0[0x71f1 - 0x71d0];
    char f71f1;
    char pad71f2[0x7236 - 0x71f2];
    char f7236;
} Player;


void item_tick(GameObject *p)
{
    if (game_should_end_effects()) {
        obj_destroy(p);
        return;
    }
    if (p->mode == 5 || p->mode == 13) {
        item_draw_marker(p);
        if (--p->count_c < 0) {
            p->count_c = 0;
        }
    }
    if (p->mode == 16 || p->mode == 0) {
        g_item_player_flags[p->f0d] = 1;
    }
    switch (p->mode) {
    case 16:
        item_tick_falling(p);
        break;
    case 0:
        item_free_drop_dispatch(p);
        break;
    case 4:
        item_tick_thrown(p);
        break;
    case 5:
        item_tick_held(p);
        break;
    case 13:
        item_held_dispatch(p);
        break;
    default:
        obj_destroy(p);
        break;
    }
}

void item_free_drop_dispatch(GameObject *p)
{
    switch (p->state) {
    case 0:
        item_free_drop_init(p);
        break;
    case 1:
        item_free_drop_idle(p);
        break;
    }
}

void item_free_drop_init(GameObject *p)
{
    p->state++;
    p->count_a = 0;
    p->rot.x = 0;
    p->rot.z = 0;
    p->vel = k_item_free_drop_vel;
    p->acc = k_item_free_drop_acc;
    p->hit_on[0] = 1;
    p->hit_on[2] = 0;
}

void item_free_drop_idle(GameObject *p)
{
    p->timer++;
    p->part[0]->pos.y = 50.0f + 10.0f * math_sin_angle16(ANG(p->timer * 6));
    p->part[0]->rot.y += 0xb6;
    if (p->timer % 30 == math_rand_next() % 30) {
        fx_spawn_item_sparkle(&p->pos);
    }
    if (p->ground_contact > 0.0f) {
        p->vel.y = 0.0f;
    }
    if (!p->touched[0] && !p->touched[1]) {
        if (++p->count_a >= 300) {
            if (p->count_a > 360) {
                g_item_state.f315 = p->f0d;
                g_item_state.f316 = 1;
                obj_set_mode_owner(p, 3, 2);
                return;
            }
            p->visible = p->timer % 2;
        }
    } else {
        p->visible = 1;
        p->count_a = 0;
    }
    math_vec3_accumulate(&p->pos, &p->vel);
    math_vec3_accumulate(&p->vel, &p->acc);
}

void item_held_dispatch(GameObject *p)
{
    Player *owner = (Player *)p->owner;

    if (owner->f7236 == 0) {
        obj_set_mode_owner(p, 4, p->slot);
        return;
    }
    switch (p->state) {
    case 0:
        item_bomb_held_init(p);
        break;
    case 1:
        item_bomb_held_noop(p);
        break;
    }
    owner->item = p;
}

void item_bomb_held_init(GameObject *p)
{
    Player *owner = (Player *)p->owner;

    p->state++;
    p->slot = owner->slot;
    item_init_hold_pose(p);
    p->attach_mtx = owner->forms[owner->f71f1].f580;
}

void item_bomb_held_noop(GameObject *p)
{
}
