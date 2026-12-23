/* @unit 0c0a0074-0c0a0188 */
#include "game/globals.h"
#include "game/protos.h"

extern char hit_dispatch_shape_pair(int, int, void *, int);
int pl_is_below_wall_kind9(Fighter *o)
{
    int buf[6];
    register int i;
    int *pb;
    if (pl_get_held_item_class(o))
        return 0;
    hit_build_part_shape(o, buf);
    for (i = 0, pb = buf; i < o->nwalls; i++) {
        if (o->wall_type[i] == 9) {
            if (hit_dispatch_shape_pair(1, o->wall_shape[i], pb, ((int *)o->wall_vol)[i]) == 3)
                return 1;
        }
    }
    return 0;
}
int pl_can_enter_state39_hang(Fighter *o)
{
    int buf[6];
    int i;
    hit_build_part_shape(o, buf);
    if (pl_get_held_item_class(o) == 0) {
        if (o->state_id == 10 && o->state_prev == 39)
            return 0;
        if (o->ground_mode == 2) {
            for (i = 0; i < o->nwalls; i++) {
                if (o->wall_type[i] == 10) {
                    if (hit_dispatch_shape_pair(1, o->wall_shape[i], buf,
                                                ((int *)o->wall_vol)[i]) == 3)
                        return 1;
                }
            }
        }
    }
    return 0;
}
