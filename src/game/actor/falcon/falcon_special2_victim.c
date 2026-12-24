/* @unit 0c0693e2-0c069536  */
/* Falcon: end and table of throw 2, and the thrown fighter's side of his throws (state 29). */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef void (*PlFunc)(Fighter *);

/* Landing motion, then the state ends. */
void pl_falcon_special2_phase4(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
    }
}

/* Throw 2, the thrower's side: calls the handler of the step. */
void pl_falcon_special2_dispatch(Fighter *fighter)
{
    k_falcon_special2_dispatch_handlers[fighter->step](fighter);
}

/* Waits until the thrower lets go. */
void pl_falcon_victim_phase0(Fighter *fighter)
{
    if (fighter->opponent->ctrl != PL_CTRL_THROWING) {
        pl_end_action_choose_state(fighter);
    }
}

/* Follows the throw motion, then lies down. */
void pl_falcon_victim_phase1(Fighter *fighter)
{
    pl_step_motion_owner(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags) {
        pl_change_state(fighter, PL_STATE_DOWN, 0);
    }
}

/* Victim of throw 2: held, spun, then thrown to the ground. */
void pl_falcon_victim_phase2(Fighter *fighter)
{
    switch (fighter->step3) {
    case 0:
        pl_step_motion_owner(fighter);
        pl_apply_motion_translation(fighter);
        break;
    case 1:
        pl_start_motion_owner(fighter, MOT_BANK_POWER, 64);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->effect_flag_b = 1;
        fighter->effect_flag_c = 1;
        fighter->step3++;
    case 2:
        pl_step_motion_owner(fighter);
        pl_apply_motion_translation(fighter);
        if (fighter->key_flags) {
            pl_start_motion_owner(fighter, MOT_BANK_COMMON, MOT_BOUNCE_BACK);
            fighter->step3++;
        }
        break;
    case 3:
        pl_step_motion_owner(fighter);
        pl_apply_motion_translation(fighter);
        if (fighter->key_flags) {
            pl_change_state(fighter, PL_STATE_DOWN, 0);
        }
        break;
    }
}

/* Runs the victim side of the throw that step2 names. */
void pl_falcon_victim_dispatch(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_falcon_victim_phase0(fighter);
        break;
    case 1:
        pl_falcon_victim_phase1(fighter);
        break;
    case 2:
        pl_falcon_victim_phase2(fighter);
        break;
    }
}
