/* @unit 0c097bb0-0c098160 -extra=a=400 */
/* Final boss: the states of its own state machine (idle, walk, power attacks, result pose, entrance, character action)
   and the choice of the attack from the buttons. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern void pl_boss_spawn_footstep_fx(Fighter *f, int n);
extern int pl_boss_get_grab_side(Fighter *f);
extern char pl_boss_is_opponent_close_ahead(Fighter *f);
extern void pl_boss_attack_dispatch(Fighter *f);
extern void pl_boss_state22_run(Fighter *f);
extern void pl_boss_state33_run(Fighter *f);

/* Boss idle state: accepts attacks, walking and state 33 */
void pl_boss_state_idle_update(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (pl_boss_check_pair_attacks(fighter)) {
        pl_change_state(fighter, PL_STATE_SPECIAL, 0);
        fighter->state_ticks = 0;
        return;
    }
    if (pl_boss_check_button_attacks(fighter)) {
        pl_change_state(fighter, PL_STATE_SPECIAL, 0);
        fighter->state_ticks = 1;
        return;
    }
    if (((unsigned int)fighter->held) & BTN_DIRS) {
        pl_change_state(fighter, PL_STATE_WALK, 0);
        pl_boss_start_walk_motion(fighter);
        return;
    }
    if (pl_boss_check_state33_command(fighter)) {
        pl_change_state(fighter, PL_STATE_CHAR_ACTION, 0);
    }
}

/* Boss walk state: turns, walks and keeps inside the arena */
void pl_boss_state_walk_update(Fighter *fighter)
{
    int diff;

    if (pl_boss_check_pair_attacks(fighter)) {
        pl_change_state(fighter, PL_STATE_SPECIAL, 0);
        fighter->state_ticks = 0;
        return;
    }
    if (pl_boss_check_button_attacks(fighter)) {
        pl_change_state(fighter, PL_STATE_SPECIAL, 0);
        fighter->state_ticks = 1;
        return;
    }
    pl_boss_update_walk_motion(fighter);
    fighter->target_yaw = (unsigned short)(pl_stick_dir_angle(fighter) + g_cam_yaw16);
    diff = (unsigned short)((short)fighter->target_yaw - fighter->rot.y);
    if (diff & ANGLE_SIGN) {
        diff |= ANGLE_SIGN_EXT;
    }
    if (diff >= 91) {
        fighter->rot.y = (unsigned short)(fighter->rot.y + 91);
    } else if (diff <= -91) {
        fighter->rot.y = (unsigned short)(fighter->rot.y - 91);
    } else {
        fighter->rot.y = (unsigned short)(fighter->rot.y + diff);
    }
    if (((unsigned int)fighter->held) & BTN_DIRS) {
        if ((unsigned short)diff < ANGLE_90 || (unsigned short)diff > ANGLE_270) {
            fighter->pos.x += math_sin_angle16(fighter->rot.y) * 4.0f;
            fighter->pos.z += math_cos_angle16(fighter->rot.y) * 4.0f;
        }
    } else {
        pl_change_state(fighter, PL_STATE_IDLE, 0);
    }
    pl_step_motion(fighter);
    if (fighter->pos.x < -950.0f) {
        fighter->pos.x = -950.0f;
    }
    if (fighter->pos.x > 950.0f) {
        fighter->pos.x = 950.0f;
    }
    if (fighter->pos.z < -950.0f) {
        fighter->pos.z = -950.0f;
    }
    if (fighter->pos.z > 950.0f) {
        fighter->pos.z = 950.0f;
    }
    fighter->timer++;
    switch (fighter->move_dir) {
    case 0:
        if (fighter->timer == 65) {
            pl_boss_spawn_footstep_fx(fighter, 0);
        }
        if (fighter->timer == 75) {
            pl_boss_spawn_footstep_fx(fighter, 1);
        }
        if (fighter->timer > 99) {
            fighter->timer = 0;
        }
        break;
    case 1:
        if (fighter->timer == 27) {
            pl_boss_spawn_footstep_fx(fighter, 0);
        }
        if (fighter->timer == 31) {
            pl_boss_spawn_footstep_fx(fighter, 1);
        }
        if (fighter->timer > 49) {
            fighter->timer = 0;
        }
        break;
    case 2:
        if (fighter->timer == 31) {
            pl_boss_spawn_footstep_fx(fighter, 1);
        }
        if (fighter->timer == 36) {
            pl_boss_spawn_footstep_fx(fighter, 0);
        }
        if (fighter->timer > 49) {
            fighter->timer = 0;
        }
        break;
    }
}

/* Boss states 11 and 12: hit stop, chained attacks and attack dispatch */
void pl_boss_state11_12_update(Fighter *fighter)
{
    if (pl_tick_hitstop((GameObject *)fighter)) {
        return;
    }
    if (((signed char)fighter->state_ticks)) {
        fighter->state_ticks--;
        if (pl_boss_check_pair_attacks(fighter)) {
            pl_change_state(fighter, PL_STATE_SPECIAL, 0);
        }
    }
    pl_boss_attack_dispatch(fighter);
}

/* Boss state 21 table entry */
void pl_boss_state21_update(Fighter *fighter)
{
    pl_boss_win_pose_update(fighter);
}

/* Boss state 22 table entry */
void pl_boss_state22_update(Fighter *fighter)
{
    pl_boss_state22_run(fighter);
}

/* Boss state 33, step 0 */
void pl_boss_state33_step0(Fighter *fighter)
{
    pl_boss_state33_run(fighter);
}

/* Boss state 33, step 1: ends the action */
void pl_boss_state33_step1(Fighter *fighter)
{
    pl_end_action_reset(fighter);
}

