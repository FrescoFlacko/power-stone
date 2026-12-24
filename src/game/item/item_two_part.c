/* @unit 0c05c6e0-0c05ca54 -macsave=1 -extra=a=400 */
/* Items: kind 10, a burning bottle. Its second part is the flame. */

#define OWN_g_players
#include "game/globals.h"
#include "../include/ps1_constants.h"

typedef struct {
    float x, z;
} Vec2View;

typedef struct {
    Vec2View v[4];
} OffTbl;

typedef struct {
    float f0;
    char pad4[24 - 4];
} CharOff;

typedef struct {
    char pad0[0x2c0];
    char f2c0[0xdc0 - 0x2c0];
} Form;

typedef struct {
    char pad0[3];
    signed char slot;
    signed char chara;
    char pad5[0x20 - 5];
    Vec3 pos;
    Rot3 rot;
    char pad38[0x300 - 0x38];
    Form forms[2];
    char pad1e80[0x71f1 - 0x1e80];
    signed char power_form;
    char pad71f2[0x7298 - 0x71f2];
    float body_scale;
    char pad729c[0x72d0 - 0x729c];
} Player;

extern Player g_players[2];
extern OffTbl k_item_two_part_offsets;

extern void mdl_slot_set_model(void *, void *, unsigned char);
extern int game_should_end_effects(GameObject *);
extern void obj_destroy(GameObject *);
extern void item_tick_falling(GameObject *);
extern void item_tick_free(GameObject *);
extern void item_tick_held(GameObject *);
extern void item_tick_thrown(GameObject *);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern void math_calc_velocity_to_point(Vec3 *, float, Vec3 *, Vec3 *, int);
extern signed char hit_has_any_contact(GameObject *);
extern void snd_play_side_se(int, int);
extern void fx_spawn_thrown_item_kind(Vec3 *, int);
extern void math_vec3_accumulate(Vec3 *, Vec3 *);

static void sub_c7b2(GameObject *o);
static void sub_c810(GameObject *o);
static void sub_c970(GameObject *o);
static void sub_ca2a(GameObject *o);

/* Item kind 10: updates the flame part */
void item_kind10_update_flame(GameObject *obj)
{
    mdl_slot_set_model((char *)&obj->part[1]->model, g_res_kyoutsuu, 132 + (g_frame_counter & 7));
    obj->part[1]->pos = obj->part[0]->pos;
    obj->part[1]->pos.y += 25.0f;
}

/* Tick of item kind 10 */
void item_kind10_tick(GameObject *obj)
{
    if (game_should_end_effects(obj)) {
        obj_destroy(obj);
        return;
    }
    if (obj->step2 == 0) {
        g_item_player_flags[obj->work_b] = 1;
    }
    switch (obj->mode) {
    case ITEM_MODE_FALLING:
        item_tick_falling(obj);
        item_kind10_update_flame(obj);
        break;
    case ITEM_MODE_FREE:
        item_tick_free(obj);
        item_kind10_update_flame(obj);
        break;
    case ITEM_MODE_HELD:
        item_kind10_update_flame(obj);
        item_tick_held(obj);
        break;
    case ITEM_MODE_THROWN:
        item_kind10_update_flame(obj);
        item_tick_thrown(obj);
        break;
    case ITEM_MODE_SPECIAL_USE:
        item_kind10_update_flame(obj);
        sub_c7b2(obj);
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

/* Item kind 10, thrown: dispatcher. */
static void sub_c7b2(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        sub_c810(obj);
        break;
    case 1:
        sub_c970(obj);
        break;
    case 2:
        sub_ca2a(obj);
        break;
    }
}

/* Item kind 10: leaves the hand toward the opponent. */
static void sub_c810(GameObject *obj)
{
    Player *owner;
    Vec3 from;
    Vec3 target;
    float speed;
    float body_scale;

    owner = (Player *)obj->owner;
    obj->slot = SLOT_NONE;
    obj->state++;
    obj->hit_a = 0;
    obj->hit_b = 9;
    obj->hit_on[2] = 0;
    obj->attach_mtx = 0;
    body_scale = owner->body_scale;
    obj->pos = owner->pos;
    obj->pos.x += (math_cos_angle16(HEADING_BASE - owner->rot.y) * body_scale) * 100.0f;
    obj->pos.y += 180.0f * body_scale;
    obj->pos.z += (math_sin_angle16(HEADING_BASE - owner->rot.y) * body_scale) * 100.0f;
    obj->rot = owner->rot;
    speed = ((CharOff *)g_proj_char_offset_tbl)[owner->chara].f0;
    from = obj->pos;
    thunk_math_mat_get_translate(
        (Joint *)(g_players[1 - owner->slot].forms[g_players[1 - owner->slot].power_form].f2c0),
        &target);
    math_calc_velocity_to_point(&obj->vel, speed, &from, &target, owner->rot.y);
    obj->acc = k_item_two_part_acc;
}

/* Item kind 10: flies until it touches something, then leaves one large fire and four small ones. */
static void sub_c970(GameObject *obj)
{
    Vec3 pos;
    float offsets[4][2];
    int i;

    *(OffTbl *)offsets = k_item_two_part_offsets;
    if (hit_has_any_contact(obj)) {
        snd_play_side_se(obj->slot, 30);
        fx_spawn_thrown_item_kind(&obj->pos, 3);
        for (i = 0; i < 4; i++) {
            pos = obj->pos;
            pos.x += offsets[i][0];
            pos.z += offsets[i][1];
            fx_spawn_thrown_item_kind(&obj->pos, 0);
        }
        obj->state++;
    } else {
        obj->rot.x += ANGLE_5;
        obj->rot.y += ANGLE_10;
        math_vec3_accumulate(&obj->pos, &obj->vel);
        math_vec3_accumulate(&obj->vel, &obj->acc);
    }
}

/* Item kind 10: is gone. */
static void sub_ca2a(GameObject *obj)
{
    obj_destroy(obj);
}
