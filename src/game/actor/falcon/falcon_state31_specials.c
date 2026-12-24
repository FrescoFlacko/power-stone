/* @unit 0c068d3a-0c068e10 @fill 00 */
/* Falcon: character action (state 33) and the throw commands. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"


typedef void (*PlFunc)(Fighter *);

/* Starts motion 7 of bank 3. */
void pl_falcon_state31_phase0(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_SCENE, MOT_CHAR_ACTION);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->step2++;
}

/* Waits for its end. */
void pl_falcon_state31_phase1(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        fighter->step++;
    }
}

/* Character action (state 33). */
void pl_falcon_state31_update(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_falcon_state31_phase0(fighter);
        break;
    case 1:
        pl_falcon_state31_phase1(fighter);
        break;
    }
}

/* Reads the throw command. The tests go from the most special one down; 99 means no throw. */
int pl_falcon_check_special_input(Fighter *fighter)
{
    if (pl_detect_special_input(fighter, k_falcon_check_special_input_commands[1])) {
        return 1;
    }
    if (pl_detect_special_input(fighter, k_falcon_check_special_input_commands[0])) {
        return 0;
    }
    if (pl_detect_special_input(fighter, k_falcon_check_special_input_commands[2])) {
        return 2;
    }
    return 99;
}

/* State 28, the thrower's side: runs the throw of special_index. */
void pl_falcon_special_move_dispatch(Fighter *fighter)
{
    g_pl_falcon_special_tbl[fighter->special_index](fighter);
}
