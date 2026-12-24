/* @unit 0c094fb8-0c095430 */
/* The state vault (17): runs up an object and over it. */
#define OWN_g_cam_yaw16
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern int g_cam_yaw16;

/* State 17 (vault), phase 0: approach and first step on the object */
void pl_state17_phase0(Fighter *fighter)
{
    signed char hit;
    int angle;

    if (pl_check_dual_button_input(fighter) && pl_try_dual_button_action(fighter)) {
        return;
    }
    if (pl_check_power_form_attack_input(fighter) && pl_start_power_form_attack(fighter)) {
        return;
    }
    if (pl_step_motion(fighter)) {
        pl_start_motion(fighter, MOT_BANK_BASIC, MOT_VAULT_TOP);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->count_a = 6;
        if ((hit = hit_find_interactable_contact(fighter, INTERACT_VAULT)) != 0) {
            fighter->pos.y = hit_get_body_top_or_bottom(fighter->contacts[hit - 1], 0);
            angle = math_angle_between_points_xz(&fighter->pos, &fighter->contacts[hit - 1]->pos);
            fighter->pos.x += math_cos_angle16(HEADING_BASE - angle) * 50.0f;
            fighter->pos.z += math_sin_angle16(HEADING_BASE - angle) * 50.0f;
        } else {
            pl_start_motion(fighter, MOT_BANK_BASIC, MOT_VAULT_OFF);
            fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
            fighter->step = 2;
            fighter->count_b = 0;
            return;
        }
        fighter->step++;
    }
    pl_apply_velocity(fighter);
}

/* Vault, phase 1: on top of the object, until it ends below the feet; jumps and power attacks are possible. */
void pl_state17_phase1(Fighter *fighter)
{
    signed char hit;
    float y;

    if (pl_check_power_form_attack_input(fighter) && pl_start_power_form_attack(fighter)) {
        return;
    }
    if (pl_button_jump_pressed(fighter)) {
        pl_change_state(fighter, PL_STATE_JUMP_START, 0);
        return;
    }
    if (!fighter->count_a) {
        if ((hit = hit_find_interactable_contact(fighter, INTERACT_VAULT)) == 0) {
            pl_start_motion(fighter, MOT_BANK_BASIC, MOT_VAULT_OFF);
            fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
            fighter->pos.y -= 100.0f;
            fighter->step++;
            fighter->count_b = 0;
            fighter->count_c = 8;
            return;
        }
        if (fighter->pos.y + 100.0f >
            (y = hit_get_body_top_or_bottom(fighter->contacts[hit - 1], 0))) {
            fighter->pos.y = y;
        }
    } else {
        fighter->count_a--;
    }
    if ((fighter->held & BTN_DIRS) || fighter->count_a) {
        if (!fighter->count_a) {
            fighter->rot.y = pl_stick_dir_angle(fighter) + g_cam_yaw16;
            fighter->rot.y &= ANGLE_MASK;
        }
        fighter->vel.x = math_cos_angle16(-fighter->rot.y + HEADING_BASE) * 300.0f / 25.0f;
        fighter->vel.z = math_sin_angle16(-fighter->rot.y + HEADING_BASE) * 300.0f / 25.0f;
        pl_apply_velocity(fighter);
        pl_step_motion(fighter);
    } else {
        fighter->rot.y = pl_angle_to_opponent(fighter);
        pl_start_motion(fighter, MOT_BANK_BASIC, 1);
        fighter->step = 3;
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    }
}

/* Vault, phase 2: comes down on the other side; whoever holds the direction runs on. */
void pl_state17_phase2(Fighter *fighter)
{
    if (pl_check_power_form_attack_input(fighter) && pl_start_power_form_attack(fighter)) {
        return;
    }
    if (pl_button_jump_pressed(fighter)) {
        pl_change_state(fighter, PL_STATE_JUMP_START, 0);
        if (0U) { /* no effect: steers SHC's registers */
            pl_change_state(fighter, PL_STATE_JUMP_START, 0);
        }
        return;
    }
    if (!(fighter->held & BTN_DIRS)) {
        fighter->count_b++;
    }
    if (pl_step_motion(fighter) || (--fighter->count_c <= 0 && fighter->count_b == 0)) {
        fighter->rot.y = pl_angle_to_opponent(fighter);
        if (fighter->count_b) {
            pl_end_action_choose_state(fighter);
        } else {
            pl_change_state(fighter, PL_STATE_RUN, fighter->chara == CHARA_JACK);
        }
        return;
    }
    pl_apply_motion_translation(fighter);
}

/* Vault, phase 3: ends. */
void pl_state17_phase3(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_end_action_choose_state(fighter);
    fighter->motion_dirty_a = 0;
    fighter->motion_dirty_b = 8;
}

/* Vault: phase dispatcher. */
void pl_state17_update(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_state17_phase0(fighter);
        break;
    case 1:
        pl_state17_phase1(fighter);
        break;
    case 2:
        pl_state17_phase2(fighter);
        break;
    case 3:
        pl_state17_phase3(fighter);
        break;
    }
}

/* State 18: ends with the motion or after 60 frames. */
void pl_state18_update(Fighter *fighter)
{
    if (pl_step_motion(fighter) || fighter->timer-- <= 0) {
        pl_end_action_choose_state(fighter);
    }
}