/* Boss state 33 table entry */
void pl_boss_state33_update(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_boss_state33_step0(fighter);
        break;
    case 1:
        pl_boss_state33_step1(fighter);
        break;
    }
}

/* Starts the walk motion of the boss */
void pl_boss_start_walk_motion(Fighter *fighter)
{
    fighter->move_dir = 99;
    pl_boss_update_walk_motion(fighter);
}

/* Chooses the straight, left or right walk motion of the boss */
void pl_boss_update_walk_motion(Fighter *fighter)
{
    int diff;

    diff = (unsigned short)(pl_stick_dir_angle(fighter) + g_cam_yaw16 - fighter->rot.y);
    if (diff & ANGLE_SIGN) {
        diff |= ANGLE_SIGN_EXT;
    }
    if (diff >= 91) {
        diff = 2;
    } else if (diff <= -91) {
        diff = 1;
    } else {
        diff = 0;
    }
    if (fighter->move_dir != (char)diff) {
        fighter->timer = 0;
        fighter->move_dir = diff;
        switch (fighter->move_dir) {
        case 0:
            pl_start_motion(fighter, MOT_BANK_BASIC, MOT_WALK_AHEAD);
            break;
        case 1:
            pl_start_motion(fighter, MOT_BANK_BASIC, 1);
            break;
        case 2:
            pl_start_motion(fighter, MOT_BANK_BASIC, 2);
            break;
        }
        fighter->motion_dirty_a = 0;
        fighter->motion_dirty_b = 8;
    }
}

/* Tests if a direction was pressed in the input buffer */
char pl_boss_is_stick_pressed(Fighter *fighter)
{
    if ((((unsigned int)fighter->pressed) | ((unsigned int)fighter->buttons_buffered) |
         ((unsigned int)fighter->buttons_buffered_prev)) &
        0xF0) {
        return 1;
    }
    return 0;
}

/* Tests if two buttons were pressed together */
char pl_boss_is_button_pair_pressed(Fighter *fighter, int button_a, int button_b)
{
    int both;

    both = button_a | button_b;
    if (((((unsigned int)fighter->pressed) | ((unsigned int)fighter->buttons_buffered) |
          ((unsigned int)fighter->buttons_buffered_prev)) &
         both) == both) {
        return 1;
    }
    if ((((unsigned int)fighter->held) & button_a) &&
        (((unsigned int)fighter->pressed) & button_b)) {
        return 1;
    }
    if ((((unsigned int)fighter->held) & button_b) &&
        (((unsigned int)fighter->pressed) & button_a)) {
        return 1;
    }
    return 0;
}

/* Chooses a boss attack from two buttons */
char pl_boss_check_pair_attacks(Fighter *fighter)
{
    if (pl_boss_is_button_pair_pressed(fighter, BTN_X, BTN_Y)) {
        if (!pl_boss_get_grab_side(fighter)) {
            fighter->power_attack_cmd = 9;
        } else {
            fighter->power_attack_cmd = 10;
        }
        return 1;
    }
    if (pl_boss_is_button_pair_pressed(fighter, BTN_X, BTN_A)) {
        fighter->power_attack_cmd = 6;
        return 1;
    }
    if (pl_boss_is_button_pair_pressed(fighter, BTN_Y, BTN_A)) {
        fighter->power_attack_cmd = 7;
        return 1;
    }
    return 0;
}

/* Chooses a boss attack from one button and the stick */
char pl_boss_check_button_attacks(Fighter *fighter)
{
    if (((unsigned int)fighter->pressed) & BTN_X) {
        if (pl_boss_is_stick_pressed(fighter)) {
            fighter->power_attack_cmd = 3;
            return 1;
        } else if (pl_boss_is_opponent_close_ahead(fighter)) {
            fighter->power_attack_cmd = 8;
        } else {
            fighter->power_attack_cmd = 1;
            return 1;
        }
        return 1;
    }
    if (((unsigned int)fighter->pressed) & BTN_Y) {
        fighter->power_attack_cmd = 2;
        return 1;
    }
    if (((unsigned int)fighter->pressed) & BTN_A) {
        if (!pl_boss_is_stick_pressed(fighter)) {
            fighter->power_attack_cmd = 4;
        } else {
            fighter->power_attack_cmd = 5;
        }
        return 1;
    }
    return 0;
}

/* Ends an action of the boss: the next attack at once if a button asks for it, else idle. */
void pl_end_action_reset(Fighter *fighter)
{
    fighter->step = fighter->step2 = fighter->step3 = fighter->work_b = fighter->ctrl =
        PL_CTRL_SELF;
    pl_reset_pose(fighter);
    fighter->effect_flag_c = fighter->effect_flag_b = fighter->effect_flag_a = 0;
    pl_reset_combo_counter(fighter);
    fighter->throw_kind = fighter->state_limit = 0;
    pl_timer_disable(fighter);
    fighter->jump_start_y = fighter->pos.y;
    fighter->hang_y = 0.0f;
    fighter->record_id = 0;
    fighter->attack_rec = 0;
    fighter->move_slot = 0;
    fighter->move_class = MOVE_CLASS_GROUND;
    if (pl_boss_check_button_attacks(fighter)) {
        pl_change_state(fighter, PL_STATE_SPECIAL, 0);
        return;
    }
    pl_change_state(fighter, PL_STATE_IDLE, 0);
}

/* Tests the input command that starts state 33 */
char pl_boss_check_state33_command(Fighter *fighter)
{
    if (fighter->shoulder_mode == 2) {
        return 1;
    }
    return 0;
}
