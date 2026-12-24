/* @unit 0c08759a-0c087604 @fill 00 */
/* Kraken: character action (state 33). */

#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"


/* Starts motion 7 of bank 3. */
void pl_kraken_state31_phase0(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_SCENE, MOT_CHAR_ACTION);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->step2++;
}

/* Waits for the end of the motion. */
void pl_kraken_state31_phase1(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        fighter->step++;
    }
}

/* Phase dispatcher. */
void pl_kraken_state31_update(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_kraken_state31_phase0(fighter);
        break;
    case 1:
        pl_kraken_state31_phase1(fighter);
        break;
    }
}
