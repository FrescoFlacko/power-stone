/* @unit 0c091184-0c0921bc @fill 00 -macsave=1 -extra=a=400 */
/* Hit reactions 18 to 27: stuck in the ground, knocked off a climb, a wall or a bar, wall bounce, held by a
   special, flattened. The other reactions are in hitreact_00_to_16.c and hitreact_dispatch.c. */
#include "game/game.h"
#include "../include/ps1_constants.h"

typedef struct {
    char p0[6];
    unsigned char f6; /* 0x06 */
} HitEntry;
extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern void pl_start_motion(Fighter *, int, int);
extern signed char pl_step_motion(Fighter *);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern char pl_landed(void *);
extern void pl_apply_velocity(Fighter *);
extern void pl_apply_acceleration(Fighter *);
extern void pl_apply_motion_translation(Fighter *);
extern void pl_change_state(Fighter *, int, int);
extern void pl_end_action_choose_state(Fighter *);
extern void cam_set_shake_ramp(int, int);
extern void snd_play_side_se(int, int);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern void pl_spawn_floor_impact(void *);
extern void pl_clear_status_timer(void *);
extern void hit_apply_record_extras(void *);
extern void pl_hitreact_calc_launch_velocity(void *);
extern void pl_hitreact_start_ground_motion(void *);
extern char pl_hitreact_return_zero_stub(void *);
extern char pl_start_knockback_reaction(void *);
extern int game_is_battle_active(void);
extern void fx_spawn_falling_sprite_kind85(Vec3 *, int);
extern void fx_spawn_hitreact_rubble(GameObject *);
extern int math_angle_between_points_xz(Vec3 *, Vec3 *);
extern int pl_stick_dir_angle(Fighter *);
extern void pl_reset_pose(Fighter *);
extern void pl_hitreact_start_vibration(void *);
extern void pl_set_power_form_off(Fighter *);
extern void pl_setup_return_zero(void *);
extern short g_cam_yaw16;
extern signed char k_hitreact23_motions[];
extern signed char k_hitreact00_times_ground[3][6];
extern void (*g_hit_reaction_tab[])(Fighter *);

/* Hit reaction 18, phase 0: stuck 100 units in the ground */
void pl_hitreact_18_phase0(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_COMMON, MOT_STUCK);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->hit_b = 64;
    fighter->ground_mode = GROUND_STAND;
    fighter->timer = 180;
    fighter->input_buffer[0] = 30;
    fighter->pos.y -= 100.0f;
    fighter->step2++;
}

/* Hit reaction 18, phase 1: waits 180 frames, then jumps out */
void pl_hitreact_18_phase1(Fighter *fighter)
{
    pl_step_motion(fighter);
    fighter->hit_b = 64;
    if (--fighter->timer == 0) {
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_STUCK_JUMP_OUT);
        fighter->vel.y = 12.299999f;
        fighter->acc.y = -0.94f;
        fighter->vel.x = math_cos_angle16(-fighter->rot.y + HEADING_BASE) * 200.0f / 26.0f;
        fighter->vel.z = math_sin_angle16(-fighter->rot.y + HEADING_BASE) * 200.0f / 26.0f;
        fighter->acc.x = fighter->acc.z = 0.0f;
        fighter->ground_mode = GROUND_AIR;
        fighter->timer = 6;
        fighter->step2++;
    }
}

/* Hit reaction 18, phase 2: flight and landing */
void pl_hitreact_18_phase2(Fighter *fighter)
{
    if (fighter->timer != 0) {
        pl_step_motion(fighter);
        fighter->timer--;
    } else {
        if (fighter->vel.y < 0.0f && pl_landed(fighter)) {
            pl_change_state(fighter, PL_STATE_LAND, 0);
            return;
        }
        pl_apply_velocity(fighter);
        pl_apply_acceleration(fighter);
        pl_step_motion(fighter);
    }
}

