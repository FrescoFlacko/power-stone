/* @unit 0c07660c-0c0766f0 */
/* Jack: result pose and entrance. (The function names say 11 and 12, but these are the states 21 and 22.) */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct Obj Obj;

/* Result pose: starts one of four motions of bank 3 by step2 and holds it. */
void pl_jack_state11_update(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        switch (fighter->step2) {
        case 0:
            pl_start_motion(fighter, MOT_BANK_SCENE, MOT_RESULT_A);
            break;
        case 1:
            pl_start_motion(fighter, MOT_BANK_SCENE, MOT_RESULT_B);
            break;
        case 2:
            pl_start_motion(fighter, MOT_BANK_SCENE, MOT_RESULT_A_NEXT);
            break;
        case 3:
            pl_start_motion(fighter, MOT_BANK_SCENE, MOT_RESULT_B_NEXT);
            break;
        }
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step++;
        break;
    case 1:
        pl_step_motion(fighter);
        break;
    }
}

/* Jack entrance (state 22): starts motion bank 3 */
void pl_jack_state12_phase0(Fighter *fighter)
{
    pl_start_motion(fighter, 3, fighter->step2 == 0 ? 1 : 0);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->step++;
}

/* Jack entrance (state 22): waits for the end of the motion */
void pl_jack_state12_phase1(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
        pl_timer_arm_forever(fighter);
    }
}

/* Entrance. */
void pl_jack_state12_update(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_jack_state12_phase0(fighter);
        break;
    case 1:
        pl_jack_state12_phase1(fighter);
        break;
    }
}
