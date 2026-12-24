/* @unit 0c0942dc-0c09468c */
/* The states sidestep (7) and item guard (9). */

#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern void fx_spawn_player_afterimage(int slot, int arg);
extern signed char hit_calc_step_up_height(Fighter *p, float arg, float *out);

/* State 7, phase 0: side hop around the opponent */
void pl_state07_phase0(Fighter *fighter)
{
    fighter->rot.y = pl_angle_to_opponent(fighter);
    pl_step_motion(fighter);
    switch ((fighter->motion_bank << 8) + fighter->motion_id) {
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_A):
        if (fighter->motion_frame == 15) {
            snd_play_floor_step_se(fighter->slot, fighter->surface_type);
        }
        break;
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_B):
        if (fighter->motion_frame == 15) {
            snd_play_floor_step_se(fighter->slot, fighter->surface_type);
        }
        break;
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_C):
        if (fighter->motion_frame == 10) {
            snd_play_floor_step_se(fighter->slot, fighter->surface_type);
        }
        break;
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_D):
        if (fighter->motion_frame == 10) {
            snd_play_floor_step_se(fighter->slot, fighter->surface_type);
        }
        break;
    }
    switch (fighter->step2) {
    case 0:
        if (pl_no_ground(fighter)) {
            pl_apply_gravity(fighter);
        } else {
            fighter->vel.y = 0.0f;
        }
        if (--fighter->timer > 0) {
            pl_apply_velocity(fighter);
            pl_apply_acceleration(fighter);
        } else if (pl_no_ground(fighter)) {
            pl_start_motion(fighter, MOT_BANK_BASIC, MOT_FALL_AFTER_MOVE);
            fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
            fighter->vel.x = fighter->vel.z = 0.0f;
            fighter->acc.x = fighter->acc.z = 0.0f;
            fighter->step2++;
        } else {
            fighter->vel.x = fighter->vel.z = fighter->vel.y = 0.0f;
            fighter->acc.x = fighter->acc.z = fighter->acc.y = 0.0f;
            pl_end_action_choose_state(fighter);
        }
        break;
    case 1:
        pl_apply_gravity(fighter);
        pl_apply_velocity(fighter);
        pl_step_motion(fighter);
        if (fighter->vel.y < 0.0f && pl_landed(fighter, 0.0f)) {
            pl_end_action_choose_state(fighter);
        }
        break;
    }
    if (fighter->motion_frame == 1) {
        fx_spawn_player_afterimage(fighter->slot, 1);
    }
}

/* State 7, phase 1: circles around the opponent */
void pl_state07_phase1(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (fighter->motion_frame == 5) {
        snd_play_floor_step_se(fighter->slot, fighter->surface_type);
    }
    if (hit_calc_step_up_height(fighter, 60.0f, &fighter->step_up_height) == 2) {
        fighter->pos.y += fighter->step_up_height;
    }
    if (fighter->timer-- != 0) {
        fighter->rot.y = pl_angle_to_opponent(fighter);
        fighter->target_yaw = (fighter->rot.y + (*(short *)&fighter->aim_angle)) & ANGLE_MASK;
        fighter->pos.x +=
            math_cos_angle16(HEADING_BASE - fighter->target_yaw) * fighter->move_speed;
        fighter->pos.z +=
            math_sin_angle16(HEADING_BASE - fighter->target_yaw) * fighter->move_speed;
    } else {
        pl_end_action_choose_state(fighter);
        return;
    }
    if (fighter->motion_frame == 1) {
        fx_spawn_player_afterimage(fighter->slot, 1);
    }
}

/* Sidestep: step dispatcher. */
void pl_state07_update(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_state07_phase0(fighter);
        break;
    case 1:
        pl_state07_phase1(fighter);
        break;
    }
}

/* State 9, phase 0: starts the hit hold motion */
void pl_state09_phase0(Fighter *fighter)
{
    if (fighter->ground_mode != GROUND_AIR) {
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_GUARD_BLOCK_NEXT);
    } else {
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_GUARD_BLOCK_AIR_NEXT);
    }
    fighter->count_a = 20;
    fighter->motion_dirty_a = 0;
    fighter->motion_dirty_b = 6;
    fighter->step++;
}

/* State 9, phase 1: waits until the attack is over */
void pl_state09_phase1(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (fighter->count_a) {
        fighter->count_a--;
    }
    if (!fighter->opponent->record_id && !fighter->count_a) {
        pl_end_action_choose_state(fighter);
    }
}

/* Item guard: slides back, then waits for the end of the attack. */
void pl_state09_update(Fighter *fighter)
{
    if (fighter->timer) {
        pl_apply_velocity(fighter);
        pl_apply_acceleration(fighter);
        fighter->timer--;
    }
    switch (fighter->step) {
    case 0:
        pl_state09_phase0(fighter);
        break;
    case 1:
        pl_state09_phase1(fighter);
        break;
    }
}