/* Hit reaction 18: phase dispatcher */
void pl_hitreact_18_update(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_hitreact_18_phase0(fighter);
        break;
    case 1:
        pl_hitreact_18_phase1(fighter);
        break;
    case 2:
        pl_hitreact_18_phase2(fighter);
        break;
    }
}

/* Hit reaction 19, phase 0: held in the air */
void pl_hitreact_19_phase0(Fighter *fighter)
{
    fighter->special_flag = PUSH_OFF;
    pl_start_motion(fighter, MOT_BANK_COMMON, MOT_OFF_CLIMB);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->ground_mode = GROUND_AIR;
    fighter->timer = 0;
    fighter->vel.x = fighter->vel.z = fighter->vel.y = fighter->acc.x = fighter->acc.z =
        fighter->acc.y = 0.0f;
    fighter->step2++;
}

/* Hit reaction 19, phase 1: timed push, fall and first bounce */
void pl_hitreact_19_phase1(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (fighter->timer < 60) {
        fighter->special_flag = PUSH_OFF;
    }
    switch (fighter->timer++) {
    case 44:
        fighter->vel.x = math_cos_angle16(HEADING_BACK - fighter->rot.y) * 5.7099996f;
        fighter->vel.z = math_sin_angle16(HEADING_BACK - fighter->rot.y) * 5.7099996f;
        break;
    case 52:
        fighter->acc.y = -2.5f;
        break;
    case 65:
        fighter->vel.x = fighter->vel.z = 0.0f;
        break;
    }
    if (fighter->vel.y < 0.0f && pl_landed(fighter)) {
        cam_set_shake_ramp(5, 5);
        fighter->vel.y = 16.0f;
        fighter->acc.y = -2.0f;
        fighter->vel.x = fighter->vel.z = 0.0f;
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_HIT_LYING_BACK);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->ground_mode = GROUND_LYING;
        pl_spawn_floor_impact(fighter);
        pl_clear_status_timer(fighter);
        if (fighter->surface_type != 2) {
            fx_spawn_falling_sprite_kind85(&fighter->pos, fighter->rot.y);
        }
        fighter->step2++;
    }
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
}

/* Hit reaction 19, phase 2: second landing */
void pl_hitreact_19_phase2(Fighter *fighter)
{
    if (fighter->vel.y < 0.0f && pl_landed(fighter)) {
        cam_set_shake_ramp(5, 5);
        pl_change_state(fighter, PL_STATE_DOWN, 0);
        return;
    }
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    pl_step_motion(fighter);
}

/* Hit reaction 19, phase 3: waits, then state 13 */
void pl_hitreact_19_phase3(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        pl_change_state(fighter, PL_STATE_STUN, 0);
    }
}

/* Hit reaction 19: phase dispatcher. */
void pl_hitreact_19_update(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_hitreact_19_phase0(fighter);
        break;
    case 1:
        pl_hitreact_19_phase1(fighter);
        break;
    case 2:
        pl_hitreact_19_phase2(fighter);
        break;
    case 3:
        pl_hitreact_19_phase3(fighter);
        break;
    }
}

/* Hit reaction 20, phase 0: held in the air */
void pl_hitreact_20_phase0(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_COMMON, MOT_OFF_HANG);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->ground_mode = GROUND_AIR;
    fighter->timer = 75;
    fighter->step2++;
}

/* Hit reaction 20, phase 1: waits 75 frames, then falls */
void pl_hitreact_20_phase1(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (--fighter->timer == 0) {
        fighter->acc.y = -2.5f;
        fighter->step2++;
    }
}

/* Hit reaction 20, phase 2: fall and first bounce */
void pl_hitreact_20_phase2(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (pl_landed(fighter)) {
        cam_set_shake_ramp(5, 5);
        fighter->vel.y = 16.0f;
        fighter->acc.y = -2.0f;
        fighter->vel.z = 0.0f;
        fighter->vel.x = 0.0f;
        fighter->acc.z = 0.0f;
        fighter->acc.x = 0.0f;
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_HIT_LYING_BACK);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->ground_mode = GROUND_LYING;
        pl_spawn_floor_impact(fighter);
        pl_clear_status_timer(fighter);
        if (fighter->surface_type != 2) {
            fx_spawn_falling_sprite_kind85(&fighter->pos, fighter->rot.y);
        }
        fighter->step2++;
    }
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
}

