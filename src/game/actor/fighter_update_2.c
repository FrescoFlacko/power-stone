/* @unit 0c092894-0c092908 */
/* Small actions of the last boss. */
#include "game/globals.h"
#include "../include/ps1_constants.h"

void pl_start_motion(Fighter *, int, int);
signed char pl_step_motion(Fighter *);
void pl_end_action_choose_state(Fighter *);
void obj_start_motion_2_0(GameObject *p);
void obj_wait_motion_end_then_end_move(GameObject *p);
/* Boss action update by variant: starts a motion or waits for its end */
void pl_boss_update_action_f721e(GameObject *obj)
{
    switch (obj->step) {
    case 0:
        obj_start_motion_2_0(obj);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        obj_wait_motion_end_then_end_move(obj);
        break;
    }
}
/* Starts his hit motion. */
void obj_start_motion_2_0(GameObject *obj)
{
    pl_start_motion((Fighter *)obj, MOT_BANK_COMMON, 0);
    obj->step++;
}
/* Ends the action with the motion. */
void obj_wait_motion_end_then_end_move(GameObject *obj)
{
    if (pl_step_motion((Fighter *)obj))
        pl_end_action_choose_state((Fighter *)obj);
}
