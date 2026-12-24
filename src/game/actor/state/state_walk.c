/* @unit 0c093998-0c093d88 -macsave=1 */
/* The state walk (2). */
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
#include "../include/ps1_constants.h"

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

/* Walk. It looks for something else to do first, like idle. Then it climbs steps up to 60 units and becomes a jump
   after 10 frames without ground. Without an item the fighter keeps facing the opponent and walks sideways; with
   an item it turns into the direction it walks. The footsteps are only played with an item in the hands. */
void pl_state_walk_update(Fighter *fighter)
{
    int diff;

    if (fighter->held_kind && pl_can_release_held_item(fighter)) {
        pl_held_item_release(fighter);
        pl_update_walk_motion(fighter);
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
    if (pl_check_evade_input(fighter)) {
        pl_start_item_action(fighter);
        return;
    }
    if (pl_button_jump_pressed(fighter)) {
        pl_change_state(fighter, PL_STATE_JUMP_START, 0);
        return;
    }
    if (pl_has_item_action(fighter)) {
        pl_change_state(fighter, PL_STATE_RUN, 1);
        return;
    }
    if (!pl_should_walk(fighter)) {
        pl_change_state(fighter, PL_STATE_RUN, 0);
        return;
    }
    if (hit_probe_step_max(fighter, 60.0f, &fighter->move_speed) == 2) {
        if (--fighter->step_up_timer == 0) {
            fighter->pos.y += fighter->move_speed;
            fighter->step_up_timer = 4;
        }
    } else {
        fighter->step_up_timer = 4;
    }
    if (pl_no_ground(fighter)) {
        pl_apply_acceleration(fighter);
        if (++fighter->count_a > 10) {
            pl_change_state(fighter, PL_STATE_JUMP, JUMP_FALL);
            return;
        }
    } else {
        fighter->count_a = 0;
        fighter->vel.y = 0.0f;
        fighter->acc.y = fighter->gravity;
        if (fighter->timer) {
            if (pl_get_held_item_class(fighter)) {
                diff = (unsigned short)(fighter->target_yaw - fighter->rot.y);
                if (diff & ANGLE_SIGN) {
                    diff |= ANGLE_SIGN_EXT;
                }
                fighter->rot.y = (unsigned short)(fighter->rot.y + diff / fighter->timer);
                if (--fighter->timer) {
                    pl_update_walk_motion(fighter);
                }
            } else {
                diff = (unsigned short)(pl_angle_to_target_pos(fighter) - fighter->rot.y);
                if (diff & ANGLE_SIGN) {
                    diff |= ANGLE_SIGN_EXT;
                }
                fighter->rot.y = (unsigned short)(fighter->rot.y + diff / fighter->timer);
                fighter->timer--;
            }
        } else {
            if (pl_get_held_item_class(fighter)) {
                fighter->rot.y = fighter->target_yaw;
            } else {
                fighter->rot.y = pl_angle_to_target_pos(fighter);
            }
        }
        if (fighter->held & BTN_DIRS) {
            fighter->target_yaw = (unsigned short)(pl_stick_dir_angle(fighter) + g_cam_yaw16);
            pl_set_velocity_from_move_table(fighter, fighter->target_yaw);
            if (fighter->pressed & BTN_DIRS) {
                if (pl_get_held_item_class(fighter)) {
                    fighter->timer = 10;
                    pl_update_walk_motion(fighter);
                } else {
                    fighter->timer = 6;
                }
            }
        } else if (!fighter->timer) {
            pl_change_state(fighter, PL_STATE_IDLE, 0);
            return;
        }
    }
    if (pl_step_motion(fighter)) {
        pl_update_walk_motion(fighter);
    }
    pl_apply_velocity(fighter);
    if (fighter->held_kind == 0) {
        return;
    }
    if (fighter->count_c == 0) {
        if (fighter->surface_type == 2) {
            thunk_math_mat_get_translate(
                &g_players[fighter->slot].body[g_players[fighter->slot].power_form][18],
                &fighter->work_pos);
            fighter->work_pos.y = fighter->pos.y;
            fx_spawn_ground_burst(&fighter->work_pos, 0);
        }
        snd_play_floor_footstep_se(fighter->slot, fighter->surface_type, 0);
        fighter->count_c = 32;
    }
    if (fighter->count_c == 16) {
        if (fighter->surface_type == 2) {
            thunk_math_mat_get_translate(
                &g_players[fighter->slot].body[g_players[fighter->slot].power_form][15],
                &fighter->work_pos);
            fighter->work_pos.y = fighter->pos.y;
            fx_spawn_ground_burst(&fighter->work_pos, 0);
        }
        snd_play_floor_footstep_se(fighter->slot, fighter->surface_type, 1);
    }
    fighter->count_c--;
}
