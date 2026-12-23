/* @unit 0c05c6e0-0c05ca54 -macsave=1 -extra=a=400 */

#define OWN_g_players
#include "game/globals.h"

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
    signed char side;
    signed char kind;
    char pad5[0x20 - 5];
    Vec3 pos;
    Rot3 rot;
    char pad38[0x300 - 0x38];
    Form forms[2];
    char pad1e80[0x71f1 - 0x1e80];
    signed char f71f1;
    char pad71f2[0x7298 - 0x71f2];
    float f7298;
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

void item_kind10_update_flame(GameObject *o)
{
    mdl_slot_set_model((char *)&o->part[1]->model, g_res_kyoutsuu, 132 + (g_frame_counter & 7));
    o->part[1]->pos = o->part[0]->pos;
    o->part[1]->pos.y += 25.0f;
}

void item_kind10_tick(GameObject *o)
{
    if (game_should_end_effects(o)) {
        obj_destroy(o);
        return;
    }
    if (o->step2 == 0) {
        g_item_player_flags[o->f0d] = 1;
    }
    switch (o->mode) {
    case 16:
        item_tick_falling(o);
        item_kind10_update_flame(o);
        break;
    case 0:
        item_tick_free(o);
        item_kind10_update_flame(o);
        break;
    case 5:
        item_kind10_update_flame(o);
        item_tick_held(o);
        break;
    case 4:
        item_kind10_update_flame(o);
        item_tick_thrown(o);
        break;
    case 15:
        item_kind10_update_flame(o);
        sub_c7b2(o);
        break;
    default:
        obj_destroy(o);
        break;
    }
}

static void sub_c7b2(GameObject *o)
{
    switch (o->state) {
    case 0:
        sub_c810(o);
        break;
    case 1:
        sub_c970(o);
        break;
    case 2:
        sub_ca2a(o);
        break;
    }
}

static void sub_c810(GameObject *o)
{
    Player *owner;
    Vec3 v2;
    Vec3 v1;
    float f;
    float sc;

    owner = (Player *)o->owner;
    o->slot = 2;
    o->state++;
    o->hit_a = 0;
    o->hit_b = 9;
    o->hit_on[2] = 0;
    o->attach_mtx = 0;
    sc = owner->f7298;
    o->pos = owner->pos;
    o->pos.x += (math_cos_angle16(0x14000 - owner->rot.y) * sc) * 100.0f;
    o->pos.y += 180.0f * sc;
    o->pos.z += (math_sin_angle16(0x14000 - owner->rot.y) * sc) * 100.0f;
    o->rot = owner->rot;
    f = ((CharOff *)g_proj_char_offset_tbl)[owner->kind].f0;
    v2 = o->pos;
    thunk_math_mat_get_translate(
        (Joint *)(g_players[1 - owner->side].forms[g_players[1 - owner->side].f71f1].f2c0), &v1);
    math_calc_velocity_to_point(&o->vel, f, &v2, &v1, owner->rot.y);
    o->acc = k_item_two_part_acc;
}

static void sub_c970(GameObject *o)
{
    Vec3 tmp;
    float tbl[4][2];
    int i;

    *(OffTbl *)tbl = k_item_two_part_offsets;
    if (hit_has_any_contact(o)) {
        snd_play_side_se(o->slot, 30);
        fx_spawn_thrown_item_kind(&o->pos, 3);
        for (i = 0; i < 4; i++) {
            tmp = o->pos;
            tmp.x += tbl[i][0];
            tmp.z += tbl[i][1];
            fx_spawn_thrown_item_kind(&o->pos, 0);
        }
        o->state++;
    } else {
        o->rot.x += 910;
        o->rot.y += 1820;
        math_vec3_accumulate(&o->pos, &o->vel);
        math_vec3_accumulate(&o->vel, &o->acc);
    }
}

static void sub_ca2a(GameObject *o)
{
    obj_destroy(o);
}
