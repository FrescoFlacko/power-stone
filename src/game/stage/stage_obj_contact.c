/* @unit 0c0abf64-0c0ac7f0 -extra=a=400 -macsave=1 */
/* What a fighter can reach: the nearest object to pick up, climb or swing on, and the rules for using it. */

#define OWN_g_game_state
#define OWN_g_players
#include "game/globals.h"
#include "../include/ps1_constants.h"

typedef struct {
    float m[16];
} Mat;
typedef struct {
    Mat mat[55];
} Form;

typedef struct ObjShort {
    char p00[2];
    signed char cls; /* 0x002 */
    signed char slot; /* 0x003 */
    signed char kind; /* 0x004 */
    char p05[4];
    signed char sub; /* 0x009 */
    char p0a[0x18 - 0x0a];
    struct ObjShort *next; /* 0x018 */
    void *owner; /* 0x01c */
    Vec3 pos; /* 0x020 */
    int rx; /* 0x02c */
    int ry; /* 0x030 */
    char p34[0x294 - 0x34];
    struct ObjShort *contacts[5]; /* 0x294 */
    signed char ncontacts; /* 0x2a8 */
    char p2a9[0x2d9 - 0x2a9];
    signed char special_flag; /* 0x2d9 */
    signed char f2da; /* 0x2da */
    char p2db[0x308 - 0x2db];
    struct {
        char p[11];
        signed char f0b;
    } * rec;
    char p30c;
    signed char mode; /* 0x30d */
    char p30e[2];
    signed char touched[2]; /* 0x310 */
    char p312[2];
    signed char rec_index; /* 0x314 */
} Obj;

typedef struct {
    char p00[2];
    signed char cls; /* 0x002 */
    signed char slot; /* 0x003 */
    signed char chara; /* 0x004 */
    char p05[4];
    signed char ctrl; /* 0x009 */
    char p0a[0x18 - 0x0a];
    Obj *next; /* 0x018 */
    void *opponent; /* 0x01c */
    Vec3 pos; /* 0x020 */
    int rx; /* 0x02c */
    int ry; /* 0x030 */
    char p34[0x300 - 0x34];
    Form forms[2]; /* 0x300 */
    char p1e80[0x71ba - 0x1e80];
    signed char state_id; /* 0x71ba */
    char p71bb;
    signed char ground_mode; /* 0x71bc */
    char p71bd[0x71c8 - 0x71bd];
    Obj *near_obj; /* 0x71c8 */
    char p71cc[0x71dd - 0x71cc];
    signed char hit_reaction_id; /* 0x71dd */
    char p71de[0x71f1 - 0x71de];
    signed char power_form; /* 0x71f1 */
    char p71f2[0x72d0 - 0x71f2];
} Pl;

typedef struct {
    char pad0[6];
    unsigned char f6;
    char pad7[3];
} ProjDef;

extern Fighter g_players[2];
extern ProjDef g_proj_def_tbl[];
extern GameState g_game_state;

extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern float hit_get_body_top_or_bottom(Fighter *, int);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern float math_vec3_length_fpu(Vec3 *);
extern float _builtin_sqrtf(float);
extern float _builtin_fabsf(float);
extern void obj_update_distance_cull(GameObject *);
extern void obj_update_distance_cull_b(GameObject *);
extern void item_chest_fade_near_camera(GameObject *);

/* Finds the nearest object that the fighter can use now, stores it as near_obj and marks it as touched. Each kind
   has its own test. Objects to carry: within 200 units on the same height, and not for characters who are too weak
   for them (without the power form); while they fly, within 300 units of the hand, to catch them. Poles to climb:
   within 100 units, 150 in the air. Fronts to climb: only from the air. Bars to swing on: 200 units. Items: like
   objects to carry, thrown ones within 400 units of the hand. */
