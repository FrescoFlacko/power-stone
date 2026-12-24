/* @unit 0c09c974-0c09d544 -extra=a=400 */
/* Player contact helpers: linked-object placement, contact slot lookups, item pickup and step probes. */

#define OWN_hit_find_contact_direction
#define OWN_hit_find_interactable_contact
#define OWN_hit_probe_step_by_velocity
#define OWN_obj_place_linked_ahead
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct Obj Obj;
typedef struct {
    Vec3 a, b;
} Box;

struct Obj {
    signed char active;
    signed char visible;
    signed char cls; /* 02 */
    signed char slot; /* 03 */
    signed char kind; /* 04 character of a fighter, kind of an object */
    signed char f5[3];
    signed char state; /* 08 */
    signed char sub;
    signed char fa[2];
    signed char live; /* 0c */
    signed char f0d;
    signed char bit; /* 0e */
    signed char ff[13];
    Obj *opponent; /* 1c */
    float x, y, z; /* 20 */
    int ax, ay, az; /* 2c */
    float vx, vy, vz; /* 38 */
    int f44[143];
    void *contact_vol[5]; /* 280 */
    Obj *contacts[5]; /* 294 */
    signed char ncontacts; /* 2a8 */
    signed char contact_shape[5]; /* 2a9 */
    signed char wall_type[10]; /* 2ae */
    signed char wall_shape[8]; /* 2b8 */
    void *wall_geo[6]; /* 2c0 */
    signed char nwalls; /* 2d8 */
    signed char special_flag; /* 2d9 */
    signed char f2da[50];
    signed char item; /* 30c */
    signed char taken; /* 30d */
    signed char f30e[2];
    signed char touched[2]; /* 310 */
    signed char f312[0x71BA - 0x312];
    signed char state_id; /* 71ba */
    signed char f71bb[0x71D4 - 0x71BB];
    short hp; /* 71d4 */
    short hp_ref; /* 71d6 */
    short hp_display; /* 71d8 */
    signed char f71da[0x71ED - 0x71DA];
    signed char cpu_controlled;
    signed char f71ee[3];
    signed char power_form;
    signed char model_form;
    signed char power_active;
    short power_gauge;
    signed char f71f6[0x7230 - 0x71F6];
    signed char stones; /* 7230 */
    signed char stone_bits; /* 7231 */
};


extern char hit_test_part_vs_slot(int a, char kind, float *s, void *geo, Obj *o);
extern char hit_dispatch_shape_pair(int a, char kind, float *s, void *geo);
extern float hit_get_volume_top(char kind, void *geo);

/* Places the opponent `dist` in front of a fighter, looking at it (side 0) or away from it (1). */
void obj_place_linked_ahead(Obj *obj, char side, float dist)
{
    if (side == 0) {
        obj->opponent->x = obj->x + dist * math_cos_angle16(-obj->ay + HEADING_BASE);
        obj->opponent->z = obj->z + dist * math_sin_angle16(-obj->ay + HEADING_BASE);
        obj->opponent->y = obj->y;
        obj->opponent->ay = (unsigned short)(obj->ay + ANGLE_180);
    } else {
        obj->opponent->x = obj->x + dist * math_cos_angle16(-obj->ay + HEADING_BASE);
        obj->opponent->z = obj->z + dist * math_sin_angle16(-obj->ay + HEADING_BASE);
        obj->opponent->y = obj->y;
        obj->opponent->ay = obj->ay;
    }
}

/* First touched stage object that passes rule `mode` (obj_can_interact). Returns its place in the contact list +
   1, 0 for none, like the next functions. */
char hit_find_interactable_contact(Obj *obj, char mode)
{
    signed char i;

    for (i = 0; i < obj->ncontacts; i++) {
        if (obj->contacts[i] && obj->contacts[i]->cls == OBJ_CLASS_STAGE) {
            if (obj_can_interact((GameObject *)obj->contacts[i], mode, obj->slot))
                return i + 1;
        }
    }
    return 0;
}

