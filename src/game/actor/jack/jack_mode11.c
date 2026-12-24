/* @unit 0c073bd4-0c07438c -macsave=1 */
/* Jack: move class 11, a dash with eight punches in a row. */
#include "game/globals.h"
#include "../include/ps1_constants.h"

extern signed char pl_step_motion(Fighter *);
extern void pl_start_motion(Fighter *, int, int);
extern void pl_apply_velocity(Fighter *);
extern void pl_apply_acceleration(Fighter *);
extern void pl_apply_motion_translation(Fighter *);
extern void pl_end_action_choose_state(Fighter *);
extern signed char pl_landed(Fighter *, float);
extern int pl_angle_to_opponent(Fighter *);
extern void pl_turn_to_opponent(Fighter *, int);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);

/* Jack mode 11 phase 0: aims at the opponent and starts the punch dash */
void pl_jack_mode11_start_dash(Fighter *fighter)
{
    fighter->ground_mode = GROUND_AIR;
    pl_apply_motion_translation(fighter);
    if (pl_step_motion(fighter)) {
        pl_start_motion(fighter, 1, -99);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->effect_flag_b = (fighter->effect_flag_b, 1);
        fighter->effect_flag_c = (fighter->effect_flag_c, 1);
        fighter->rot.y = (unsigned short)(fighter->rot.y + ANGLE_180);
        pl_turn_to_opponent(fighter, 0x1555);
        fighter->rot.y = pl_angle_to_opponent(fighter);
        fighter->dash_speed = fighter->opponent_dist;
        if (fighter->dash_speed <= 100.0f) {
            fighter->dash_speed = 100.0f;
        }
        if (fighter->dash_speed >= 500.0f) {
            fighter->dash_speed = 500.0f;
        }
        fighter->dash_speed = fighter->dash_speed - (200.0f - fighter->dash_speed) / 4.0f;
        fighter->dash_speed = fighter->dash_speed / 20.0f;
        fighter->vel.x = math_cos_angle16(-fighter->rot.y + HEADING_BASE) * 10.0f;
        fighter->vel.y = 0.0f;
        fighter->vel.z = math_sin_angle16(-fighter->rot.y + HEADING_BASE) * 10.0f;
        fighter->acc.x = fighter->acc.y = fighter->acc.z = 0.0f;
        fighter->timer = 8;
        fighter->step++;
    }
}

/* Jack mode 11 phases 1 and 9: waits, then stretches arm A */
void pl_jack_mode11_stretch_arm_a(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (--fighter->timer == 0) {
        fighter->body[fighter->power_form][11].scale.y = 5.0f;
        fighter->body[fighter->power_form][12].scale.z = 0.19999999f;
        fighter->body[fighter->power_form][7].scale.y = 1.0f;
        fighter->body[fighter->power_form][8].scale.z = 1.0f;
        fighter->timer = 3;
        fighter->step++;
    }
}

/* Jack mode 11 phases 2 and 10: waits, then resets both arms */
void pl_jack_mode11_reset_arms_a(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (--fighter->timer == 0) {
        fighter->body[fighter->power_form][11].scale.y = 1.0f;
        fighter->body[fighter->power_form][12].scale.z = 1.0f;
        fighter->body[fighter->power_form][7].scale.y = 1.0f;
        fighter->body[fighter->power_form][8].scale.z = 1.0f;
        fighter->timer = 5;
        fighter->step++;
    }
}

/* Jack mode 11 phases 3 and 11: waits, then stretches arm B */
void pl_jack_mode11_stretch_arm_b(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (--fighter->timer == 0) {
        fighter->body[fighter->power_form][11].scale.y = 1.0f;
        fighter->body[fighter->power_form][12].scale.z = 1.0f;
        fighter->body[fighter->power_form][7].scale.y = 5.0f;
        fighter->body[fighter->power_form][8].scale.z = 0.19999999f;
        fighter->timer = 3;
        fighter->step++;
    }
}

/* Jack mode 11 phases 4 and 12: waits, then resets both arms */
void pl_jack_mode11_reset_arms_b(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (--fighter->timer == 0) {
        fighter->body[fighter->power_form][11].scale.y = 1.0f;
        fighter->body[fighter->power_form][12].scale.z = 1.0f;
        fighter->body[fighter->power_form][7].scale.y = 1.0f;
        fighter->body[fighter->power_form][8].scale.z = 1.0f;
        fighter->timer = 5;
        fighter->step++;
    }
}

