/* @unit 0c095ef8-0c09632c -macsave=1 */
/* The state run (31). */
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
#include "../include/ps1_constants.h"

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

/* Run. It first looks for something else to do, in this order: power attack, throw or grab, attack, sidestep,
   jump, and the vault after 5 frames against an object. Then it climbs steps up to 60 units, turns at most 20
   degrees a frame toward the stick, and plays the footsteps (with splashes in water). Letting go of the stick
   leads to the stop, or directly to idle in the first 8 frames. */
void pl_state31_update(Fighter *fighter)
{
    int diff;

    if (fighter->held_kind && pl_can_release_held_item(fighter)) {
        pl_held_item_release(fighter);
        pl_start_run_motion(fighter);
    }
    if (pl_check_power_form_attack_input(fighter) && pl_start_power_form_attack(fighter)) {
        return;
    }
    if (pl_check_dual_button_input(fighter) && pl_try_dual_button_action(fighter)) {
        return;
    }
    if (pl_try_start_move(fighter)) {
        pl_change_state(fighter, PL_STATE_ATTACK, MOVE_CLASS_RUN);
        return;
    }
    if (pl_check_evade_input(fighter)) {
        pl_start_item_action(fighter);
        return;
    }
    if (pl_button_jump_pressed(fighter)) {
        pl_change_state(fighter, PL_STATE_JUMP, JUMP_FROM_RUN);
        return;
    }
    if (pl_is_running_at_vault_obj(fighter)) {
        if (--fighter->count_a == 0) {
            fighter->step_up_timer = 5;
            pl_change_state(fighter, PL_STATE_VAULT, 0);
            return;
        }
    } else {
        fighter->count_a = 5;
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
    } else {
        fighter->vel.y = 0.0f;
        fighter->acc.y = fighter->gravity;
        if (!(fighter->held & BTN_DIRS)) {
            fighter->rot.y = fighter->target_yaw;
            if (fighter->count_b) {
                pl_change_state(fighter, PL_STATE_IDLE, 0);
            } else {
                pl_set_run_velocity(fighter);
                pl_change_state(fighter, PL_STATE_RUN_STOP, 0);
            }
            return;
        }
        if (!fighter->count_b) {
            if (fighter->held & BTN_DIRS) {
                fighter->target_yaw =
                    (unsigned short)(pl_stick_dir_angle(fighter) + g_cam_yaw16 - fighter->rot.y);
            }
            if (fighter->target_yaw & ANGLE_SIGN) {
                fighter->target_yaw |= ANGLE_SIGN_EXT;
            }
            if (fighter->target_yaw <= -ANGLE_20) {
                fighter->rot.y -= ANGLE_20;
            } else if (fighter->target_yaw >= ANGLE_20) {
                fighter->rot.y += ANGLE_20;
            } else {
                fighter->rot.y += fighter->target_yaw / 2;
            }
            fighter->rot.y &= ANGLE_MASK;
        }
    }
    if (fighter->count_b) {
        diff = (unsigned short)(fighter->target_yaw - fighter->rot.y);
        if (diff & ANGLE_SIGN) {
            diff |= ANGLE_SIGN_EXT;
        }
        fighter->vel.x = math_cos_angle16(-fighter->target_yaw + HEADING_BASE) * 4.0f;
        fighter->vel.z = math_sin_angle16(-fighter->target_yaw + HEADING_BASE) * 4.0f;
        fighter->rot.y = (unsigned short)(fighter->rot.y + diff / fighter->count_b);
        if (--fighter->count_b == 0) {
            pl_start_run_motion(fighter);
        }
    } else {
        if (fighter->held & BTN_DIRS) {
            fighter->target_yaw = (unsigned short)(pl_stick_dir_angle(fighter) + g_cam_yaw16);
        }
        pl_set_run_velocity(fighter);
    }
    if (fighter->count_c == 0) {
        if (fighter->surface_type == 2) {
            thunk_math_mat_get_translate(
                &g_players[fighter->slot].body[g_players[fighter->slot].power_form][15],
                &fighter->work_pos);
            fighter->work_pos.y = fighter->pos.y;
            fx_spawn_ground_burst(&fighter->work_pos, 0);
        }
        snd_play_floor_footstep_se(fighter->slot, fighter->surface_type, 0);
        fighter->count_c = 36;
    }
    if (fighter->count_c == 18) {
        if (fighter->surface_type == 2) {
            thunk_math_mat_get_translate(
                &g_players[fighter->slot].body[g_players[fighter->slot].power_form][18],
                &fighter->work_pos);
            fighter->work_pos.y = fighter->pos.y;
            fx_spawn_ground_burst(&fighter->work_pos, 0);
        }
        snd_play_floor_footstep_se(fighter->slot, fighter->surface_type, 1);
    }
    fighter->count_c--;
    pl_step_motion(fighter);
    pl_apply_velocity(fighter);
}
