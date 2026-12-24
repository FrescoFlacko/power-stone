/* @unit 0c09fe58-0c0a0074 */
/* Start of the character action, and tests for things to climb and hang on. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    short x, z;
} Pt;
extern signed char hit_dispatch_shape_pair(int a, int b, void *sa, void *sb);
extern signed char hit_find_wall_entry_by_kind(Fighter *p, int k);

/* Character action. */
void pl_enter_state_33(Fighter *fighter)
{
    fighter->state_id = PL_STATE_CHAR_ACTION;
    fighter->ground_mode = GROUND_STAND;
    pl_timer_disable(fighter);
}

/* Tests if an airborne fighter can grab a climbable object of kind 1 */
int pl_can_enter_state34_climb(Fighter *fighter)
{
    if (pl_get_held_item_class(fighter)) {
        return 0;
    }
    if (fighter->state_id == PL_STATE_ATTACK && fighter->state_prev == PL_STATE_CLIMB) {
        return 0;
    }
    if (fighter->ground_mode != GROUND_AIR) {
        return 0;
    }
    if (((void *)fighter->near_obj) != 0) {
        if (obj_can_interact(((void *)fighter->near_obj), INTERACT_CLIMB, fighter->slot)) {
            return 1;
        }
    }
    return 0;
}

/* Tests if an airborne fighter can grab a climbable object of kind 2 */
int pl_can_enter_state26_climb(Fighter *fighter)
{
    if (pl_get_held_item_class(fighter)) {
        return 0;
    }
    if (fighter->state_id == PL_STATE_ATTACK && fighter->state_prev == PL_STATE_CLIMB_FRONT) {
        return 0;
    }
    if (fighter->ground_mode != GROUND_AIR) {
        return 0;
    }
    if (((void *)fighter->near_obj) != 0) {
        if (obj_can_interact(((void *)fighter->near_obj), INTERACT_CLIMB_FRONT, fighter->slot)) {
            return 1;
        }
    }
    return 0;
}

/* Tests if an airborne fighter can hang on a wall entry of kind 9 */
int pl_can_enter_state36_hang(Fighter *fighter)
{
    float dz;
    Pt *point;
    float dx;
    char shape[24];
    int i;
    char *probe;

    if (pl_get_held_item_class(fighter)) {
        return 0;
    }
    hit_build_part_shape(fighter, shape);
    for (i = 0, probe = shape; i < fighter->nwalls; i++) {
        if (fighter->wall_type[i] == 9) {
            if (hit_dispatch_shape_pair(1, fighter->wall_shape[i], probe, fighter->wall_vol[i]) !=
                3) {
                return 0;
            }
        }
    }
    if (fighter->state_id == PL_STATE_ATTACK && fighter->state_prev == PL_STATE_HANG) {
        return 0;
    }
    if (fighter->ground_mode != GROUND_AIR) {
        return 0;
    }
    if (hit_find_wall_entry_by_kind(fighter, 9)) {
        return 1;
    }
    if (fighter->state_id == PL_STATE_HANG) {
        return 0;
    }
    if (fighter->hang_y) {
        if (fighter->pos.y > fighter->hang_y + -20.0f) {
            if (0U) { /* no effect: steers SHC's registers */
                fighter++;
            }
            if (math_signed_sqrt((dx = (point = (Pt *)fighter->hang_xz)->x - fighter->pos.x) * dx +
                                 (dz = point->z - fighter->pos.z) * dz) > 30.0f) {
                return 0;
            }
            return 2;
        }
    }
    return 0;
}

/* Tests if a wall entry of kind 9 is touched */
int pl_is_touching_wall_kind9(Fighter *fighter)
{
    if (hit_find_wall_entry_by_kind(fighter, 9)) {
        return 1;
    }
    return 0;
}