/* Hit reaction 20, phase 3: second landing */
void pl_hitreact_20_phase3(Fighter *fighter)
{
    if (fighter->vel.y < 0.0f && pl_landed(fighter)) {
        cam_set_shake_ramp(5, 5);
        pl_change_state(fighter, PL_STATE_DOWN, 0);
        return;
    }
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    pl_step_motion(fighter);
}

/* Hit reaction 20, phase 4: waits, then state 13 */
void pl_hitreact_20_phase4(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        pl_change_state(fighter, PL_STATE_STUN, 0);
    }
}

/* Hit reaction 20: phase dispatcher. */
void pl_hitreact_20_update(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_hitreact_20_phase0(fighter);
        break;
    case 1:
        pl_hitreact_20_phase1(fighter);
        break;
    case 2:
        pl_hitreact_20_phase2(fighter);
        break;
    case 3:
        pl_hitreact_20_phase3(fighter);
        break;
    case 4:
        pl_hitreact_20_phase4(fighter);
        break;
    }
}

/* Hit reaction 21, phase 0: launched away from the hit source */
void pl_hitreact_21_phase0(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_COMMON, MOT_RUBBLE);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->ground_mode = GROUND_AIR;
    if (((Fighter *)fighter->attacker) != 0) {
        fighter->rot.y =
            (math_angle_between_points_xz(&fighter->pos, &((Fighter *)fighter->attacker)->pos) +
             ANGLE_180) &
            ANGLE_MASK;
    } else {
        fighter->rot.y = (fighter->rot.y + ANGLE_180) & ANGLE_MASK;
    }
    fighter->vel.x = math_cos_angle16(-fighter->rot.y + HEADING_BASE) * 4.0f;
    fighter->vel.z = math_sin_angle16(-fighter->rot.y + HEADING_BASE) * 4.0f;
    fighter->acc.x = fighter->acc.z = 0.0f;
    fighter->vel.y = 25.0f;
    fighter->acc.y = -1.1999999f;
    fighter->timer = 0;
    fx_spawn_hitreact_rubble((GameObject *)fighter);
    snd_play_side_se(fighter->slot, 40);
    fighter->step2++;
}

/* The player can steer the flight: turns up to 45 degrees toward the stick and sets the speed to 4. */
void pl_hitreact_21_stick_vector(Fighter *fighter)
{
    int diff;

    if (((unsigned int)fighter->held) & BTN_DIRS) {
        diff = (unsigned short)(pl_stick_dir_angle(fighter) + g_cam_yaw16);
        diff = (diff - fighter->rot.y) & ANGLE_MASK;
        if (diff & ANGLE_SIGN) {
            diff |= ANGLE_SIGN_EXT;
        }
        if (diff <= -ANGLE_45) {
            fighter->rot.y -= ANGLE_45;
        } else if (diff >= ANGLE_45) {
            fighter->rot.y += ANGLE_45;
        } else {
            fighter->rot.y += diff / 2;
        }
        fighter->rot.y &= ANGLE_MASK;
        fighter->vel.x = math_cos_angle16(-fighter->rot.y + HEADING_BASE) * 4.0f;
        fighter->vel.z = math_sin_angle16(-fighter->rot.y + HEADING_BASE) * 4.0f;
    }
}

/* Hit reaction 21, phase 1: flies to the first landing and bounces. */
void pl_hitreact_21_phase1(Fighter *fighter)
{
    if (pl_step_motion(fighter) && fighter->timer == 0) {
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_RUBBLE_FLIGHT);
        fighter->timer++;
    }
    if (fighter->vel.y < 0.0f && pl_landed(fighter)) {
        cam_set_shake_ramp(5, 5);
        fighter->vel.y = 15.0f;
        fighter->acc.y = -1.0f;
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_RUBBLE_BOUNCE);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->timer = 0;
        pl_hitreact_21_stick_vector(fighter);
        fighter->ground_mode = GROUND_AIR;
        fighter->step2++;
    }
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
}

