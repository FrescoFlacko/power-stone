/* @unit 0c05ba04-0c05c118 -extra=a=400 -macsave=1 */
/* Bombs (kinds 7 to 9): on the stage, dropped, thrown and the explosion. */
#define OWN_g_players
#include "game/globals.h"
#include "../include/ps1_constants.h"

#define ANG(deg) ((int)((deg)*ANGLE_TURN / DEGREES_TURN + 0.5f) & 0xffff)

typedef struct {
    char pad0[0x2C0];
    char m4[0xDC0 - 0x2C0];
} Form;

typedef struct {
    char pad0[3];
    signed char slot;
    signed char chara;
    char pad5[0x20 - 5];
    Vec3 pos;
    Rot3 rot;
    char pad38[0x300 - 0x38];
    Form forms[8];
    char pad7100[0x71F1 - 0x7100];
    signed char power_form;
    char pad71f2[0x7298 - 0x71F2];
    float body_scale;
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

/* Bomb: updates the fuse and flame parts */
void item_bomb_sync_parts(GameObject *obj)
{
    obj->part[1]->pos.y += obj->part[0]->pos.y;
    obj->part[2]->pos.y += obj->part[0]->pos.y;
}

/* Tick of the bomb items (kinds 7-9) */
void item_bomb_tick(GameObject *obj)
{
    if (game_should_end_effects()) {
        obj_destroy(obj);
        return;
    }
    if (obj->mode != ITEM_MODE_EXPLODE) {
        item_draw_marker(obj);
        obj->count_c--;
        if (obj->count_c < 0) {
            if (obj->attach_mtx != 0) {
                obj_set_mode_owner(obj, ITEM_MODE_THROWN, obj->slot);
            } else {
                obj_set_mode_owner(obj, ITEM_MODE_EXPLODE, obj->slot);
            }
        }
        if (obj->count_c == 60 || obj->count_c == 120 || obj->count_c == 180) {
            snd_play_side_se(obj->slot, SE_BOMB_BEEP);
        }
        if (obj->count_c < 60) {
            obj->part[0]->color.r = 1.0f;
            obj->part[0]->color.g = 0.0f;
            obj->part[0]->color.b = 0.0f;
        }
    }
    if (obj->step2 == 0) {
        g_item_player_flags[obj->work_b] = 1;
    }
    switch (obj->item_kind) {
    case ITEM_KIND_BOMB_B:
        item_bomb_update_fuse(obj, 1, 1, (float)obj->count_c / 300.0f);
        break;
    case ITEM_KIND_BOMB_A:
        item_bomb_update_fuse(obj, 2, 1, (float)obj->count_c / 480.0f);
        break;
    case ITEM_KIND_BIG_BOMB:
        item_bomb_update_fuse(obj, 0, 1, (float)obj->count_c / 480.0f);
        break;
    }
    switch (obj->mode) {
    case ITEM_MODE_FALLING:
        item_tick_falling(obj);
        item_bomb_sync_parts(obj);
        break;
    case ITEM_MODE_FREE:
        item_bomb_tick_free(obj);
        item_bomb_sync_parts(obj);
        break;
    case ITEM_MODE_HELD:
        item_tick_held(obj);
        item_bomb_sync_parts(obj);
        break;
    case ITEM_MODE_THROWN:
        item_bomb_tick_thrown(obj);
        item_bomb_sync_parts(obj);
        break;
    case ITEM_MODE_SPECIAL_USE:
        obj_tick_owner_projectile(obj);
        item_bomb_sync_parts(obj);
        break;
    case ITEM_MODE_EXPLODE:
        item_bomb_explode(obj);
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

/* Bomb: lying on the ground */
void item_bomb_tick_free(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        item_projectile_idle_start(obj);
        break;
    case 1:
        item_projectile_idle_float(obj);
        break;
    }
}

/* Makes it touchable again. */
static void item_projectile_idle_start(GameObject *obj)
{
    obj->state++;
    obj->visible = 1;
    obj->rot.x = 0;
    obj->rot.z = 0;
    obj->vel = k_item_projectile_vel;
    obj->acc = k_item_projectile_acc;
    obj->hit_on[0] = 1;
    obj->hit_on[2] = 0;
}

/* Floats, turns and sparkles; a bomb on the ground does not disappear. */
static void item_projectile_idle_float(GameObject *obj)
{
    obj->timer++;
    obj->part[0]->pos.y = 10.0f * math_sin_angle16(ANG(obj->timer * 6));
    obj->part[0]->rot.y += 0xB6;
    if (obj->timer % 30 == math_rand_next() % 30) {
        fx_spawn_item_sparkle(&obj->pos);
    }
    if (obj->ground_contact > 0.0f) {
        obj->vel.y = 0.0f;
    }
    math_vec3_accumulate(&obj->pos, &obj->vel);
    math_vec3_accumulate(&obj->vel, &obj->acc);
}

/* Bomb: thrown flight */
void item_bomb_tick_thrown(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        item_projectile_drop_start(obj);
        break;
    case 1:
        item_projectile_drop_fall(obj);
        break;
    case 2:
        item_projectile_drop_land(obj);
        break;
    }
}

/* Dropped: flies over the shoulder of the owner. */
static void item_projectile_drop_start(GameObject *obj)
{
    Player *owner = (Player *)obj->owner;

    obj->slot = SLOT_NONE;
    obj->state++;
    obj->visible = 1;
    obj->owner = 0;
    obj->pos = owner->pos;
    obj->pos.y += 180.0f;
    math_rand_next();
    obj->vel.x = -math_cos_angle16(HEADING_BASE - owner->rot.y) * 5.0f;
    obj->vel.y = 10.0f;
    obj->vel.z = -math_sin_angle16(HEADING_BASE - owner->rot.y) * 5.0f;
    obj->acc.x = -obj->vel.x / 180.0f;
    obj->acc.y = -2.0f;
    obj->acc.z = -obj->vel.z / 180.0f;
    obj->attach_mtx = 0;
    obj->hit_on[2] = 0;
}

/* Tumbles until it touches the ground. */
static void item_projectile_drop_fall(GameObject *obj)
{
    if (obj->ground_contact > 0.0f) {
        obj->state++;
        obj->timer = 0;
        return;
    }
    math_vec3_accumulate(&obj->pos, &obj->vel);
    math_vec3_accumulate(&obj->vel, &obj->acc);
    obj->rot.x += 0xB6;
    obj->rot.y += 0x16C;
}

/* Lies on the stage again. */
static void item_projectile_drop_land(GameObject *obj)
{
    obj_set_mode_owner(obj, ITEM_MODE_FREE, obj->slot);
}

/* Thrown at the opponent. */
void obj_tick_owner_projectile(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        item_projectile_throw_start(obj);
        break;
    case 1:
        item_projectile_throw_fly(obj);
        break;
    case 2:
        item_projectile_throw_end(obj);
        break;
    }
}

