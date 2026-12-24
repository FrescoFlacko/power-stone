/* @unit 0c08a06c-0c08a140 */
/* Valgas: the victim side of the throws. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"


/* Valgas throw victim, phase 0: waits until the thrower lets go */
void pl_valgas_victim_phase0(Fighter *fighter)
{
    if (fighter->opponent->ctrl != PL_CTRL_THROWING) {
        pl_end_action_choose_state(fighter);
    }
    switch (fighter->motion_frame) {
    case 55:
        snd_play_char_voice(fighter, 10);
        break;
    }
}

/* Valgas throw victim, phase 1: waits for the motion, then lies down */
void pl_valgas_victim_phase1(Fighter *fighter)
{
    pl_step_motion_owner(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags) {
        pl_change_state(fighter, PL_STATE_DOWN, 0);
    }
}

/* Valgas throw victim, phase 2: motion up to frame 60 */
void pl_valgas_victim_phase2(Fighter *fighter)
{
    switch (fighter->step3) {
    case 0:
        fighter->step3++;
        break;
    case 1:
        if (fighter->motion_frame < 60) {
            pl_step_motion_owner(fighter);
            pl_apply_motion_translation(fighter);
        }
        break;
    }
}

/* Runs the victim side of the throw that step2 names. */
void pl_valgas_victim_dispatch(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_valgas_victim_phase0(fighter);
        break;
    case 1:
        pl_valgas_victim_phase1(fighter);
        break;
    case 2:
        pl_valgas_victim_phase2(fighter);
        break;
    }
}