/* Hit reaction 21, phase 2: a second, lower bounce, then the slide. */
void pl_hitreact_21_phase2(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (fighter->vel.y < 0.0f && pl_landed(fighter)) {
        if (++fighter->timer <= 1) {
            fighter->ground_mode = GROUND_AIR;
            fighter->vel.y = -(fighter->timer * 5.0f) + 15.0f;
            pl_start_motion(fighter, MOT_BANK_COMMON, MOT_RUBBLE_BOUNCE);
            pl_hitreact_21_stick_vector(fighter);
        } else {
            pl_start_motion(fighter, MOT_BANK_COMMON, MOT_BOUNCE_BACK);
            fighter->ground_mode = GROUND_LYING;
            fighter->step2++;
        }
    }
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
}

/* Hit reaction 21, phase 3: waits, then lies down */
void pl_hitreact_21_phase3(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        pl_change_state(fighter, PL_STATE_DOWN, 0);
    }
}

/* Hit reaction 21: phase dispatcher. */
void pl_hitreact_21_update(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_hitreact_21_phase0(fighter);
        break;
    case 1:
        pl_hitreact_21_phase1(fighter);
        break;
    case 2:
        pl_hitreact_21_phase2(fighter);
        break;
    case 3:
        pl_hitreact_21_phase3(fighter);
        break;
    }
}

/* Hit reaction 22, phase 0: sticks to the wall, then falls */
void pl_hitreact_22_phase0(Fighter *fighter)
{
    if (fighter->timer != 0) {
        fighter->timer--;
        if (fighter->count_a) {
            pl_step_motion(fighter);
        }
        fighter->count_a--;
    } else {
        pl_step_motion(fighter);
        if (!pl_hitreact_return_zero_stub(fighter)) {
            if (fighter->vel.y < 0.0f && pl_landed(fighter)) {
                pl_start_motion(fighter, MOT_BANK_COMMON, MOT_WALL_FALL);
                fighter->step2++;
                return;
            }
            pl_apply_velocity(fighter);
            pl_apply_acceleration(fighter);
        }
    }
}

/* Hit reaction 22, phase 1: waits for the motion, then lies down. */
void pl_hitreact_22_phase1(Fighter *fighter)
{
    pl_apply_motion_translation(fighter);
    if (pl_step_motion(fighter)) {
        pl_clear_status_timer(fighter);
        pl_change_state(fighter, PL_STATE_DOWN, 0);
    }
}

/* Hit reaction 22: phase dispatcher; the fighter cannot be hit meanwhile. */
void pl_hitreact_22_update(Fighter *fighter)
{
    fighter->hit_on[1] = 1;
    switch (fighter->step2) {
    case 0:
        pl_hitreact_22_phase0(fighter);
        break;
    case 1:
        pl_hitreact_22_phase1(fighter);
        break;
    }
}

/* Held by a special, phase 0: picks the motion. The record gives a number for a hit from the front or the back (1
   to 4), or a fixed pose: 0 by side, 98 facing away from the opponent, 99 held, 96 and 97 other holds. */
