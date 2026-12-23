/* @unit 0c0a0188-0c0a02d4 */
#include "game/globals.h"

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

int pl_is_below_wall_kind10(Fighter *o)
{
    Shape s;
    Shape *sp = &s;
    int i;

    hit_build_part_shape(o, sp);
    for (i = 0; i < o->nwalls; i++) {
        if (o->wall_type[i] == 10) {
            if (hit_dispatch_shape_pair(1, o->wall_shape[i], sp, o->wall_vol[i]) == 3) {
                return 1;
            }
        }
    }
    return 0;
}

int pl_can_pick_obj_in_air(Fighter *o)
{
    return (pl_get_held_item_class(o) == 0 && o->ground_mode == 2 && ((int)o->near_obj) &&
            obj_can_interact(((int)o->near_obj), 11, o->slot))
               ? 1
               : 0;
}

int pl_snap_to_climb_obj_kind1(Fighter *o, float dist)
{
    char n;

    if ((n = hit_find_interactable_contact(o, 1)) != 0) {
        o->pos.x = o->contacts[n - 1]->pos.x - math_cos_angle16(-o->rot.y + 0x14000) * dist;
        o->pos.z = o->contacts[n - 1]->pos.z - math_sin_angle16(-o->rot.y + 0x14000) * dist;
        return 0;
    }
    return 1;
}