/* Jack mode 11 phases 5 and 13: waits, then stretches arm A */
void pl_jack_mode11_stretch_arm_a_again(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (--fighter->timer == 0) {
        fighter->body[fighter->power_form][11].scale.y = 5.0f;
        fighter->body[fighter->power_form][12].scale.z = 0.19999999f;
        fighter->body[fighter->power_form][7].scale.y = 1.0f;
        fighter->body[fighter->power_form][8].scale.z = 1.0f;
        fighter->timer = 3;
        fighter->step++;
    }
}

/* Jack mode 11 phases 6 and 14: waits, then resets both arms for seven frames */
void pl_jack_mode11_reset_arms_long_a(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (--fighter->timer == 0) {
        fighter->body[fighter->power_form][11].scale.y = 1.0f;
        fighter->body[fighter->power_form][12].scale.z = 1.0f;
        fighter->body[fighter->power_form][7].scale.y = 1.0f;
        fighter->body[fighter->power_form][8].scale.z = 1.0f;
        fighter->timer = 7;
        fighter->step++;
    }
}

/* Jack mode 11 phases 7 and 15: waits, then stretches arm B */
void pl_jack_mode11_stretch_arm_b_again(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (--fighter->timer == 0) {
        fighter->body[fighter->power_form][11].scale.y = 1.0f;
        fighter->body[fighter->power_form][12].scale.z = 1.0f;
        fighter->body[fighter->power_form][7].scale.y = 5.0f;
        fighter->body[fighter->power_form][8].scale.z = 0.19999999f;
        fighter->timer = 3;
        fighter->step++;
    }
}

/* Jack mode 11 phases 8 and 16: waits, then resets both arms for seven frames */
void pl_jack_mode11_reset_arms_long_b(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (--fighter->timer == 0) {
        fighter->body[fighter->power_form][11].scale.y = 1.0f;
        fighter->body[fighter->power_form][12].scale.z = 1.0f;
        fighter->body[fighter->power_form][7].scale.y = 1.0f;
        fighter->body[fighter->power_form][8].scale.z = 1.0f;
        fighter->timer = 7;
        fighter->step++;
    }
}

/* Jack mode 11 phase 17: starts the end motion */
void pl_jack_mode11_start_end_motion(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (--fighter->timer == 0) {
        pl_start_motion(fighter, 1, -98);
        fighter->step++;
    }
}

/* Jack mode 11 phase 18: moves until landing or the end of the motion */
void pl_jack_mode11_land(Fighter *fighter)
{
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (pl_step_motion(fighter) || pl_landed(fighter, 0.0f)) {
        fighter->acc.y = -1.5f;
        fighter->step++;
    }
}

/* Jack mode 11 phase 19: turns around and ends the action */
void pl_jack_mode11_finish(Fighter *fighter)
{
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (pl_step_motion(fighter)) {
        fighter->rot.y = (unsigned short)(fighter->rot.y + ANGLE_180);
        pl_end_action_choose_state(fighter);
    }
}

/* Runs the 20 steps of the dash. Steps 1 to 8 are two punches with each arm, every one a stretch and a reset;
   steps 9 to 16 repeat them, 17 to 19 end the move. */
void pl_jack_mode11_update(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_jack_mode11_start_dash(fighter);
        break;
    case 1:
        pl_jack_mode11_stretch_arm_a(fighter);
        break;
    case 2:
        pl_jack_mode11_reset_arms_a(fighter);
        break;
    case 3:
        pl_jack_mode11_stretch_arm_b(fighter);
        break;
    case 4:
        pl_jack_mode11_reset_arms_b(fighter);
        break;
    case 5:
        pl_jack_mode11_stretch_arm_a_again(fighter);
        break;
    case 6:
        pl_jack_mode11_reset_arms_long_a(fighter);
        break;
    case 7:
        pl_jack_mode11_stretch_arm_b_again(fighter);
        break;
    case 8:
        pl_jack_mode11_reset_arms_long_b(fighter);
        break;
    case 9:
        pl_jack_mode11_stretch_arm_a(fighter);
        break;
    case 10:
        pl_jack_mode11_reset_arms_a(fighter);
        break;
    case 11:
        pl_jack_mode11_stretch_arm_b(fighter);
        break;
    case 12:
        pl_jack_mode11_reset_arms_b(fighter);
        break;
    case 13:
        pl_jack_mode11_stretch_arm_a_again(fighter);
        break;
    case 14:
        pl_jack_mode11_reset_arms_long_a(fighter);
        break;
    case 15:
        pl_jack_mode11_stretch_arm_b_again(fighter);
        break;
    case 16:
        pl_jack_mode11_reset_arms_long_b(fighter);
        break;
    case 17:
        pl_jack_mode11_start_end_motion(fighter);
        break;
    case 18:
        pl_jack_mode11_land(fighter);
        break;
    case 19:
        pl_jack_mode11_finish(fighter);
        break;
    }
}