void pl_hitreact_23_phase0(Fighter *fighter)
{
    int motion;

    fighter->timer = 120;
    switch (((HitEntry *)fighter->recv_rec)->f6) {
    case 0:
        pl_start_motion(fighter, 2, k_hitreact23_motions[fighter->hit_side]);
        fighter->hit_a = 0;
        fighter->hit_b = 10;
        fighter->step2++;
        break;
    case 98:
        pl_start_motion(fighter, MOT_BANK_COMMON, 15);
        fighter->hit_a = 0;
        fighter->hit_b = 10;
        fighter->rot.y = fighter->opponent->rot.y;
        fighter->timer = 150;
        fighter->step2++;
        break;
    case 99:
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_STUN);
        fighter->step2 = 2;
        fighter->hit_on[1] = 1;
        break;
    case 96:
        motion = 15;
    st:
        pl_start_motion(fighter, 2, motion);
        fighter->step2 = 2;
        break;
    case 97:
        motion = 13;
        goto st;
    default:
        if (fighter->ground_mode != GROUND_AIR) {
            motion = k_hitreact00_times_ground[fighter->hit_side]
                                              [((HitEntry *)fighter->recv_rec)->f6 - 1];
        } else {
            thunk_math_mat_get_translate(
                &PLAYER(fighter->slot)->body[PLAYER(fighter->slot)->power_form][2], &fighter->pos);
            switch (((HitEntry *)fighter->recv_rec)->f6) {
            case 1:
            default:
                motion = 96;
                break;
            case 2:
                motion = 128;
                break;
            case 3:
                motion = 112;
                break;
            case 4:
                motion = 112;
                break;
            }
        }
        pl_start_motion(fighter, 2, motion);
        if (0U) { /* no effect: steers SHC's registers */
        }
        fighter->step2 = 2;
        break;
    }
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
}

/* Held by a special, phase 1: until the time is up or the opponent leaves the special, then launched without
   recovery. */
void pl_hitreact_23_phase1(Fighter *fighter)
{
    pl_step_motion(fighter);
    fighter->hit_a = 0;
    fighter->hit_b = 10;
    if (--fighter->timer == 0 || fighter->opponent->state_id != PL_STATE_SPECIAL) {
        fighter->hit_reaction_id = HITREACT_LAUNCH_HARD;
        fighter->step2 = fighter->step3 = 0;
    }
}

/* Held by a special, phase 2: the special decides when it ends. Kraken's victims just get free, all others are launched when the time is up. */
void pl_hitreact_23_phase2(Fighter *fighter)
{
    if (fighter->opponent->chara != CHARA_ROUGE) {
        if (!game_is_battle_active()) {
            pl_end_action_choose_state(fighter);
            return;
        }
    } else {
        fighter->hit_on[1] = 1;
    }
    if (fighter->opponent->chara != CHARA_KRAKEN) {
        pl_step_motion(fighter);
        if (--fighter->timer == 0) {
            fighter->hit_reaction_id = HITREACT_LAUNCH;
            fighter->step2 = fighter->step3 = 0;
        }
    } else {
        pl_step_motion(fighter);
        if (--fighter->timer == 0 || fighter->opponent->state_id != PL_STATE_SPECIAL) {
            pl_end_action_choose_state(fighter);
        }
    }
}

/* Hit reactions 23, 25 and 26: phase dispatcher. */
void pl_hitreact_23_25_26_update(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_hitreact_23_phase0(fighter);
        break;
    case 1:
        pl_hitreact_23_phase1(fighter);
        break;
    case 2:
        pl_hitreact_23_phase2(fighter);
        break;
    }
}

/* Hit reaction 24: is squashed flat, stays so for 60 frames, springs back past its size and lies down. */
void pl_hitreact_24_update(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        cam_set_shake_ramp(10, 10);
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_DOWN_FRONT);
        fighter->count_c = 60;
        fighter->scale.x = 1.3f;
        fighter->scale.y = 0.099999994f;
        fighter->scale.z = 1.3f;
        fighter->step2++;
        break;
    case 2:
        fighter->scale.x -= 0.099999994f;
        fighter->scale.y = 0.099999994f;
        fighter->scale.z -= 0.099999994f;
        if (--fighter->count_c == 0) {
            fighter->count_c = 5;
            snd_play_side_se(fighter->slot, SE_SPRING_BACK);
            fighter->step2++;
        }
        break;
    case 3:
        fighter->scale.x = 1.0f;
        fighter->scale.y += 0.29999998f;
        fighter->scale.z = 1.0f;
    case 1:
        if (--fighter->count_c == 0) {
            fighter->count_c = 3;
            fighter->step2++;
        }
        break;
    case 4:
        fighter->scale.x = 1.0f;
        fighter->scale.y -= 0.19999999f;
        fighter->scale.z = 1.0f;
        if (--fighter->count_c == 0) {
            fighter->step2++;
        }
        break;
    case 5:
        pl_change_state(fighter, PL_STATE_DOWN, 1);
        break;
    }
}

