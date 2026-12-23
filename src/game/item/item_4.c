/* @unit 0c05ad7c-0c05b6dc -macsave=1 -extra=a=400 */
#include "game/globals.h"

typedef struct {
    char p0[0x580];
    char f580;
    char p581[3520 - 0x581];
} PlForm;
typedef struct {
    char p0000[3];
    signed char id; /* 0x0003 */
    char p0004[0x20 - 4];
    Vec3 pos; /* 0x0020 */
    Rot3 rot; /* 0x002C */
    char p0038[0x300 - 0x38];
    PlForm forms[2]; /* 0x0300 */
    char p1e80[0x71CC - 0x300 - 2 * 3520];
    GameObject *item; /* 0x71CC */
    char p71d0[0x71F1 - 0x71D0];
    signed char form; /* 0x71F1 */
    char p71f2[0x7236 - 0x71F2];
    signed char holding; /* 0x7236 */
    char p7237[0x7298 - 0x7237];
    float size; /* 0x7298 */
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

void item_tick_by_mode(GameObject *o)
{
    if (game_should_end_effects()) {
        obj_destroy(o);
        return;
    }
    if (o->mode == 5 || o->mode == 14) {
        item_draw_marker(o);
    }
    if (o->item_kind == 14 && o->mode != 14) {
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
        item_tick_free(o);
        break;
    case 4:
        item_tick_thrown(o);
        break;
    case 5:
        item_tick_held(o);
        break;
    case 14:
        item_tick_mode15_action(o);
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void item_tick_falling(GameObject *o)
{
    switch (o->state) {
    case 0:
        item_falling_init(o);
        break;
    case 1:
        item_falling_update(o);
        break;
    }
}

static void item_falling_init(GameObject *o)
{
    o->state++;
    o->vel = k_item_falling_vel;
    o->acc = k_item_falling_acc;
}

static void item_falling_update(GameObject *o)
{
    if (++o->timer > 5 && o->ground_contact > 0.0f) {
        obj_set_mode_owner(o, 0, o->slot);
        return;
    }
    math_vec3_accumulate(&o->pos, &o->vel);
    math_vec3_accumulate(&o->vel, &o->acc);
}

void item_tick_free(GameObject *o)
{
    switch (o->state) {
    case 0:
        item_free_init(o);
        break;
    case 1:
        item_free_update(o);
        break;
    }
}

void item_free_init(GameObject *o)
{
    o->state++;
    o->count_a = 0;
    o->rot.x = 0;
    o->rot.z = 0;
    o->vel = k_item_free_vel;
    o->acc = k_item_free_acc;
    o->hit_on[0] = 1;
    o->hit_on[2] = 0;
}

void item_free_update(GameObject *o)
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
        if (++o->count_a >= 240) {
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

void item_tick_held(GameObject *o)
{
    Pl *p = (Pl *)o->owner;

    if (!p->holding) {
        obj_set_mode_owner(o, 4, o->slot);
        return;
    }
    switch (o->state) {
    case 0:
        item_attach_to_hand(o);
        break;
    case 1:
        item_held_noop(o);
        break;
    }
    p->item = o;
}

void item_attach_to_hand(GameObject *o)
{
    Pl *p = (Pl *)o->owner;

    o->state++;
    o->slot = o->owner->slot;
    o->visible = 1;
    o->hit_on[0] = 1;
    o->hit_on[2] = 1;
    item_init_hold_pose(o);
    o->part[0]->pos = k_item_free_vel;
    o->part[0]->rot = k_item_attach_to_hand_rot;
    if (o->item_kind == 14) {
        snd_play_side_se(o->slot, 53);
    }
    if (o->item_kind == 2) {
        o->part[0]->flags = 15;
    }
    o->attach_mtx = &p->forms[p->form].f580;
    if (!o->step2) {
        g_item_state.f315 = o->f0d;
        g_item_state.f316 = 1;
        o->step2 = 1;
    }
}

void item_held_noop(GameObject *o)
{
}

void item_tick_mode15_action(GameObject *o)
{
    Pl *p = (Pl *)o->owner;

    if (!p->holding) {
        obj_set_mode_owner(o, 4, o->slot);
        return;
    }
    switch (o->state) {
    case 0:
        obj_launch_owner_projectile(o);
        break;
    case 1:
        item_tick_mode15_emit(o);
        break;
    }
    p->item = o;
}

void obj_launch_owner_projectile(GameObject *o)
{
    Pl *p = (Pl *)o->owner;
    Vec3 pos;
    float r;

    o->state++;
    o->timer = 0;
    if (--o->count_c < 0) {
        o->count_c = 0;
    }
    r = p->size;
    pos = p->pos;
    switch (o->item_kind) {
    case 2:
        pos.x += math_cos_angle16(-p->rot.y + 0x14000) * r * 100.0f;
        pos.y += r * 160.0f;
        pos.z += math_sin_angle16(-p->rot.y + 0x14000) * r * 100.0f;
        fx_spawn_01(&pos, p->rot.y, p->id);
        snd_play_side_se(o->slot, 26);
        break;
    case 0:
        pos.x += math_cos_angle16(-p->rot.y + 0x14000) * r * 100.0f;
        pos.y += r * 160.0f;
        pos.z += math_sin_angle16(-p->rot.y + 0x14000) * r * 100.0f;
        fx_spawn_02(&pos, p->rot.y, p->id);
        snd_play_side_se(o->slot, 27);
        break;
    case 14:
        o->part[1]->active = 1;
        o->part[1]->rot.z = math_rand_next() % 0x10000;
        o->part[1]->scale.x = 0.0f;
        o->part[1]->scale.y = 0.0f;
        o->part[1]->scale.z = 0.0f;
        o->part[1]->color.r = 1.0f;
        o->part[1]->color.g = 1.0f;
        o->part[1]->color.b = 1.0f;
        pos.x += math_cos_angle16(-p->rot.y + 0x14000) * r * 100.0f;
        pos.y += r * 160.0f;
        pos.z += math_sin_angle16(-p->rot.y + 0x14000) * r * 100.0f;
        fx_spawn_05(&pos, p->rot.y, p->id);
        snd_play_side_se(o->slot, 52);
        break;
    }
}

void item_tick_mode15_emit(GameObject *o)
{
    Pl *p = (Pl *)o->owner;
    Vec3 pos;
    float r;

    if (o->item_kind == 14) {
        o->timer++;
        if (o->timer == 5 || o->timer == 10 || o->timer == 15 || o->timer == 20) {
            r = p->size;
            pos = p->pos;
            pos.x += math_cos_angle16(-p->rot.y + 0x14000) * r * 100.0f;
            pos.y += r * 160.0f;
            pos.z += math_sin_angle16(-p->rot.y + 0x14000) * r * 100.0f;
            fx_spawn_05(&pos, p->rot.y, p->id);
        }
        if (o->part[1]->color.r > 0.0f) {
            o->part[1]->scale.x += 0.049999997f;
            o->part[1]->scale.y += 0.049999997f;
            o->part[1]->scale.z += 0.049999997f;
            o->part[1]->color.r -= 0.049999997f;
            o->part[1]->color.g -= 0.049999997f;
            o->part[1]->color.b -= 0.049999997f;
            return;
        } else {
            o->part[1]->active = 0;
        }
    }
}

void item_tick_thrown(GameObject *o)
{
    if (o->item_kind == 14) {
        snd_play_side_se(o->slot, 53);
    }
    switch (o->state) {
    case 0:
        item_thrown_launch(o);
        break;
    case 1:
        item_thrown_fly(o);
        break;
    case 2:
        item_thrown_blink_out(o);
        break;
    }
}

void item_thrown_launch(GameObject *o)
{
    GameObject *owner = o->owner;

    o->slot = 2;
    o->state++;
    o->pos = owner->pos;
    o->pos.y += 180.0f;
    o->vel.x = -(math_cos_angle16(-owner->rot.y + 0x14000) * 5.0f);
    o->vel.y = 10.0f;
    o->vel.z = -(math_sin_angle16(-owner->rot.y + 0x14000) * 5.0f);
    o->acc.x = -o->vel.x / 180.0f;
    o->acc.y = -2.0f;
    o->acc.z = -o->vel.z / 180.0f;
    o->attach_mtx = 0;
    o->hit_on[2] = 0;
}

void item_thrown_fly(GameObject *o)
{
    if (o->ground_contact > 0.0f) {
        o->state++;
        o->timer = 0;
        return;
    }
    math_vec3_accumulate(&o->pos, &o->vel);
    math_vec3_accumulate(&o->vel, &o->acc);
    o->part[0]->rot.x += 0xB6;
    o->part[0]->rot.y += 0x16C;
}

void item_thrown_blink_out(GameObject *o)
{
    o->visible = o->timer % 2;
    if (++o->timer > 30) {
        obj_destroy(o);
    }
}
