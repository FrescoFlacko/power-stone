/* @unit 0c094fb8-0c095430 */
#define OWN_g_cam_yaw16
#include "game/globals.h"
#include "game/protos.h"

extern int g_cam_yaw16;

void pl_state17_phase0(Fighter *f)
{
    signed char hit;
    int a;

    if (pl_check_dual_button_input(f) && pl_try_dual_button_action(f)) {
        return;
    }
    if (pl_check_power_form_attack_input(f) && pl_start_power_form_attack(f)) {
        return;
    }
    if (pl_step_motion(f)) {
        pl_start_motion(f, 0, 57);
        f->motion_dirty_a = f->motion_dirty_b = 1;
        f->count_a = 6;
        if ((hit = hit_find_interactable_contact(f, 5)) != 0) {
            f->pos.y = hit_get_body_top_or_bottom(f->contacts[hit - 1], 0);
            a = math_angle_between_points_xz(&f->pos, &f->contacts[hit - 1]->pos);
            f->pos.x += math_cos_angle16(0x14000 - a) * 50.0f;
            f->pos.z += math_sin_angle16(0x14000 - a) * 50.0f;
        } else {
            pl_start_motion(f, 0, 58);
            f->motion_dirty_a = f->motion_dirty_b = 1;
            f->step = 2;
            f->count_b = 0;
            return;
        }
        f->step++;
    }
    pl_apply_velocity(f);
}

void pl_state17_phase1(Fighter *f)
{
    signed char hit;
    float y;

    if (pl_check_power_form_attack_input(f) && pl_start_power_form_attack(f)) {
        return;
    }
    if (pl_button_jump_pressed(f)) {
        pl_change_state(f, 4, 0);
        return;
    }
    if (!f->count_a) {
        if ((hit = hit_find_interactable_contact(f, 5)) == 0) {
            pl_start_motion(f, 0, 58);
            f->motion_dirty_a = f->motion_dirty_b = 1;
            f->pos.y -= 100.0f;
            f->step++;
            f->count_b = 0;
            f->count_c = 8;
            return;
        }
        if (f->pos.y + 100.0f > (y = hit_get_body_top_or_bottom(f->contacts[hit - 1], 0))) {
            f->pos.y = y;
        }
    } else {
        f->count_a--;
    }
    if ((f->held & 0xF0) || f->count_a) {
        if (!f->count_a) {
            f->rot.y = pl_stick_dir_angle(f) + g_cam_yaw16;
            f->rot.y &= 0xFFFF;
        }
        f->vel.x = math_cos_angle16(-f->rot.y + 0x14000) * 300.0f / 25.0f;
        f->vel.z = math_sin_angle16(-f->rot.y + 0x14000) * 300.0f / 25.0f;
        pl_apply_velocity(f);
        pl_step_motion(f);
    } else {
        f->rot.y = pl_angle_to_opponent(f);
        pl_start_motion(f, 0, 1);
        f->step = 3;
        f->motion_dirty_a = f->motion_dirty_b = 1;
    }
}

void pl_state17_phase2(Fighter *f)
{
    if (pl_check_power_form_attack_input(f) && pl_start_power_form_attack(f)) {
        return;
    }
    if (pl_button_jump_pressed(f)) {
        pl_change_state(f, 4, 0);
        if (0U) {
            pl_change_state(f, 4, 0);
        }
        return;
    }
    if (!(f->held & 0xF0)) {
        f->count_b++;
    }
    if (pl_step_motion(f) || (--f->count_c <= 0 && f->count_b == 0)) {
        f->rot.y = pl_angle_to_opponent(f);
        if (f->count_b) {
            pl_end_action_choose_state(f);
        } else {
            pl_change_state(f, 31, f->chara == 3);
        }
        return;
    }
    pl_apply_motion_translation(f);
}

void pl_state17_phase3(Fighter *f)
{
    pl_step_motion(f);
    pl_end_action_choose_state(f);
    f->motion_dirty_a = 0;
    f->motion_dirty_b = 8;
}

void pl_state17_update(Fighter *f)
{
    switch (f->step) {
    case 0:
        pl_state17_phase0(f);
        break;
    case 1:
        pl_state17_phase1(f);
        break;
    case 2:
        pl_state17_phase2(f);
        break;
    case 3:
        pl_state17_phase3(f);
        break;
    }
}

void pl_state18_update(Fighter *f)
{
    if (pl_step_motion(f) || f->timer-- <= 0) {
        pl_end_action_choose_state(f);
    }
}