/* Calls the handler of the current reaction id */
void pl_hitreact_run_reaction(Fighter *fighter)
{
    pl_setup_return_zero(fighter);
    g_hit_reaction_tab[fighter->hit_reaction_id](fighter);
}

/* Entry for a forced hit: resets the pose, plays sound and vibration of the record and runs the reaction. */
void pl_hitreact_finish(Fighter *fighter)
{
    fighter->step = 3;
    pl_reset_pose(fighter);
    if (fighter->power_form == 0) {
        fighter->effect_flag_a = 1;
    }
    fighter->effect_flag_b = 1;
    fighter->effect_flag_c = 1;
    fighter->state_flag = 0;
    hit_apply_record_extras(fighter);
    pl_hitreact_start_vibration(fighter);
    fighter->push_frame = 0;
    pl_hitreact_run_reaction(fighter);
}

/* Hit reaction 27, phase 0: launch with motion and turn of the record */
void pl_hitreact_27_phase0(Fighter *fighter)
{
    int motion;

    fighter->ground_mode = GROUND_AIR;
    pl_hitreact_calc_launch_velocity(fighter);
    fighter->hit_side = 0;
    if (fighter->push_angle >= 16) {
        fighter->count_b = 500;
    } else {
        fighter->count_b = 10;
    }
    switch (((HitEntry *)fighter->recv_rec)->f6) {
    case 0:
    default:
        motion = 96;
        break;
    case 1:
        motion = 128;
        fighter->hit_side = 1;
        break;
    case 2:
        motion = 96;
        fighter->rot.y += ANGLE_180;
        fighter->rot.y &= ANGLE_MASK;
        break;
    case 3:
        motion = 128;
        fighter->rot.y += ANGLE_180;
        fighter->rot.y &= ANGLE_MASK;
        fighter->hit_side = 1;
        break;
    case 4:
        motion = 97;
        break;
    case 5:
        motion = 97;
        fighter->rot.y += ANGLE_180;
        fighter->rot.y &= ANGLE_MASK;
        break;
    case 6:
        motion = 117;
        break;
    }
    pl_start_motion(fighter, 2, motion);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    thunk_math_mat_get_translate(&PLAYER(fighter->slot)->body[PLAYER(fighter->slot)->power_form][2],
                                 &fighter->pos);
    if (fighter->hp < 0 && fighter->power_active) {
        pl_set_power_form_off(fighter);
        fighter->stones = 0;
    }
    fighter->step2++;
}

/* Hit reaction 27, phase 1: flight and landing */
void pl_hitreact_27_phase1(Fighter *fighter)
{
    if (!pl_start_knockback_reaction(fighter)) {
        if (fighter->vel.y < 0.0f && pl_landed(fighter)) {
            pl_spawn_floor_impact(fighter);
            pl_clear_status_timer(fighter);
            if (fighter->surface_type != 2) {
                fx_spawn_falling_sprite_kind85(&fighter->pos, fighter->rot.y);
            }
            pl_hitreact_start_ground_motion(fighter);
            fighter->step2++;
            return;
        }
        pl_step_motion(fighter);
        pl_apply_velocity(fighter);
        pl_apply_acceleration(fighter);
    }
}

/* Hit reaction 27, phase 2: waits, then lies down */
void pl_hitreact_27_phase2(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        pl_change_state(fighter, PL_STATE_DOWN, fighter->hit_side);
    }
}

/* Hit reaction 27: phase dispatcher. */
void pl_hitreact_27_update(Fighter *fighter)
{
    if (fighter->count_b > 0) {
        fighter->count_b--;
    }
    switch (fighter->step2) {
    case 0:
        pl_hitreact_27_phase0(fighter);
        break;
    case 1:
        pl_hitreact_27_phase1(fighter);
        break;
    case 2:
        pl_hitreact_27_phase2(fighter);
        break;
    }
}
