/* @unit 0c097bb0-0c098160 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

extern void pl_boss_spawn_footstep_fx(Fighter *f, int n);
extern int pl_boss_get_grab_side(Fighter *f);
extern char pl_boss_is_opponent_close_ahead(Fighter *f);
extern void pl_boss_attack_dispatch(Fighter *f);
extern void pl_boss_state22_run(Fighter *f);
extern void pl_boss_state33_run(Fighter *f);

void pl_boss_state_idle_update(Fighter *f)
{
    pl_step_motion(f);
    if (pl_boss_check_pair_attacks(f)) {
        pl_change_state(f, 11, 0);
        f->state_ticks = 0;
        return;
    }
    if (pl_boss_check_button_attacks(f)) {
        pl_change_state(f, 11, 0);
        f->state_ticks = 1;
        return;
    }
    if (((unsigned int)f->held) & 0xF0) {
        pl_change_state(f, 2, 0);
        pl_boss_start_walk_motion(f);
        return;
    }
    if (pl_boss_check_state33_command(f)) {
        pl_change_state(f, 33, 0);
    }
}

void pl_boss_state_walk_update(Fighter *f)
{
    int diff;

    if (pl_boss_check_pair_attacks(f)) {
        pl_change_state(f, 11, 0);
        f->state_ticks = 0;
        return;
    }
    if (pl_boss_check_button_attacks(f)) {
        pl_change_state(f, 11, 0);
        f->state_ticks = 1;
        return;
    }
    pl_boss_update_walk_motion(f);
    f->target_yaw = (unsigned short)(pl_stick_dir_angle(f) + g_cam_yaw16);
    diff = (unsigned short)((short)f->target_yaw - f->rot.y);
    if (diff & 0x8000) {
        diff |= 0xFFFF0000;
    }
    if (diff >= 91) {
        f->rot.y = (unsigned short)(f->rot.y + 91);
    } else if (diff <= -91) {
        f->rot.y = (unsigned short)(f->rot.y - 91);
    } else {
        f->rot.y = (unsigned short)(f->rot.y + diff);
    }
    if (((unsigned int)f->held) & 0xF0) {
        if ((unsigned short)diff < 0x4000 || (unsigned short)diff > 0xC000) {
            f->pos.x += math_sin_angle16(f->rot.y) * 4.0f;
            f->pos.z += math_cos_angle16(f->rot.y) * 4.0f;
        }
    } else {
        pl_change_state(f, 0, 0);
    }
    pl_step_motion(f);
    if (f->pos.x < -950.0f) {
        f->pos.x = -950.0f;
    }
    if (f->pos.x > 950.0f) {
        f->pos.x = 950.0f;
    }
    if (f->pos.z < -950.0f) {
        f->pos.z = -950.0f;
    }
    if (f->pos.z > 950.0f) {
        f->pos.z = 950.0f;
    }
    f->timer++;
    switch (f->f7237) {
    case 0:
        if (f->timer == 65) {
            pl_boss_spawn_footstep_fx(f, 0);
        }
        if (f->timer == 75) {
            pl_boss_spawn_footstep_fx(f, 1);
        }
        if (f->timer > 99) {
            f->timer = 0;
        }
        break;
    case 1:
        if (f->timer == 27) {
            pl_boss_spawn_footstep_fx(f, 0);
        }
        if (f->timer == 31) {
            pl_boss_spawn_footstep_fx(f, 1);
        }
        if (f->timer > 49) {
            f->timer = 0;
        }
        break;
    case 2:
        if (f->timer == 31) {
            pl_boss_spawn_footstep_fx(f, 1);
        }
        if (f->timer == 36) {
            pl_boss_spawn_footstep_fx(f, 0);
        }
        if (f->timer > 49) {
            f->timer = 0;
        }
        break;
    }
}

void pl_boss_state11_12_update(Fighter *f)
{
    if (pl_tick_hitstop((GameObject *)f)) {
        return;
    }
    if (((signed char)f->state_ticks)) {
        f->state_ticks--;
        if (pl_boss_check_pair_attacks(f)) {
            pl_change_state(f, 11, 0);
        }
    }
    pl_boss_attack_dispatch(f);
}

void pl_boss_state21_update(Fighter *f)
{
    pl_boss_win_pose_update(f);
}

void pl_boss_state22_update(Fighter *f)
{
    pl_boss_state22_run(f);
}

void pl_boss_state33_step0(Fighter *f)
{
    pl_boss_state33_run(f);
}

void pl_boss_state33_step1(Fighter *f)
{
    pl_end_action_reset(f);
}

void pl_boss_state33_update(Fighter *f)
{
    switch (f->step) {
    case 0:
        pl_boss_state33_step0(f);
        break;
    case 1:
        pl_boss_state33_step1(f);
        break;
    }
}

void pl_boss_start_walk_motion(Fighter *f)
{
    f->f7237 = 99;
    pl_boss_update_walk_motion(f);
}

void pl_boss_update_walk_motion(Fighter *f)
{
    int diff;

    diff = (unsigned short)(pl_stick_dir_angle(f) + g_cam_yaw16 - f->rot.y);
    if (diff & 0x8000) {
        diff |= 0xFFFF0000;
    }
    if (diff >= 91) {
        diff = 2;
    } else if (diff <= -91) {
        diff = 1;
    } else {
        diff = 0;
    }
    if (f->f7237 != (char)diff) {
        f->timer = 0;
        f->f7237 = diff;
        switch (f->f7237) {
        case 0:
            pl_start_motion(f, 0, 3);
            break;
        case 1:
            pl_start_motion(f, 0, 1);
            break;
        case 2:
            pl_start_motion(f, 0, 2);
            break;
        }
        f->motion_dirty_a = 0;
        f->motion_dirty_b = 8;
    }
}

char pl_boss_is_stick_pressed(Fighter *f)
{
    if ((((unsigned int)f->pressed) | ((unsigned int)f->buttons_buffered) |
         ((unsigned int)f->f71fc)) &
        0xF0) {
        return 1;
    }
    return 0;
}

char pl_boss_is_button_pair_pressed(Fighter *f, int a, int b)
{
    int m;

    m = a | b;
    if (((((unsigned int)f->pressed) | ((unsigned int)f->buttons_buffered) |
          ((unsigned int)f->f71fc)) &
         m) == m) {
        return 1;
    }
    if ((((unsigned int)f->held) & a) && (((unsigned int)f->pressed) & b)) {
        return 1;
    }
    if ((((unsigned int)f->held) & b) && (((unsigned int)f->pressed) & a)) {
        return 1;
    }
    return 0;
}

char pl_boss_check_pair_attacks(Fighter *f)
{
    if (pl_boss_is_button_pair_pressed(f, 0x400, 0x200)) {
        if (!pl_boss_get_grab_side(f)) {
            f->f7222 = 9;
        } else {
            f->f7222 = 10;
        }
        return 1;
    }
    if (pl_boss_is_button_pair_pressed(f, 0x400, 4)) {
        f->f7222 = 6;
        return 1;
    }
    if (pl_boss_is_button_pair_pressed(f, 0x200, 4)) {
        f->f7222 = 7;
        return 1;
    }
    return 0;
}

char pl_boss_check_button_attacks(Fighter *f)
{
    if (((unsigned int)f->pressed) & 0x400) {
        if (pl_boss_is_stick_pressed(f)) {
            f->f7222 = 3;
            return 1;
        } else if (pl_boss_is_opponent_close_ahead(f)) {
            f->f7222 = 8;
        } else {
            f->f7222 = 1;
            return 1;
        }
        return 1;
    }
    if (((unsigned int)f->pressed) & 0x200) {
        f->f7222 = 2;
        return 1;
    }
    if (((unsigned int)f->pressed) & 4) {
        if (!pl_boss_is_stick_pressed(f)) {
            f->f7222 = 4;
        } else {
            f->f7222 = 5;
        }
        return 1;
    }
    return 0;
}

void pl_end_action_reset(Fighter *f)
{
    f->step = f->step2 = f->f0c = f->f0d = f->ctrl = 0;
    pl_reset_pose(f);
    f->effect_flag_c = f->effect_flag_b = f->effect_flag_a = 0;
    pl_reset_combo_counter(f);
    f->f720a = f->state_limit = 0;
    pl_timer_disable(f);
    f->f71e0 = f->pos.y;
    f->f729c = 0.0f;
    f->record_id = 0;
    f->attack_rec = 0;
    f->move_slot = 0;
    f->move_class = 0;
    if (pl_boss_check_button_attacks(f)) {
        pl_change_state(f, 11, 0);
        return;
    }
    pl_change_state(f, 0, 0);
}

char pl_boss_check_state33_command(Fighter *f)
{
    if (f->f7204 == 2) {
        return 1;
    }
    return 0;
}
