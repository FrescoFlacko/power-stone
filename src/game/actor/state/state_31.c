/* @unit 0c095ef8-0c09632c -macsave=1 */
#define OWN_fx_spawn_ground_burst
#define OWN_pl_held_item_release
#define OWN_pl_can_release_held_item
#define OWN_pl_check_evade_input
#define OWN_g_cam_yaw16
#define OWN_g_players
#define OWN_hit_probe_step_max
#define OWN_math_cos_angle16
#define OWN_math_sin_angle16
#define OWN_pl_button_jump_pressed
#define OWN_pl_change_state
#define OWN_pl_check_dual_button_input
#define OWN_pl_no_ground
#define OWN_pl_step_motion
#define OWN_pl_try_start_move
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"

extern Fighter g_players[2];
extern signed char pl_can_release_held_item(Fighter *f);
extern void pl_held_item_release(Fighter *f);
extern signed char pl_check_dual_button_input(Fighter *f);
extern int pl_try_start_move(Fighter *f);
extern signed char pl_check_evade_input(Fighter *f);
extern int pl_button_jump_pressed(Fighter *f);
extern signed char pl_is_running_at_vault_obj(Fighter *f);
extern signed char hit_probe_step_max(Fighter *f, float max, float *out);
extern int pl_no_ground(Fighter *f);
extern short g_cam_yaw16;
extern signed char pl_step_motion(Fighter *f);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern void fx_spawn_ground_burst(Vec3 *pos, int n);
extern void pl_change_state(Fighter *f, int state, int arg);

void pl_state31_update(Fighter *f)
{
    int d;

    if (f->held_kind && pl_can_release_held_item(f)) {
        pl_held_item_release(f);
        pl_start_run_motion(f);
    }
    if (pl_check_power_form_attack_input(f) && pl_start_power_form_attack(f)) {
        return;
    }
    if (pl_check_dual_button_input(f) && pl_try_dual_button_action(f)) {
        return;
    }
    if (pl_try_start_move(f)) {
        pl_change_state(f, 10, 2);
        return;
    }
    if (pl_check_evade_input(f)) {
        pl_start_item_action(f);
        return;
    }
    if (pl_button_jump_pressed(f)) {
        pl_change_state(f, 5, 2);
        return;
    }
    if (pl_is_running_at_vault_obj(f)) {
        if (--f->count_a == 0) {
            f->f7243 = 5;
            pl_change_state(f, 17, 0);
            return;
        }
    } else {
        f->count_a = 5;
    }
    if (hit_probe_step_max(f, 60.0f, &f->move_speed) == 2) {
        if (--f->f7243 == 0) {
            f->pos.y += f->move_speed;
            f->f7243 = 4;
        }
    } else {
        f->f7243 = 4;
    }
    if (pl_no_ground(f)) {
        pl_apply_acceleration(f);
    } else {
        f->vel.y = 0.0f;
        f->acc.y = f->gravity;
        if (!(f->held & 0xF0)) {
            f->rot.y = f->target_yaw;
            if (f->count_b) {
                pl_change_state(f, 0, 0);
            } else {
                pl_set_run_velocity(f);
                pl_change_state(f, 32, 0);
            }
            return;
        }
        if (!f->count_b) {
            if (f->held & 0xF0) {
                f->target_yaw = (unsigned short)(pl_stick_dir_angle(f) + g_cam_yaw16 - f->rot.y);
            }
            if (f->target_yaw & 0x8000) {
                f->target_yaw |= 0xFFFF0000;
            }
            if (f->target_yaw <= -3640) {
                f->rot.y -= 3640;
            } else if (f->target_yaw >= 3640) {
                f->rot.y += 3640;
            } else {
                f->rot.y += f->target_yaw / 2;
            }
            f->rot.y &= 0xFFFF;
        }
    }
    if (f->count_b) {
        d = (unsigned short)(f->target_yaw - f->rot.y);
        if (d & 0x8000) {
            d |= 0xFFFF0000;
        }
        f->vel.x = math_cos_angle16(-f->target_yaw + 0x14000) * 4.0f;
        f->vel.z = math_sin_angle16(-f->target_yaw + 0x14000) * 4.0f;
        f->rot.y = (unsigned short)(f->rot.y + d / f->count_b);
        if (--f->count_b == 0) {
            pl_start_run_motion(f);
        }
    } else {
        if (f->held & 0xF0) {
            f->target_yaw = (unsigned short)(pl_stick_dir_angle(f) + g_cam_yaw16);
        }
        pl_set_run_velocity(f);
    }
    if (f->count_c == 0) {
        if (f->surface_type == 2) {
            thunk_math_mat_get_translate(
                &g_players[f->slot].body[g_players[f->slot].power_form][15], &f->f727c);
            f->f727c.y = f->pos.y;
            fx_spawn_ground_burst(&f->f727c, 0);
        }
        snd_play_floor_footstep_se(f->slot, f->surface_type, 0);
        f->count_c = 36;
    }
    if (f->count_c == 18) {
        if (f->surface_type == 2) {
            thunk_math_mat_get_translate(
                &g_players[f->slot].body[g_players[f->slot].power_form][18], &f->f727c);
            f->f727c.y = f->pos.y;
            fx_spawn_ground_burst(&f->f727c, 0);
        }
        snd_play_floor_footstep_se(f->slot, f->surface_type, 1);
    }
    f->count_c--;
    pl_step_motion(f);
    pl_apply_velocity(f);
}
