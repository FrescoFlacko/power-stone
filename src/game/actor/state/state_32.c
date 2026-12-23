/* @unit 0c09632c-0c096454 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    short count;
    signed char used;
} Work;

void pl_state32_update(Fighter *p)
{
    if (p->timer) {
        pl_apply_velocity(p);
        pl_apply_acceleration(p);
        p->timer--;
    }
    if (pl_step_motion(p)) {
        pl_end_action_choose_state(p);
    }
    if (pl_check_power_form_attack_input(p) && pl_start_power_form_attack(p)) {
        return;
    }
    if (pl_check_dual_button_input(p) && pl_try_dual_button_action(p)) {
        return;
    }
    if (pl_try_start_move(p)) {
        pl_change_state(p, 10, 0);
        return;
    }
    if (pl_no_ground(p)) {
        pl_change_state(p, 14, 0);
        return;
    }
    if (pl_check_evade_input(p)) {
        pl_start_item_action(p);
        return;
    }
    if (pl_button_jump_pressed(p)) {
        p->rot.y = pl_angle_to_opponent(p);
        pl_change_state(p, 4, 0);
        return;
    }
    if (!(p->held & 240)) {
        return;
    }
    if (0U) {
        p = 0;
    }
    if (pl_should_walk(p)) {
        pl_change_state(p, 2, 0);
        return;
    }
    pl_change_state(p, 31, 1);
}
