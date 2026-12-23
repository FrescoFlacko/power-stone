/* @unit 0c07660c-0c0766f0 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct Obj Obj;

void pl_jack_state11_update(Fighter *p)
{
    switch (p->step) {
    case 0:
        switch (p->step2) {
        case 0:
            pl_start_motion(p, 3, 2);
            break;
        case 1:
            pl_start_motion(p, 3, 3);
            break;
        case 2:
            pl_start_motion(p, 3, 5);
            break;
        case 3:
            pl_start_motion(p, 3, 6);
            break;
        }
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->step++;
        break;
    case 1:
        pl_step_motion(p);
        break;
    }
}

void pl_jack_state12_phase0(Fighter *p)
{
    pl_start_motion(p, 3, p->step2 == 0 ? 1 : 0);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->step++;
}

void pl_jack_state12_phase1(Fighter *p)
{
    if (pl_step_motion(p)) {
        pl_end_action_choose_state(p);
        pl_timer_arm_forever(p);
    }
}

void pl_jack_state12_update(Fighter *p)
{
    switch (p->step) {
    case 0:
        pl_jack_state12_phase0(p);
        break;
    case 1:
        pl_jack_state12_phase1(p);
        break;
    }
}
