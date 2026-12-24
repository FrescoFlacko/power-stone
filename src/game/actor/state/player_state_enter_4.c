/* @unit 0c0a0074-0c0a0188 */
/* Tests for edges and bars above a fighter. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern char hit_dispatch_shape_pair(int, int, void *, int);
/* Tests if a free-handed fighter touches a kind 9 wall entry from below */
int pl_is_below_wall_kind9(Fighter *fighter)
{
    int buf[6];
    register int i;
    int *shape;
    if (pl_get_held_item_class(fighter))
        return 0;
    hit_build_part_shape(fighter, buf);
    for (i = 0, shape = buf; i < fighter->nwalls; i++) {
        if (fighter->wall_type[i] == 9) {
            if (hit_dispatch_shape_pair(1, fighter->wall_shape[i], shape,
                                        ((int *)fighter->wall_vol)[i]) == 3)
                return 1;
        }
    }
    return 0;
}
/* Tests if an airborne fighter can hang on a wall entry of kind 10 */
int pl_can_enter_state39_hang(Fighter *fighter)
{
    int buf[6];
    int i;
    hit_build_part_shape(fighter, buf);
    if (pl_get_held_item_class(fighter) == ITEM_CLASS_NONE) {
        if (fighter->state_id == PL_STATE_ATTACK && fighter->state_prev == PL_STATE_HANG_BAR)
            return 0;
        if (fighter->ground_mode == GROUND_AIR) {
            for (i = 0; i < fighter->nwalls; i++) {
                if (fighter->wall_type[i] == 10) {
                    if (hit_dispatch_shape_pair(1, fighter->wall_shape[i], buf,
                                                ((int *)fighter->wall_vol)[i]) == 3)
                        return 1;
                }
            }
        }
    }
    return 0;
}
