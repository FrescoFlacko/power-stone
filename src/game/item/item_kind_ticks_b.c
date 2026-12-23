/* @unit 0c05dc20-0c05e118 -extra=a=400 -macsave=1 */
#define OWN_game_should_end_effects
#include "game/globals.h"
#include "game/protos.h"

extern int game_should_end_effects(void *);

#define ANG(deg) ((int)((deg)*65536.0f / 360.0f + 0.5f) & 0xffff)

typedef struct {
    char pad0[0x580];
    char f580[0xdc0 - 0x580];
} Form;

typedef struct {
    char pad0[3];
    char slot;
    char pad4[0x10b - 4];
    char f10b;
    char pad10c[0x300 - 0x10c];
    Form forms[2];
    char pad1e80[0x71cc - 0x1e80];
    void *item;
    char pad71d0[0x71f1 - 0x71d0];
    char f71f1;
    char pad71f2[0x7236 - 0x71f2];
    char f7236;
} Player;


void item_kind12_tick(GameObject *p)
{
    if (game_should_end_effects(p)) {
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
        item_kind12_tick_free(p);
        break;
    case 4:
        item_tick_thrown(p);
        break;
    case 5:
        item_kind12_tick_held(p);
        break;
    case 13:
        item_kind12_tick_use(p);
        break;
    default:
        obj_destroy(p);
        break;
    }
}

void item_kind12_tick_free(GameObject *p)
{
    switch (p->state) {
    case 0:
        item_kind12_free_init(p);
        break;
    case 1:
        item_kind12_free_idle(p);
        break;
    }
}

void item_kind12_free_init(GameObject *p)
{
    p->state++;
    p->count_a = 0;
    p->rot.x = 0;
    p->rot.z = 0;
    p->vel = k_item_kind12_free_vel;
    p->acc = k_item_kind12_free_acc;
    p->hit_on[0] = 1;
    p->hit_on[2] = 0;
}

void item_kind12_free_idle(GameObject *p)
{
    p->timer++;
    p->part[0]->pos.y = -30.0f + 10.0f * math_sin_angle16(ANG(p->timer * 6));
    p->part[0]->rot.y += 0xb6;
    if (p->timer % 30 == math_rand_next() % 30) {
        fx_spawn_item_sparkle(&p->pos);
    }
    if (p->ground_contact > 0.0f) {
        p->vel.y = 0.0f;
    }
    if (!p->touched[0] && !p->touched[1]) {
        if (++p->count_a >= 300) {
            if (++p->count_a >= 360) {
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

void item_kind12_tick_held(GameObject *p)
{
    Player *owner = (Player *)p->owner;

    if (owner->f7236 == 0) {
        obj_set_mode_owner(p, 4, p->slot);
        return;
    }
    switch (p->state) {
    case 0:
        item_kind12_held_init(p);
        break;
    case 1:
        item_kind12_held_noop(p);
        break;
    }
    owner->item = p;
}

void item_kind12_held_init(GameObject *p)
{
    Player *owner = (Player *)p->owner;

    p->state++;
    p->slot = ((Player *)p->owner)->slot;
    p->visible = 1;
    p->hit_on[0] = 1;
    p->hit_on[2] = 1;
    item_init_hold_pose(p);
    p->part[0]->pos = k_item_kind12_free_vel;
    p->part[0]->rot = k_item_kind12_held_rot;
    p->part[0]->scale.x = 1.0f;
    p->part[0]->scale.y = 0.19999999f;
    p->part[0]->scale.z = 1.0f;
    p->attach_mtx = owner->forms[owner->f71f1].f580;
    if (p->step2 == 0) {
        g_item_state.f315 = p->f0d;
        g_item_state.f316 = 1;
        p->step2 = 1;
    }
}

void item_kind12_held_noop(GameObject *p)
{
}

void item_kind12_tick_use(GameObject *o)
{
    Player *p = (Player *)o->owner;

    if (!p->f7236) {
        obj_set_mode_owner(o, 4, o->slot);
        return;
    }
    switch (o->state) {
    case 0:
        item_kind12_use_init(o);
        break;
    case 1:
        item_kind12_use_stretch(o);
        break;
    }
    p->item = o;
}

void item_kind12_use_init(GameObject *o)
{
    Player *p = (Player *)o->owner;

    o->state++;
    ((char *)&o->sub)[0] = 0;
    o->slot = p->slot;
    o->timer = 0;
    item_init_hold_pose(o);
    o->attach_mtx = p->forms[p->f71f1].f580;
    fx_spawn_06((GameObject *)p);
}

void item_kind12_use_stretch(GameObject *o)
{
    Player *p = (Player *)o->owner;

    if (p->f10b) {
        return;
    }
    switch (((char *)&o->sub)[0]) {
    case 0:
        o->part[0]->scale.y += 0.06f;
        if (o->part[0]->scale.y > 1.0f) {
            o->part[0]->scale.y = 1.0f;
        }
        if (++o->timer >= 15) {
            ((char *)&o->sub)[0]++;
        }
        break;
    default:
        o->part[0]->scale.y -= 0.17999999f;
        if (o->part[0]->scale.y < 0.19999999f) {
            o->part[0]->scale.y = 0.19999999f;
        }
        break;
    }
}
