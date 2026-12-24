/* @unit 0c07c450-0c07c708 -extra=a=400 */
/* Garuda: result pose (state 21), entrance (state 22), character action (state 33) and the choice of the throw. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    char c[20];
} Cmd;
extern Cmd k_garuda_get_state28_action_tab_tbl[];


/* Result pose: starts one of four motions of bank 3 by step2 and holds it. */
void pl_garuda_state21_update(Fighter *fighter)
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
        switch (fighter->step2) {
        case 0:
            break;
        case 1:
            break;
        case 2:
            break;
        case 3:
            break;
        }
        break;
    }
}

/* Garuda state 22: starts motion bank 3 */
void pl_garuda_state22_phase0(Fighter *fighter)
{
    pl_start_motion(fighter, 3, fighter->step2 == 0 ? 1 : 0);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->step++;
}

/* Garuda state 22: landing sound and end of the motion */
void pl_garuda_state22_phase1(Fighter *fighter)
{
    switch ((fighter->motion_bank << 8) + fighter->motion_id) {
    case MOTION(MOT_BANK_SCENE, MOT_ENTRANCE_A):
        if (fighter->motion_frame == 55)
            snd_play_floor_land_se(fighter->slot, ((signed char *)fighter)[0x27C]);
        break;
    }
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
        pl_timer_arm_forever(fighter);
    }
}

/* Entrance. */
void pl_garuda_state22_update(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_garuda_state22_phase0(fighter);
        break;
    case 1:
        pl_garuda_state22_phase1(fighter);
        break;
    }
}

/* Starts motion 7 of bank 3. */
void pl_garuda_state31_phase0(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_SCENE, MOT_CHAR_ACTION);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->step2++;
}

/* Waits for the end of the motion. */
void pl_garuda_state31_phase1(Fighter *fighter)
{
    if (pl_step_motion(fighter))
        fighter->step++;
}

/* Character action (state 33). */
void pl_garuda_state31_update(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_garuda_state31_phase0(fighter);
        break;
    case 1:
        pl_garuda_state31_phase1(fighter);
        break;
    }
}

/* Reads the throw command. During a power attack only the throw that belongs to it can come (2 to 3, 4 to 4, 6 and
   8 to 5), and moves 12, 14 and class 13 have their own as well. 99 means no throw. */
int pl_garuda_get_state28_action(Fighter *fighter)
{
    Cmd *tab = k_garuda_get_state28_action_tab_tbl;

    if (fighter->state_id == PL_STATE_SPECIAL) {
        switch (fighter->attack_kind) {
        case POWER_ATTACK_GROUND_Y:
            if (pl_detect_special_input(fighter, &tab[3]))
                return 3;
            break;
        case POWER_ATTACK_AIR_Y:
            if (pl_detect_special_input(fighter, &tab[4]))
                return 4;
            break;
        case POWER_CHORD_GROUND_Y:
        case POWER_CHORD_AIR_Y:
            if (pl_detect_special_input(fighter, &tab[5]))
                return 5;
            break;
        }
    } else if (fighter->move_class == MOVE_CLASS_BEHIND) {
        if (pl_detect_special_input(fighter, &tab[8]))
            return 8;
    } else {
        switch (fighter->move_slot) {
        case 12:
            if (pl_detect_special_input(fighter, &tab[6]))
                return 6;
            break;
        case 14:
            if (pl_detect_special_input(fighter, &tab[7]))
                return 7;
            break;
        default:
            if (pl_detect_special_input(fighter, &tab[1]))
                return 1;
            if (pl_detect_special_input(fighter, &k_garuda_get_state28_action_tab_tbl[0]))
                return 0;
            if (pl_detect_special_input(fighter, &k_garuda_get_state28_action_tab_tbl[2]))
                return 2;
            break;
        }
    }
    return 99;
}

/* State 28, the thrower's side: runs the throw of special_index. */
void pl_garuda_special_move_dispatch(Fighter *fighter)
{
    k_garuda_special_move_dispatch_handlers[fighter->special_index](fighter);
}
