/* @unit 0c07164c-0c07179a */
/* Wang Tang: entrance (state 22), character action (state 33) and the choice of the throw. */

#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    char data[20];
} SpecialCmd;

extern SpecialCmd k_wangtang_check_special_input_commands[];

/* Starts the entrance motion, 1 for the first and 0 for the second kind. */
void pl_wangtang_state12_phase0(Fighter *fighter)
{
    pl_start_motion(fighter, 3, fighter->step2 == 0 ? 1 : 0);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->step++;
}

/* Waits for the end of the motion. The first kind lands in frame 56. */
void pl_wangtang_state12_phase1(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
        pl_timer_arm_forever(fighter);
    }
    if (!fighter->step2 && fighter->motion_frame == 56) {
        snd_play_floor_land_se(fighter->slot, 0);
    }
}

/* Entrance. (It is state 22, not 12.) */
void pl_wangtang_state12_update(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_wangtang_state12_phase0(fighter);
        break;
    case 1:
        pl_wangtang_state12_phase1(fighter);
        break;
    }
}

/* Starts motion 7 of bank 3. */
void pl_wangtang_state31_phase0(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_SCENE, MOT_CHAR_ACTION);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->step2++;
}

/* Waits for the end of the motion. */
void pl_wangtang_state31_phase1(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        fighter->step++;
    }
}

/* Character action (state 33). */
void pl_wangtang_state31_update(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_wangtang_state31_phase0(fighter);
        break;
    case 1:
        pl_wangtang_state31_phase1(fighter);
        break;
    }
}

/* Reads the throw command. The tests go from the most special one down; 99 means no throw. */
int pl_wangtang_check_special_input(Fighter *fighter)
{
    if (pl_detect_special_input(fighter, &k_wangtang_check_special_input_commands[1])) {
        return 1;
    }
    if (pl_detect_special_input(fighter, &k_wangtang_check_special_input_commands[0])) {
        return 0;
    }
    if (pl_detect_special_input(fighter, &k_wangtang_check_special_input_commands[2])) {
        return 2;
    }
    return 99;
}
