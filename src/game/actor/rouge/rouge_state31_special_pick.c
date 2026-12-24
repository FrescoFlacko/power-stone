/* @unit 0c0830b4-0c083194 */
/* Rouge: character action (state 33) and the choice of the throw. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"


typedef void (*PlFunc)(Fighter *);

/* Rouge character action (state 33): starts motion 7 of bank 3 */
void pl_rouge_state31_phase0(Fighter *fighter)
{
    fighter->rot.y = pl_angle_to_opponent(fighter);
    pl_start_motion(fighter, MOT_BANK_SCENE, MOT_CHAR_ACTION);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->step2++;
}

/* Waits for the end of the motion. */
void pl_rouge_state31_phase1(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        fighter->step++;
    }
}

/* Character action (state 33). */
void pl_rouge_state31_update(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_rouge_state31_phase0(fighter);
        break;
    case 1:
        pl_rouge_state31_phase1(fighter);
        break;
    }
}

/* Reads the throw command. The tests go from the most special one down; 99 means no throw. */
int pl_rouge_get_state28_action(Fighter *fighter)
{
    if (pl_detect_special_input(fighter, k_rouge_get_state28_action_commands[1])) {
        return 1;
    }
    if (pl_detect_special_input(fighter, k_rouge_get_state28_action_commands[0])) {
        return 0;
    }
    if (pl_detect_special_input(fighter, k_rouge_get_state28_action_commands[2])) {
        return 2;
    }
    return 99;
}

/* State 28, the thrower's side: runs the throw of special_index. */
void pl_rouge_special_move_dispatch(Fighter *fighter)
{
    k_rouge_special_move_dispatch_handlers[fighter->special_index](fighter);
}