void obj_collect_slot_contacts(Pl *collector)
{
    Vec3 diff;
    Vec3 hand;
    float pad[5];
    Obj *obj;
    Obj *best;
    float best_dist;
    float dist;
    float reach;
    Pl *fighter;

    math_cos_angle16(HEADING_BASE - collector->ry);
    math_sin_angle16(HEADING_BASE - collector->ry);
    best_dist = 9999.0f;
    best = 0;
    for (obj = (Obj *)g_obj_class_head[OBJ_CLASS_STAGE]; obj != 0; obj = obj->next) {
        switch (obj->kind) {
        case OBJ_KIND_CARRY:
            if (collector->power_form == 0) {
                if (g_proj_def_tbl[obj->rec_index].f6 == 1) {
                    if (collector->chara == CHARA_JACK || collector->chara == CHARA_AYAME ||
                        collector->chara == CHARA_ROUGE)
                        continue;
                } else if (g_proj_def_tbl[obj->rec_index].f6 == 2) {
                    if (!(collector->chara == CHARA_GUNROCK || collector->chara == CHARA_GARUDA ||
                          collector->chara == CHARA_VALGAS))
                        continue;
                }
            }
            if (obj->mode == OBJ_MODE_SLIDING || obj->mode == OBJ_MODE_KICKED ||
                obj->mode == OBJ_MODE_KICKED_BACK || obj->mode == OBJ_MODE_THROWN_GROUND_X ||
                obj->mode == OBJ_MODE_THROWN_GROUND_Y || obj->mode == OBJ_MODE_THROWN_AIR_X ||
                obj->mode == OBJ_MODE_THROWN_AIR_Y) {
                thunk_math_mat_get_translate(
                    (Joint *)(&(fighter = (Pl *)(&g_players[(unsigned short)collector->slot]))
                                   ->forms[fighter->power_form]
                                   .mat[11]),
                    &hand);
                diff.x = hand.x - obj->pos.x;
                diff.y = hand.y - obj->pos.y;
                diff.z = hand.z - obj->pos.z;
                dist = math_vec3_length_fpu(&diff);
                if (dist < 300.0f) {
                    if (dist < best_dist) {
                        best_dist = dist;
                        best = obj;
                    }
                }
            } else {
                if (obj->mode != OBJ_MODE_FREE)
                    continue;
                diff.y = collector->pos.y - hit_get_body_top_or_bottom((Fighter *)obj, 1);
                if (_builtin_fabsf(diff.y) < 100.0f) {
                    diff.x = obj->pos.x - collector->pos.x;
                    diff.z = obj->pos.z - collector->pos.z;
                    dist = _builtin_sqrtf(diff.x * diff.x + diff.z * diff.z);
                    if (g_proj_def_tbl[obj->rec_index].f6 == 2)
                        dist -= 100.0f;
                    if (dist < 200.0f) {
                        if (dist < best_dist) {
                            best_dist = dist;
                            best = obj;
                        }
                    }
                }
            }
            break;
        case OBJ_KIND_CLIMB:
            if (obj->mode != OBJ_MODE_FREE)
                continue;
            if (collector->ground_mode == GROUND_AIR) {
                reach = 150.0f;
            } else {
                if (g_game_state.stage == 8) {
                    if (collector->power_form != 0)
                        continue;
                    if (collector->chara == CHARA_GUNROCK || collector->chara == CHARA_GARUDA ||
                        collector->chara == CHARA_VALGAS)
                        continue;
                }
                reach = 100.0f;
            }
            {
                float obj_bottom, bottom_limit, obj_top, top_limit;
                obj_bottom = hit_get_body_top_or_bottom((Fighter *)obj, 1);
                bottom_limit = hit_get_body_top_or_bottom((Fighter *)collector, 1) + 100.0f;
                obj_top = hit_get_body_top_or_bottom((Fighter *)obj, 0);
                top_limit = hit_get_body_top_or_bottom((Fighter *)collector, 0) + -100.0f;
                if (obj_bottom < bottom_limit && obj_top > top_limit) {
                    diff.x = collector->pos.x - obj->pos.x;
                    diff.z = collector->pos.z - obj->pos.z;
                    dist = _builtin_sqrtf(diff.x * diff.x + diff.z * diff.z);
                    if (dist < reach) {
                        if (dist < best_dist) {
                            best_dist = dist;
                            best = obj;
                        }
                    }
                }
            }
            break;
        case OBJ_KIND_CLIMB_FRONT:
            if (collector->ground_mode != GROUND_AIR)
                continue;
            if (obj->mode != OBJ_MODE_FREE)
                continue;
            {
                float obj_bottom, bottom_limit, obj_top, top_limit;
                obj_bottom = hit_get_body_top_or_bottom((Fighter *)obj, 1);
                bottom_limit = hit_get_body_top_or_bottom((Fighter *)collector, 1) + 100.0f;
                obj_top = hit_get_body_top_or_bottom((Fighter *)obj, 0);
                top_limit = hit_get_body_top_or_bottom((Fighter *)collector, 0) + -100.0f;
                if (obj_bottom < bottom_limit && obj_top > top_limit) {
                    diff.x = collector->pos.x - obj->pos.x;
                    diff.z = collector->pos.z - obj->pos.z;
                    dist = _builtin_sqrtf(diff.x * diff.x + diff.z * diff.z);
                    if (collector->ground_mode == GROUND_AIR) {
                        if (dist < 150.0f) {
                            if (dist < best_dist) {
                                best_dist = dist;
                                best = obj;
                            }
                        }
                    }
                }
            }
            break;
        case OBJ_KIND_SWING:
            if (obj->mode != OBJ_MODE_FREE)
                continue;
            diff.y = collector->pos.y - obj->pos.y;
            if (_builtin_fabsf(diff.y) < 250.0f) {
                diff.x = collector->pos.x - obj->pos.x;
                diff.z = collector->pos.z - obj->pos.z;
                dist = _builtin_sqrtf(diff.x * diff.x + diff.z * diff.z);
                if (dist < 200.0f && dist < best_dist) {
                    best_dist = dist;
                    best = obj;
                }
            }
            break;
        }
    }
    for (obj = (Obj *)g_obj_class_head[OBJ_CLASS_SHOT]; obj != 0; obj = obj->next) {
        if (obj->kind != OBJ_KIND_ITEM)
            continue;
        if (obj->mode == ITEM_MODE_SPECIAL_USE) {
            thunk_math_mat_get_translate(
                (Joint *)(&(fighter = (Pl *)(&g_players[(unsigned short)collector->slot]))
                               ->forms[fighter->power_form]
                               .mat[11]),
                &hand);
            diff.x = hand.x - obj->pos.x;
            diff.y = hand.y - obj->pos.y;
            diff.z = hand.z - obj->pos.z;
            dist = math_vec3_length_fpu(&diff);
            if (dist < 400.0f && dist < best_dist) {
                best_dist = dist;
                best = obj;
            }
        } else {
            if (obj->mode != OBJ_MODE_FREE)
                continue;
            diff.y = collector->pos.y - hit_get_body_top_or_bottom((Fighter *)obj, 1);
            if (_builtin_fabsf(diff.y) < 100.0f) {
                diff.x = obj->pos.x - collector->pos.x;
                diff.z = obj->pos.z - collector->pos.z;
                dist = _builtin_sqrtf(diff.x * diff.x + diff.z * diff.z);
                if (dist < 200.0f && dist < best_dist) {
                    best_dist = dist;
                    best = obj;
                }
            }
        }
    }
    if (best != 0) {
        best->touched[collector->slot] = 1;
    }
    collector->near_obj = best;
}