/* Finds a touched class 2 or 3 object of a type */
char hit_find_contact_obj_of_type(Obj *obj, char type)
{
    signed char i;

    for (i = 0; i < obj->ncontacts; i++) {
        if (obj->contacts[i] &&
            (obj->contacts[i]->cls == OBJ_CLASS_STAGE || obj->contacts[i]->cls == OBJ_CLASS_SHOT)) {
            if (obj->contacts[i]->kind == type)
                return i + 1;
        }
    }
    return 0;
}

/* First touched stage volume of type `kind`. */
char hit_find_wall_entry_by_kind(Obj *obj, char kind)
{
    signed char i;

    for (i = 0; i < obj->nwalls; i++) {
        if (obj->wall_type[i] == kind)
            return i + 1;
    }
    return 0;
}

/* Picks up what the fighter touches. Returns 1 for a power stone, which the opponent must not have touched first
   and which only counts in the normal form. The pickups 15 to 17 act at once: health, power stone and so on. */
int pl_check_item_pickup(Obj *fighter)
{
    signed char contact;
    signed char k;
    Obj *item;
    int gain;

    if (game_is_battle_active() == 0)
        return 0;
    if (fighter->kind != 10 && !fighter->power_form && !fighter->power_active &&
        !fighter->power_gauge && fighter->state_id != PL_STATE_POWER_CHANGE &&
        fighter->stones < 3) {
        if ((contact = hit_find_contact_obj_of_type(fighter, 5)) != 0)
            if (fighter->contacts[contact - 1]->live)
                if (!fighter->contacts[contact - 1]->touched[1 - fighter->slot]) {
                    fighter->contacts[contact - 1]->state++;
                    fighter->contacts[contact - 1]->sub = 0;
                    fighter->contacts[contact - 1]->touched[fighter->slot] = 1;
                    fighter->stones++;
                    fighter->stone_bits |= 1 << fighter->contacts[contact - 1]->bit;
                    if (fighter->stones < 3)
                        snd_play_se_indexed(fighter->slot == 0 ? 22 : 44);
                    if (game_is_battle_active() && fighter->cpu_controlled == 0)
                        g_pl_item_pickup_counts[fighter->kind]++;
                    return 1;
                }
    }
    if ((contact = hit_find_contact_obj_of_type(fighter, 6)) != 0) {
        item = fighter->contacts[contact - 1];
        if (item && item->taken == 0) {
            if ((k = item->item) == 15 || k == 16 || k == 17) {
                switch (item->item) {
                case ITEM_KIND_PICKUP_A:
                    gain = 95;
                    item_spawn_pickup_popup((GameObject *)fighter, 1);
                    break;
                case ITEM_KIND_PICKUP_B:
                    gain = 47;
                    item_spawn_pickup_popup((GameObject *)fighter, 1);
                    break;
                case ITEM_KIND_PICKUP_C:
                    gain = 23;
                    item_spawn_pickup_popup((GameObject *)fighter, 1);
                    break;
                }
                fighter->hp += gain;
                if (fighter->hp > PL_HP_FULL)
                    fighter->hp = PL_HP_FULL;
                if (fighter->hp > fighter->hp_ref)
                    fighter->hp_ref = fighter->hp;
                if (fighter->hp > fighter->hp_display)
                    fighter->hp_display = fighter->hp;
                snd_play_side_se(fighter->slot, SE_HEAL);
                obj_set_mode_owner((GameObject *)item, ITEM_MODE_CONSUMED, fighter->slot);
            }
        }
    }
    return 0;
}

