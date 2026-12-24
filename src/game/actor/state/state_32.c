/* @unit 0c09632c-0c096454 -extra=a=400 */
/* The state run stop (32). */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    short count;
    signed char used;
} Work;

/* State 32: slides to a stop and accepts new actions */
void pl_state32_update(Fighter *fighter)
{
    if (fighter->timer) {
        pl_apply_velocity(fighter);
        pl_apply_acceleration(fighter);
        fighter->timer--;
    }
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
    }
    if (pl_check_power_form_attack_input(fighter) && pl_start_power_form_attack(fighter)) {
        return;
    }
    if (pl_check_dual_button_input(fighter) && pl_try_dual_button_action(fighter)) {
        return;
    }
    if (pl_try_start_move(fighter)) {
        pl_change_state(fighter, PL_STATE_ATTACK, MOVE_CLASS_GROUND);
        return;
    }
    if (pl_no_ground(fighter)) {
        pl_change_state(fighter, PL_STATE_FALL, 0);
        return;
    }
    if (pl_check_evade_input(fighter)) {
        pl_start_item_action(fighter);
        return;
    }
    if (pl_button_jump_pressed(fighter)) {
        fighter->rot.y = pl_angle_to_opponent(fighter);
        pl_change_state(fighter, PL_STATE_JUMP_START, 0);
        return;
    }
    if (!(fighter->held & BTN_DIRS)) {
        return;
    }
    if (0U) { /* no effect: steers SHC's registers */
        fighter = 0;
    }
    if (pl_should_walk(fighter)) {
        pl_change_state(fighter, PL_STATE_WALK, 0);
        return;
    }
    pl_change_state(fighter, PL_STATE_RUN, 1);
}