/* Updates the distance culling of the free stage objects by kind */
void stage_update_object_culling(void)
{
    Obj *obj;
    obj = (Obj *)g_obj_class_head[OBJ_CLASS_STAGE];
    while (obj != 0) {
        if (obj->mode == OBJ_MODE_FREE) {
            switch (obj->kind) {
            case 1:
                obj_update_distance_cull((GameObject *)obj);
                break;
            case 2:
            case 3:
                obj_update_distance_cull_b((GameObject *)obj);
                break;
            case 4:
                obj_update_distance_cull((GameObject *)obj);
                break;
            case 7:
                item_chest_fade_near_camera((GameObject *)obj);
                break;
            case 8:
                obj_update_distance_cull((GameObject *)obj);
                break;
            case 17:
                obj_update_distance_cull((GameObject *)obj);
                break;
            }
        }
        obj = obj->next;
    }
}

/* Tests if a character may use an item type */
int pl_can_use_item(Pl *fighter, Obj *obj)
{
    if (obj->mode != OBJ_MODE_FREE)
        return 0;
    if (fighter->power_form != 0)
        return 1;
    switch (g_proj_def_tbl[obj->rec_index].f6) {
    case 1:
        if (fighter->chara == CHARA_JACK || fighter->chara == CHARA_AYAME ||
            fighter->chara == CHARA_ROUGE)
            return 0;
    case 2:
        if (fighter->chara == CHARA_GUNROCK || fighter->chara == CHARA_GARUDA ||
            fighter->chara == CHARA_VALGAS)
            return 1;
        return 0;
    }
    return 1;
}

/* Returns the fighter that touches an object */
Obj *obj_find_contact_player(Obj *obj)
{
    int i;
    for (i = 0; i < obj->ncontacts; i++) {
        if (obj->contacts[i]->cls == OBJ_CLASS_FIGHTER)
            return obj->contacts[i];
    }
    return 0;
}

