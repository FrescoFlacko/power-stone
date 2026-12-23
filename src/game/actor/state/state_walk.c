/* @unit 0c093998-0c093d88 -macsave=1 */
#define OWN_fx_spawn_ground_burst
#define OWN_pl_held_item_release
#define OWN_pl_can_release_held_item
#define OWN_pl_should_walk
#define OWN_pl_has_item_action
#define OWN_pl_check_evade_input
#define OWN_g_cam_yaw16
#define OWN_g_players
#define OWN_hit_probe_step_max
#define OWN_pl_angle_to_target_pos
#define OWN_pl_button_jump_pressed
#define OWN_pl_change_state
#define OWN_pl_check_dual_button_input
#define OWN_pl_get_held_item_class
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
extern signed char pl_has_item_action(Fighter *f);
extern signed char pl_should_walk(Fighter *f);
extern signed char hit_probe_step_max(Fighter *f, float max, float *out);
extern int pl_no_ground(Fighter *f);
extern signed char pl_get_held_item_class(Fighter *f);
extern int pl_angle_to_target_pos(void *);
extern short g_cam_yaw16;
extern signed char pl_step_motion(Fighter *f);
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern void fx_spawn_ground_burst(Vec3 *pos, int n);
extern void pl_change_state(Fighter *f, int state, int arg);

void pl_state_walk_update(Fighter *f)
{
    int d;

    if (f->held_kind && pl_can_release_held_item(f)) {
        pl_held_item_release(f);
        pl_update_walk_motion(f);
    }
    if (pl_check_power_form_attack_input(f) && pl_start_power_form_attack(f)) {
        return;
    }
    if (pl_check_dual_button_input(f) && pl_try_dual_button_action(f)) {
        return;
    }
    if (pl_try_start_move(f)) {
        pl_change_state(f, 10, 0);
        return;
    }
    if (pl_check_evade_input(f)) {
        pl_start_item_action(f);
        return;
    }
    if (pl_button_jump_pressed(f)) {
        pl_change_state(f, 4, 0);
        return;
    }
    if (pl_has_item_action(f)) {
        pl_change_state(f, 31, 1);
        return;
    }
    if (!pl_should_walk(f)) {
        pl_change_state(f, 31, 0);
        return;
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
        if (++f->count_a > 10) {
            pl_change_state(f, 5, 6);
            return;
        }
    } else {
        f->count_a = 0;
        f->vel.y = 0.0f;
        f->acc.y = f->gravity;
        if (f->timer) {
            if (pl_get_held_item_class(f)) {
                d = (unsigned short)(f->target_yaw - f->rot.y);
                if (d & 0x8000) {
                    d |= 0xFFFF0000;
                }
                f->rot.y = (unsigned short)(f->rot.y + d / f->timer);
                if (--f->timer) {
                    pl_update_walk_motion(f);
                }
            } else {
                d = (unsigned short)(pl_angle_to_target_pos(f) - f->rot.y);
                if (d & 0x8000) {
                    d |= 0xFFFF0000;
                }
                f->rot.y = (unsigned short)(f->rot.y + d / f->timer);
                f->timer--;
            }
        } else {
            if (pl_get_held_item_class(f)) {
                f->rot.y = f->target_yaw;
            } else {
                f->rot.y = pl_angle_to_target_pos(f);
            }
        }
        if (f->held & 0xF0) {
            f->target_yaw = (unsigned short)(pl_stick_dir_angle(f) + g_cam_yaw16);
            pl_set_velocity_from_move_table(f, f->target_yaw);
            if (f->pressed & 0xF0) {
                if (pl_get_held_item_class(f)) {
                    f->timer = 10;
                    pl_update_walk_motion(f);
                } else {
                    f->timer = 6;
                }
            }
        } else if (!f->timer) {
            pl_change_state(f, 0, 0);
            return;
        }
    }
    if (pl_step_motion(f)) {
        pl_update_walk_motion(f);
    }
    pl_apply_velocity(f);
    if (f->held_kind == 0) {
        return;
    }
    if (f->count_c == 0) {
        if (f->surface_type == 2) {
            thunk_math_mat_get_translate(
                &g_players[f->slot].body[g_players[f->slot].power_form][18], &f->f727c);
            f->f727c.y = f->pos.y;
            fx_spawn_ground_burst(&f->f727c, 0);
        }
        snd_play_floor_footstep_se(f->slot, f->surface_type, 0);
        f->count_c = 32;
    }
    if (f->count_c == 16) {
        if (f->surface_type == 2) {
            thunk_math_mat_get_translate(
                &g_players[f->slot].body[g_players[f->slot].power_form][15], &f->f727c);
            f->f727c.y = f->pos.y;
            fx_spawn_ground_burst(&f->f727c, 0);
        }
        snd_play_floor_footstep_se(f->slot, f->surface_type, 1);
    }
    f->count_c--;
}