/* Leaves the hand toward the chest of the opponent; the speed depends on the thrower, and kind 9 has its own. */
static void item_projectile_throw_start(GameObject *obj)
{
    Player *owner = (Player *)obj->owner;
    float scale_or_speed;
    Vec3 from;
    Vec3 target;

    obj->slot = SLOT_NONE;
    obj->state++;
    obj->owner = 0;
    obj->hit_on[2] = 0;
    obj->attach_mtx = 0;
    scale_or_speed = owner->body_scale;
    obj->pos = owner->pos;
    obj->pos.x += math_cos_angle16(HEADING_BASE - owner->rot.y) * scale_or_speed * 100.0f;
    obj->pos.y += 180.0f * scale_or_speed;
    obj->pos.z += math_sin_angle16(HEADING_BASE - owner->rot.y) * scale_or_speed * 100.0f;
    obj->rot = owner->rot;
    if (obj->item_kind == ITEM_KIND_BIG_BOMB) {
        scale_or_speed = ((ProjOffset *)g_proj_char_offset_tbl)[owner->chara].f4;
    } else {
        scale_or_speed = ((ProjOffset *)g_proj_char_offset_tbl)[owner->chara].f0;
    }
    from = obj->pos;
    thunk_math_mat_get_translate(
        (Joint *)(g_players[1 - owner->slot].forms[g_players[1 - owner->slot].power_form].m4),
        &target);
    math_calc_velocity_to_point(&obj->vel, scale_or_speed, &from, &target, owner->rot.y);
    obj->acc = k_item_projectile_vel;
}

/* Explodes on a fighter. On anything else it falls and lies on the stage. */
static void item_projectile_throw_fly(GameObject *obj)
{
    if (obj_find_contact_player(obj)) {
        obj_set_mode_owner(obj, ITEM_MODE_EXPLODE, obj->slot);
        return;
    }
    if (hit_has_any_contact(obj)) {
        obj_set_mode_owner(obj, ITEM_MODE_FREE, obj->slot);
        return;
    }
    obj->rot.x += 0x38E;
    math_vec3_accumulate(&obj->pos, &obj->vel);
    math_vec3_accumulate(&obj->vel, &obj->acc);
}

/* Removes it. */
static void item_projectile_throw_end(GameObject *obj)
{
    obj_destroy(obj);
}

/* Bomb: explodes and spawns the blast */
void item_bomb_explode(GameObject *obj)
{
    switch (obj->item_kind) {
    case ITEM_KIND_BOMB_A:
        fx_spawn_03(&obj->pos, 2, 6, 0.29999998f);
        break;
    case ITEM_KIND_BOMB_B:
        fx_spawn_03(&obj->pos, 2, 6, 0.29999998f);
        break;
    case ITEM_KIND_BIG_BOMB:
        fx_spawn_03(&obj->pos, 2, 8, 0.5f);
        break;
    case ITEM_KIND_BOTTLE:
        fx_spawn_03(&obj->pos, 2, 10, 0.29999998f);
        break;
    }
    switch (obj->item_kind) {
    case ITEM_KIND_BOMB_B:
        cam_set_shake_ramp(10, 10);
        break;
    case ITEM_KIND_BOMB_A:
        cam_set_shake_ramp(10, 10);
        break;
    case ITEM_KIND_BIG_BOMB:
        cam_set_shake_ramp(20, 20);
        break;
    }
    obj_destroy(obj);
}