/* Returns a fighter who is thrown against the object, that is in the wall bounce reaction. */
Pl *obj_find_hitting_player(Obj *obj)
{
    int i;
    for (i = 0; i < obj->ncontacts; i++) {
        if (obj->contacts[i]->cls == OBJ_CLASS_FIGHTER) {
            Pl *fighter = (Pl *)obj->contacts[i];
            if (fighter->ctrl == PL_CTRL_HIT && fighter->hit_reaction_id == HITREACT_WALL_BOUNCE)
                return fighter;
        }
    }
    return 0;
}

/* Tests if a landing fighter touches an object */
int obj_is_touched_by_landing_player(Obj *obj)
{
    int i;
    for (i = 0; i < obj->ncontacts; i++) {
        Pl *fighter = (Pl *)obj->contacts[i];
        if (fighter->cls == OBJ_CLASS_FIGHTER && fighter->state_id == PL_STATE_LAND)
            return 1;
    }
    return 0;
}

/* Tests if an object touches a class 2 object of kind 2 */
int obj_is_touching_kind2(Obj *obj)
{
    int i;
    for (i = 0; i < obj->ncontacts; i++) {
        Obj *other = obj->contacts[i];
        if (other->cls == OBJ_CLASS_STAGE && other->kind == OBJ_KIND_CLIMB)
            return 1;
    }
    return 0;
}

/* Tests whether the object is the one a fighter can reach. */
int obj_touched_by_slot(Obj *obj, signed char slot)
{
    if (obj->touched[slot] != 0)
        return 1;
    return 0;
}

/* Interaction rule 0: object is not disabled */
int obj_can_interact_rule0(Obj *obj, signed char slot)
{
    if (obj->f2da == 1)
        return 0;
    return 1;
}

/* Interaction rule 1: touched object of kind 2 */
int obj_can_interact_rule1(Obj *obj, signed char slot)
{
    if (obj->touched[slot] != 0 && obj->kind == OBJ_KIND_CLIMB)
        return 1;
    return 0;
}

/* Interaction rule 2: touched object of kind 3 */
int obj_can_interact_rule2(Obj *obj, signed char slot)
{
    if (obj->touched[slot] != 0 && obj->kind == OBJ_KIND_CLIMB_FRONT)
        return 1;
    return 0;
}

/* Interaction rule 5: object of kind 1 that is allowed by its record */
int obj_can_interact_rule5(Obj *obj, signed char slot)
{
    if (obj->kind != OBJ_KIND_CARRY)
        return 0;
    if (obj->rec->f0b != 0)
        return 1;
    return 0;
}

/* Interaction rule 6: object of kind 1 or 6 */
int obj_can_interact_rule6(Obj *obj, signed char slot)
{
    if (obj->kind == OBJ_KIND_CARRY || obj->kind == OBJ_KIND_ITEM)
        return 1;
    return 0;
}

/* Interaction rule 7: object of kind 1 */
int obj_can_interact_rule7(Obj *obj, signed char slot)
{
    return (obj->kind == OBJ_KIND_CARRY) ? 1 : 0;
}

/* Interaction rule 9: object that is solid */
int obj_can_interact_rule9(Obj *obj, signed char slot)
{
    if (obj->special_flag == PUSH_NORMAL)
        return 1;
    return 0;
}

/* Interaction rule 10: always allowed */
int obj_can_interact_rule10(Obj *obj, signed char slot)
{
    return 1;
}

/* Interaction rule 11: touched object of kind 4 */
int obj_can_interact_rule11(Obj *obj, signed char slot)
{
    if (obj->touched[slot] != 0 && obj->kind == OBJ_KIND_SWING)
        return 1;
    return 0;
}

/* Tests rule `type` for an object and a fighter. */
int obj_can_interact(Obj *obj, signed char type, signed char slot)
{
    switch (type) {
    case INTERACT_ENABLED:
        return obj_can_interact_rule0(obj, slot);
    case INTERACT_CLIMB:
        return obj_can_interact_rule1(obj, slot);
    case INTERACT_CLIMB_FRONT:
        return obj_can_interact_rule2(obj, slot);
    case INTERACT_VAULT:
        return obj_can_interact_rule5(obj, slot);
    case INTERACT_HOLD:
        return obj_can_interact_rule6(obj, slot);
    case INTERACT_KICK:
        return obj_can_interact_rule7(obj, slot);
    case INTERACT_PUSH:
        return obj_can_interact_rule9(obj, slot);
    case INTERACT_ANY:
        return obj_can_interact_rule10(obj, slot);
    case INTERACT_SWING:
        return obj_can_interact_rule11(obj, slot);
    }
    return 0;
}