/* Side on which the fighter touches a wall or a solid stage object, 0 for none. */
char hit_find_contact_direction(Obj *obj)
{
    float shape[6];
    int i;
    signed char side;

    hit_build_part_shape((Fighter *)obj, &shape[0]);
    for (i = 0; i < obj->ncontacts; i++) {
        if (obj->contacts[i]->cls == OBJ_CLASS_STAGE)
            if (obj->contact_shape[i] == 2)
                if (obj->contacts[i]->taken == 0)
                    if (obj->contacts[i]->special_flag != PUSH_OFF) {
                        if ((side = hit_test_part_vs_slot(1, obj->contact_shape[i], &shape[0],
                                                          obj->contact_vol[i], obj->contacts[i])) >=
                            4)
                            return side;
                    }
    }
    for (i = 0; i < obj->nwalls; i++) {
        if ((side = hit_dispatch_shape_pair(1, obj->wall_shape[i], &shape[0], obj->wall_geo[i])) >=
            4)
            return side;
    }
    return 0;
}

/* Finds the class 2 object of type 1 below a fighter */
char hit_find_floor_obj_type1(Obj *obj)
{
    float shape[6];
    int i;

    hit_build_part_shape((Fighter *)obj, &shape[0]);
    for (i = 0; i < obj->ncontacts; i++) {
        if (obj->contacts[i]->cls == OBJ_CLASS_STAGE && obj->contacts[i]->kind == OBJ_KIND_CARRY &&
            obj->contacts[i]->special_flag != PUSH_OFF) {
            if (hit_test_part_vs_slot(1, obj->contact_shape[i], &shape[0], obj->contact_vol[i],
                                      obj->contacts[i]) == 2)
                return i + 1;
        }
    }
    return 0;
}

/* Tests for a wall or object on the knock-back side */
int hit_is_blocked_behind(Obj *obj)
{
    float shape[6];
    int i;
    signed char want;

    hit_build_part_shape((Fighter *)obj, (float *)&shape);
    want = (unsigned short)(obj->ay + 0xA000) / ANGLE_90 + 4;
    for (i = 0; i < obj->nwalls; i++) {
        if (hit_dispatch_shape_pair(1, obj->wall_shape[i], (float *)&shape, obj->wall_geo[i]) ==
            want)
            return 1;
    }
    for (i = 0; i < obj->ncontacts; i++) {
        if (obj->contacts[i]->cls == OBJ_CLASS_STAGE &&
            obj->contacts[i]->special_flag != PUSH_OFF) {
            if (hit_test_part_vs_slot(1, obj->contact_shape[i], (float *)&shape,
                                      obj->contact_vol[i], obj->contacts[i]) == want)
                return 1;
        }
    }
    return 0;
}

/* Tests for a step in front of the fighter, on the stage and on objects. `out` is its height above the feet.
   Returns 0 for none, 1 when it is higher than `limit`, 2 when it can be climbed. The next three do the same in
   other ways. */
int hit_probe_step_two_lists(Obj *obj, float limit, float *out)
{
    float shape[6];
    int i;
    signed char want;
    signed char side;

    hit_build_part_shape((Fighter *)obj, &shape[0]);
    want = (unsigned short)(obj->ay + ANGLE_45) / ANGLE_90 + 4;
    for (i = 0; i < obj->nwalls; i++) {
        side = hit_dispatch_shape_pair(1, obj->wall_shape[i], &shape[0], obj->wall_geo[i]);
        if (side == want || side == 8) {
            *out = hit_get_volume_top(obj->wall_shape[i], obj->wall_geo[i]) - obj->y;
            if (*out > limit)
                return 1;
            else
                return 2;
        }
    }
    for (i = 0; i < obj->ncontacts; i++) {
        if (obj->contacts[i]->cls == OBJ_CLASS_STAGE &&
            obj->contacts[i]->special_flag != PUSH_OFF) {
            if (hit_test_part_vs_slot(1, obj->contact_shape[i], &shape[0], obj->contact_vol[i],
                                      obj->contacts[i]) == want) {
                *out = hit_get_body_top_or_bottom((Fighter *)obj->contacts[i], 0) - obj->y;
                if (*out > limit)
                    return 1;
                else
                    return 2;
            }
        }
    }
    return 0;
}

