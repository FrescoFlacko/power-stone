/* @unit 0c092894-0c092908 */
#include "game/globals.h"

void pl_start_motion(Fighter *, int, int);
signed char pl_step_motion(Fighter *);
void pl_end_action_choose_state(Fighter *);
void obj_start_motion_2_0(GameObject *p);
void obj_wait_motion_end_then_end_move(GameObject *p);
void pl_boss_update_action_f721e(GameObject *p)
{
    switch (p->step) {
    case 0:
        obj_start_motion_2_0(p);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        obj_wait_motion_end_then_end_move(p);
        break;
    }
}
void obj_start_motion_2_0(GameObject *p)
{
    pl_start_motion((Fighter *)p, 2, 0);
    p->step++;
}
void obj_wait_motion_end_then_end_move(GameObject *p)
{
    if (pl_step_motion((Fighter *)p))
        pl_end_action_choose_state((Fighter *)p);
}
