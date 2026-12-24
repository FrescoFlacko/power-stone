/* @unit 0c0a0188-0c0a02d4 */
/* Tests and placement for climbing and hanging. */
#include "game/globals.h"
#include "../include/ps1_constants.h"

typedef struct {
    int v[6];
} Shape;
extern void hit_build_part_shape(Fighter *, void *);
extern signed char hit_dispatch_shape_pair(int a, int b, Shape *s, void *c);
extern signed char pl_get_held_item_class(Fighter *o);
extern int obj_can_interact(int obj, int a, int id);
extern signed char hit_find_interactable_contact(Fighter *o, int kind);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);

/* Tests if a kind 10 wall entry is touched from below */
int pl_is_below_wall_kind10(Fighter *fighter)
{
    Shape shape;
    Shape *probe = &shape;
    int i;

    hit_build_part_shape(fighter, probe);
    for (i = 0; i < fighter->nwalls; i++) {
        if (fighter->wall_type[i] == 10) {
            if (hit_dispatch_shape_pair(1, fighter->wall_shape[i], probe, fighter->wall_vol[i]) ==
                3) {
                return 1;
            }
        }
    }
    return 0;
}

/* Tests if an airborne fighter can take the near object */
int pl_can_pick_obj_in_air(Fighter *fighter)
{
    return (pl_get_held_item_class(fighter) == ITEM_CLASS_NONE &&
            fighter->ground_mode == GROUND_AIR && ((int)fighter->near_obj) &&
            obj_can_interact(((int)fighter->near_obj), INTERACT_SWING, fighter->slot))
               ? 1
               : 0;
}

/* Places a fighter beside a climbable object of kind 1 */
int pl_snap_to_climb_obj_kind1(Fighter *fighter, float dist)
{
    char contact;

    if ((contact = hit_find_interactable_contact(fighter, INTERACT_CLIMB)) != 0) {
        fighter->pos.x = fighter->contacts[contact - 1]->pos.x -
                         math_cos_angle16(-fighter->rot.y + HEADING_BASE) * dist;
        fighter->pos.z = fighter->contacts[contact - 1]->pos.z -
                         math_sin_angle16(-fighter->rot.y + HEADING_BASE) * dist;
        return 0;
    }
    return 1;
}
