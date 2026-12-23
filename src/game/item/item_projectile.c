/* @unit 0c05ba04-0c05c118 -extra=a=400 -macsave=1 */
#define OWN_g_players
#include "game/globals.h"

#define ANG(deg) ((int)((deg)*65536.0f / 360.0f + 0.5f) & 0xffff)

typedef struct {
    char pad0[0x2C0];
    char m4[0xDC0 - 0x2C0];
} Form;

typedef struct {
    char pad0[3];
    signed char slot;
    signed char char_id;
    char pad5[0x20 - 5];
    Vec3 pos;
    Rot3 rot;
    char pad38[0x300 - 0x38];
    Form forms[8];
    char pad7100[0x71F1 - 0x7100];
    signed char f71f1;
    char pad71f2[0x7298 - 0x71F2];
    float f7298;
    char pad729c[0x72D0 - 0x729C];
} Player;

typedef struct {
    float f0;
    float f4;
    char pad8[16];
} ProjOffset;

extern Player g_players[2];

extern int game_should_end_effects(void);
extern void obj_destroy(GameObject *);
extern void item_draw_marker(GameObject *);
extern void obj_set_mode_owner(GameObject *, int, int);
extern void snd_play_side_se(int, int);
extern void item_bomb_update_fuse(GameObject *, signed char, signed char, float);
extern void item_tick_falling(GameObject *);
extern void item_tick_held(GameObject *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern int math_rand_next(void);
extern void fx_spawn_item_sparkle(Vec3 *);
extern void math_vec3_accumulate(Vec3 *, Vec3 *);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern void math_calc_velocity_to_point(Vec3 *, float, Vec3 *, Vec3 *, int);
extern int obj_find_contact_player(GameObject *);
extern signed char hit_has_any_contact(GameObject *);
extern void fx_spawn_03(Vec3 *, signed char, int, float);
extern void cam_set_shake_ramp(int, int);

void item_bomb_tick_free(GameObject *p);
void item_bomb_tick_thrown(GameObject *p);
void obj_tick_owner_projectile(GameObject *p);
void item_bomb_explode(GameObject *p);
static void item_projectile_idle_start(GameObject *p);
static void item_projectile_idle_float(GameObject *p);
static void item_projectile_drop_start(GameObject *p);
static void item_projectile_drop_fall(GameObject *p);
static void item_projectile_drop_land(GameObject *p);
static void item_projectile_throw_start(GameObject *p);
static void item_projectile_throw_fly(GameObject *p);
static void item_projectile_throw_end(GameObject *p);

void item_bomb_sync_parts(GameObject *p)
{
    p->part[1]->pos.y += p->part[0]->pos.y;
    p->part[2]->pos.y += p->part[0]->pos.y;
}

void item_bomb_tick(GameObject *p)
{
    if (game_should_end_effects()) {
        obj_destroy(p);
        return;
    }
    if (p->mode != 17) {
        item_draw_marker(p);
        p->count_c--;
        if (p->count_c < 0) {
            if (p->attach_mtx != 0) {
                obj_set_mode_owner(p, 4, p->slot);
            } else {
                obj_set_mode_owner(p, 17, p->slot);
            }
        }
        if (p->count_c == 60 || p->count_c == 120 || p->count_c == 180) {
            snd_play_side_se(p->slot, 46);
        }
        if (p->count_c < 60) {
            p->part[0]->color.r = 1.0f;
            p->part[0]->color.g = 0.0f;
            p->part[0]->color.b = 0.0f;
        }
    }
    if (p->step2 == 0) {
        g_item_player_flags[p->f0d] = 1;
    }
    switch (p->item_kind) {
    case 8:
        item_bomb_update_fuse(p, 1, 1, (float)p->count_c / 300.0f);
        break;
    case 7:
        item_bomb_update_fuse(p, 2, 1, (float)p->count_c / 480.0f);
        break;
    case 9:
        item_bomb_update_fuse(p, 0, 1, (float)p->count_c / 480.0f);
        break;
    }
    switch (p->mode) {
    case 16:
        item_tick_falling(p);
        item_bomb_sync_parts(p);
        break;
    case 0:
        item_bomb_tick_free(p);
        item_bomb_sync_parts(p);
        break;
    case 5:
        item_tick_held(p);
        item_bomb_sync_parts(p);
        break;
    case 4:
        item_bomb_tick_thrown(p);
        item_bomb_sync_parts(p);
        break;
    case 15:
        obj_tick_owner_projectile(p);
        item_bomb_sync_parts(p);
        break;
    case 17:
        item_bomb_explode(p);
        break;
    default:
        obj_destroy(p);
        break;
    }
}

void item_bomb_tick_free(GameObject *p)
{
    switch (p->state) {
    case 0:
        item_projectile_idle_start(p);
        break;
    case 1:
        item_projectile_idle_float(p);
        break;
    }
}

static void item_projectile_idle_start(GameObject *p)
{
    p->state++;
    p->visible = 1;
    p->rot.x = 0;
    p->rot.z = 0;
    p->vel = k_item_projectile_vel;
    p->acc = k_item_projectile_acc;
    p->hit_on[0] = 1;
    p->hit_on[2] = 0;
}

static void item_projectile_idle_float(GameObject *p)
{
    p->timer++;
    p->part[0]->pos.y = 10.0f * math_sin_angle16(ANG(p->timer * 6));
    p->part[0]->rot.y += 0xB6;
    if (p->timer % 30 == math_rand_next() % 30) {
        fx_spawn_item_sparkle(&p->pos);
    }
    if (p->ground_contact > 0.0f) {
        p->vel.y = 0.0f;
    }
    math_vec3_accumulate(&p->pos, &p->vel);
    math_vec3_accumulate(&p->vel, &p->acc);
}

void item_bomb_tick_thrown(GameObject *p)
{
    switch (p->state) {
    case 0:
        item_projectile_drop_start(p);
        break;
    case 1:
        item_projectile_drop_fall(p);
        break;
    case 2:
        item_projectile_drop_land(p);
        break;
    }
}

static void item_projectile_drop_start(GameObject *p)
{
    Player *owner = (Player *)p->owner;

    p->slot = 2;
    p->state++;
    p->visible = 1;
    p->owner = 0;
    p->pos = owner->pos;
    p->pos.y += 180.0f;
    math_rand_next();
    p->vel.x = -math_cos_angle16(0x14000 - owner->rot.y) * 5.0f;
    p->vel.y = 10.0f;
    p->vel.z = -math_sin_angle16(0x14000 - owner->rot.y) * 5.0f;
    p->acc.x = -p->vel.x / 180.0f;
    p->acc.y = -2.0f;
    p->acc.z = -p->vel.z / 180.0f;
    p->attach_mtx = 0;
    p->hit_on[2] = 0;
}

static void item_projectile_drop_fall(GameObject *p)
{
    if (p->ground_contact > 0.0f) {
        p->state++;
        p->timer = 0;
        return;
    }
    math_vec3_accumulate(&p->pos, &p->vel);
    math_vec3_accumulate(&p->vel, &p->acc);
    p->rot.x += 0xB6;
    p->rot.y += 0x16C;
}

static void item_projectile_drop_land(GameObject *p)
{
    obj_set_mode_owner(p, 0, p->slot);
}

void obj_tick_owner_projectile(GameObject *p)
{
    switch (p->state) {
    case 0:
        item_projectile_throw_start(p);
        break;
    case 1:
        item_projectile_throw_fly(p);
        break;
    case 2:
        item_projectile_throw_end(p);
        break;
    }
}

static void item_projectile_throw_start(GameObject *p)
{
    Player *owner = (Player *)p->owner;
    float s;
    Vec3 v1;
    Vec3 v2;

    p->slot = 2;
    p->state++;
    p->owner = 0;
    p->hit_on[2] = 0;
    p->attach_mtx = 0;
    s = owner->f7298;
    p->pos = owner->pos;
    p->pos.x += math_cos_angle16(0x14000 - owner->rot.y) * s * 100.0f;
    p->pos.y += 180.0f * s;
    p->pos.z += math_sin_angle16(0x14000 - owner->rot.y) * s * 100.0f;
    p->rot = owner->rot;
    if (p->item_kind == 9) {
        s = ((ProjOffset *)g_proj_char_offset_tbl)[owner->char_id].f4;
    } else {
        s = ((ProjOffset *)g_proj_char_offset_tbl)[owner->char_id].f0;
    }
    v1 = p->pos;
    thunk_math_mat_get_translate(
        (Joint *)(g_players[1 - owner->slot].forms[g_players[1 - owner->slot].f71f1].m4), &v2);
    math_calc_velocity_to_point(&p->vel, s, &v1, &v2, owner->rot.y);
    p->acc = k_item_projectile_vel;
}

static void item_projectile_throw_fly(GameObject *p)
{
    if (obj_find_contact_player(p)) {
        obj_set_mode_owner(p, 17, p->slot);
        return;
    }
    if (hit_has_any_contact(p)) {
        obj_set_mode_owner(p, 0, p->slot);
        return;
    }
    p->rot.x += 0x38E;
    math_vec3_accumulate(&p->pos, &p->vel);
    math_vec3_accumulate(&p->vel, &p->acc);
}

static void item_projectile_throw_end(GameObject *p)
{
    obj_destroy(p);
}

void item_bomb_explode(GameObject *p)
{
    switch (p->item_kind) {
    case 7:
        fx_spawn_03(&p->pos, 2, 6, 0.29999998f);
        break;
    case 8:
        fx_spawn_03(&p->pos, 2, 6, 0.29999998f);
        break;
    case 9:
        fx_spawn_03(&p->pos, 2, 8, 0.5f);
        break;
    case 10:
        fx_spawn_03(&p->pos, 2, 10, 0.29999998f);
        break;
    }
    switch (p->item_kind) {
    case 8:
        cam_set_shake_ramp(10, 10);
        break;
    case 7:
        cam_set_shake_ramp(10, 10);
        break;
    case 9:
        cam_set_shake_ramp(20, 20);
        break;
    }
    obj_destroy(p);
}
