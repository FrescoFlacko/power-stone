/* @unit 0c073bd4-0c07438c -macsave=1 */
#include "game/globals.h"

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

void pl_jack_mode11_start_dash(Fighter *p)
{
    p->ground_mode = 2;
    pl_apply_motion_translation(p);
    if (pl_step_motion(p)) {
        pl_start_motion(p, 1, -99);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->effect_flag_b = (p->effect_flag_b, 1);
        p->effect_flag_c = (p->effect_flag_c, 1);
        p->rot.y = (unsigned short)(p->rot.y + 0x8000);
        pl_turn_to_opponent(p, 0x1555);
        p->rot.y = pl_angle_to_opponent(p);
        p->f7250 = p->f722c;
        if (p->f7250 <= 100.0f) {
            p->f7250 = 100.0f;
        }
        if (p->f7250 >= 500.0f) {
            p->f7250 = 500.0f;
        }
        p->f7250 = p->f7250 - (200.0f - p->f7250) / 4.0f;
        p->f7250 = p->f7250 / 20.0f;
        p->vel.x = math_cos_angle16(-p->rot.y + 0x14000) * 10.0f;
        p->vel.y = 0.0f;
        p->vel.z = math_sin_angle16(-p->rot.y + 0x14000) * 10.0f;
        p->acc.x = p->acc.y = p->acc.z = 0.0f;
        p->timer = 8;
        p->step++;
    }
}

void pl_jack_mode11_stretch_arm_a(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (--p->timer == 0) {
        p->body[p->power_form][11].scale.y = 5.0f;
        p->body[p->power_form][12].scale.z = 0.19999999f;
        p->body[p->power_form][7].scale.y = 1.0f;
        p->body[p->power_form][8].scale.z = 1.0f;
        p->timer = 3;
        p->step++;
    }
}

void pl_jack_mode11_reset_arms_a(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (--p->timer == 0) {
        p->body[p->power_form][11].scale.y = 1.0f;
        p->body[p->power_form][12].scale.z = 1.0f;
        p->body[p->power_form][7].scale.y = 1.0f;
        p->body[p->power_form][8].scale.z = 1.0f;
        p->timer = 5;
        p->step++;
    }
}

void pl_jack_mode11_stretch_arm_b(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (--p->timer == 0) {
        p->body[p->power_form][11].scale.y = 1.0f;
        p->body[p->power_form][12].scale.z = 1.0f;
        p->body[p->power_form][7].scale.y = 5.0f;
        p->body[p->power_form][8].scale.z = 0.19999999f;
        p->timer = 3;
        p->step++;
    }
}

void pl_jack_mode11_reset_arms_b(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (--p->timer == 0) {
        p->body[p->power_form][11].scale.y = 1.0f;
        p->body[p->power_form][12].scale.z = 1.0f;
        p->body[p->power_form][7].scale.y = 1.0f;
        p->body[p->power_form][8].scale.z = 1.0f;
        p->timer = 5;
        p->step++;
    }
}

void pl_jack_mode11_stretch_arm_a_again(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (--p->timer == 0) {
        p->body[p->power_form][11].scale.y = 5.0f;
        p->body[p->power_form][12].scale.z = 0.19999999f;
        p->body[p->power_form][7].scale.y = 1.0f;
        p->body[p->power_form][8].scale.z = 1.0f;
        p->timer = 3;
        p->step++;
    }
}

void pl_jack_mode11_reset_arms_long_a(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (--p->timer == 0) {
        p->body[p->power_form][11].scale.y = 1.0f;
        p->body[p->power_form][12].scale.z = 1.0f;
        p->body[p->power_form][7].scale.y = 1.0f;
        p->body[p->power_form][8].scale.z = 1.0f;
        p->timer = 7;
        p->step++;
    }
}

void pl_jack_mode11_stretch_arm_b_again(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (--p->timer == 0) {
        p->body[p->power_form][11].scale.y = 1.0f;
        p->body[p->power_form][12].scale.z = 1.0f;
        p->body[p->power_form][7].scale.y = 5.0f;
        p->body[p->power_form][8].scale.z = 0.19999999f;
        p->timer = 3;
        p->step++;
    }
}

void pl_jack_mode11_reset_arms_long_b(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (--p->timer == 0) {
        p->body[p->power_form][11].scale.y = 1.0f;
        p->body[p->power_form][12].scale.z = 1.0f;
        p->body[p->power_form][7].scale.y = 1.0f;
        p->body[p->power_form][8].scale.z = 1.0f;
        p->timer = 7;
        p->step++;
    }
}

void pl_jack_mode11_start_end_motion(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (--p->timer == 0) {
        pl_start_motion(p, 1, -98);
        p->step++;
    }
}

void pl_jack_mode11_land(Fighter *p)
{
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (pl_step_motion(p) || pl_landed(p, 0.0f)) {
        p->acc.y = -1.5f;
        p->step++;
    }
}

void pl_jack_mode11_finish(Fighter *p)
{
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (pl_step_motion(p)) {
        p->rot.y = (unsigned short)(p->rot.y + 0x8000);
        pl_end_action_choose_state(p);
    }
}

void pl_jack_mode11_update(Fighter *p)
{
    switch (p->step) {
    case 0:
        pl_jack_mode11_start_dash(p);
        break;
    case 1:
        pl_jack_mode11_stretch_arm_a(p);
        break;
    case 2:
        pl_jack_mode11_reset_arms_a(p);
        break;
    case 3:
        pl_jack_mode11_stretch_arm_b(p);
        break;
    case 4:
        pl_jack_mode11_reset_arms_b(p);
        break;
    case 5:
        pl_jack_mode11_stretch_arm_a_again(p);
        break;
    case 6:
        pl_jack_mode11_reset_arms_long_a(p);
        break;
    case 7:
        pl_jack_mode11_stretch_arm_b_again(p);
        break;
    case 8:
        pl_jack_mode11_reset_arms_long_b(p);
        break;
    case 9:
        pl_jack_mode11_stretch_arm_a(p);
        break;
    case 10:
        pl_jack_mode11_reset_arms_a(p);
        break;
    case 11:
        pl_jack_mode11_stretch_arm_b(p);
        break;
    case 12:
        pl_jack_mode11_reset_arms_b(p);
        break;
    case 13:
        pl_jack_mode11_stretch_arm_a_again(p);
        break;
    case 14:
        pl_jack_mode11_reset_arms_long_a(p);
        break;
    case 15:
        pl_jack_mode11_stretch_arm_b_again(p);
        break;
    case 16:
        pl_jack_mode11_reset_arms_long_b(p);
        break;
    case 17:
        pl_jack_mode11_start_end_motion(p);
        break;
    case 18:
        pl_jack_mode11_land(p);
        break;
    case 19:
        pl_jack_mode11_finish(p);
        break;
    }
}