/* Step in the direction of the movement; takes the highest one. Objects that are disabled count as too high. */
int hit_probe_step_by_velocity(Obj *obj, float limit, float *out)
{
    float shape[6];
    float best = 0.0f;
    float base;
    int angle;
    int i;
    signed char want;
    signed char side;

    hit_build_part_shape((Fighter *)obj, (float *)&shape);
    if (!obj->vx)
        obj->vx = 0.00001f;
    angle = math_atan_angle16(-obj->vz / obj->vx);
    if (obj->vx < 0.0f)
        angle += ANGLE_180;
    angle = (unsigned short)(angle + ANGLE_90);
    want = (unsigned short)(angle + ANGLE_45) / ANGLE_90 + 4;
    base = shape[1] - shape[4];
    for (i = 0; i < obj->nwalls; i++) {
        side = hit_dispatch_shape_pair(1, obj->wall_shape[i], (float *)&shape, obj->wall_geo[i]);
        if (side == want || side == 8) {
            *out = hit_get_volume_top(obj->wall_shape[i], obj->wall_geo[i]) - base;
            if (*out > best)
                best = *out;
        }
    }
    for (i = 0; i < obj->ncontacts; i++) {
        if (obj->contacts[i]->cls == OBJ_CLASS_STAGE &&
            obj->contacts[i]->special_flag != PUSH_OFF) {
            if (obj_can_interact((GameObject *)obj->contacts[i], INTERACT_ENABLED, obj->slot) == 0)
                return 1;
            else if (hit_test_part_vs_slot(1, obj->contact_shape[i], (float *)&shape,
                                           obj->contact_vol[i], obj->contacts[i]) == want) {
                *out = hit_get_body_top_or_bottom((Fighter *)obj->contacts[i], 0) - obj->y;
                if (*out > best)
                    best = *out;
            }
        }
    }
    if (best) {
        if (best > limit)
            return 1;
        return 2;
    }
    return 0;
}

/* Step in front, on the stage only. */
int hit_probe_step_list(Obj *obj, float limit, float *out)
{
    float shape[6];
    int i;
    signed char want;
    signed char side;

    hit_build_part_shape((Fighter *)obj, &shape[0]);
    want = (unsigned short)(obj->ay + ANGLE_45) / ANGLE_90 + 4;
    for (i = 0; i < obj->nwalls; i++) {
        side = hit_dispatch_shape_pair(1, obj->wall_shape[i], &shape[0], obj->wall_geo[i]);
        if (side == want || side == 8) {
            *out = hit_get_volume_top(obj->wall_shape[i], obj->wall_geo[i]) - obj->y;
            if (*out > limit)
                return 1;
            else
                return 2;
        }
    }
    return 0;
}

/* Step in front, first one found; objects only when they are solid. */
int hit_probe_step_first(Obj *obj, float limit, float *out)
{
    float shape[6];
    int i;
    signed char want;
    signed char side;

    hit_build_part_shape((Fighter *)obj, &shape[0]);
    want = (unsigned short)(obj->ay + ANGLE_45) / ANGLE_90 + 4;
    for (i = 0; i < obj->nwalls; i++) {
        side = hit_dispatch_shape_pair(1, obj->wall_shape[i], &shape[0], obj->wall_geo[i]);
        if (side == want || side == 8) {
            *out = hit_get_volume_top(obj->wall_shape[i], obj->wall_geo[i]) - obj->y;
            if (*out > limit)
                return 1;
            else
                return 2;
        }
    }
    for (i = 0; i < obj->ncontacts; i++) {
        if (obj->contacts[i]->cls == OBJ_CLASS_STAGE) {
            side = hit_test_part_vs_slot(1, obj->contact_shape[i], &shape[0], obj->contact_vol[i],
                                         obj->contacts[i]);
            if (side == want || side == 8) {
                *out = hit_get_body_top_or_bottom((Fighter *)obj->contacts[i], 0) - obj->y;
                if (*out > limit) {
                    if (obj_can_interact((GameObject *)obj->contacts[i], INTERACT_PUSH, obj->slot))
                        return 1;
                } else {
                    if (obj_can_interact((GameObject *)obj->contacts[i], INTERACT_PUSH, obj->slot))
                        return 2;
                }
            }
        }
    }
    return 0;
}
