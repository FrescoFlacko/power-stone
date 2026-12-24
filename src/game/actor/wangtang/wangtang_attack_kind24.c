/* @unit 0c0712d8-0c07164c */
/* Wang Tang: power attacks 2 and 4, the whirl that draws the opponent in, and the result pose. */
#include "game/globals.h"
#include "../include/ps1_constants.h"

extern signed char pl_step_motion(Fighter *);
extern void pl_start_motion(Fighter *, int, int);
extern void pl_end_action_choose_state(Fighter *);
extern void pl_apply_velocity(Fighter *);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void pl_set_velocity_toward_target(Fighter *);
extern void fx_spawn_wangtang_atk24_burst(GameObject *, signed char);
extern int pl_angle_to_target_pos(void *);
extern int pl_stick_dir_angle(Fighter *);
extern void pl_set_velocity_from_move_table(Fighter *, int);
extern int math_atan_angle16(float);
extern float math_signed_sqrt(float);

/* Spends 360 gauge and stops. */
void pl_wangtang_attack_kind24_phase0(Fighter *fighter)
{
    if ((fighter->power_gauge -= 360.0f) < 0) {
        fighter->power_gauge = 0;
    }
    fighter->vel.x = fighter->vel.z = fighter->vel.y = 0.0f;
    fighter->acc.x = fighter->acc.z = fighter->acc.y = 0.0f;
    pl_start_motion(fighter, MOT_BANK_ATTACK, 99);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->timer = 20;
    fighter->step2++;
}

/* Moves in the stick direction. After 20 frames the whirl starts, with four bursts on the ground and three in the
   air. */
void pl_wangtang_attack_kind24_phase1(Fighter *fighter)
{
    pl_set_velocity_toward_target(fighter);
    fighter->vel.x = fighter->vel.x * 2.0f;
    fighter->vel.y = 0.0f;
    fighter->vel.z = fighter->vel.z * 2.0f;
    pl_apply_velocity(fighter);
    pl_step_motion(fighter);
    if (--fighter->timer == 0) {
        if (fighter->ground_mode == GROUND_STAND) {
            fx_spawn_wangtang_atk24_burst((GameObject *)fighter, 0);
            fx_spawn_wangtang_atk24_burst((GameObject *)fighter, 1);
            fx_spawn_wangtang_atk24_burst((GameObject *)fighter, 2);
            fx_spawn_wangtang_atk24_burst((GameObject *)fighter, 3);
        } else {
            fx_spawn_wangtang_atk24_burst((GameObject *)fighter, 0);
            fx_spawn_wangtang_atk24_burst((GameObject *)fighter, 1);
            fx_spawn_wangtang_atk24_burst((GameObject *)fighter, 2);
        }
        fighter->timer = 60;
        fighter->step2++;
    }
}

/* Whirls for 60 frames, moved by the stick; every press of Y adds a frame. An opponent within 300 units is pulled
   in by 5 units per frame. */
void pl_wangtang_attack_kind24_phase2(Fighter *fighter)
{
    float dx, dy, dz;
    int angle;
    int yaw;
    int heading;

    if (fighter->held & BTN_DIRS) {
        fighter->rot.y = pl_angle_to_target_pos(fighter);
        fighter->target_yaw = (pl_stick_dir_angle(fighter) + g_cam_yaw16) & ANGLE_MASK;
        pl_set_velocity_from_move_table(fighter, fighter->target_yaw);
        pl_apply_velocity(fighter);
    }
    dx = fighter->opponent->pos.x - fighter->pos.x;
    dy = fighter->opponent->pos.y - fighter->pos.y;
    dz = fighter->opponent->pos.z - fighter->pos.z;
    if (dx == 0.0f) {
        dx = 1e-6f;
    }
    if (dy == 0.0f) {
        dy = 1e-6f;
    }
    if (dz == 0.0f) {
        dz = 1e-6f;
    }
    yaw = math_atan_angle16(-dz / dx);
    if (dx < 0.0f) {
        yaw += ANGLE_180;
    }
    angle = (yaw + ANGLE_90) & ANGLE_MASK;
    if (math_signed_sqrt(dx * dx + dz * dz) < 300.0f) {
        fighter->opponent->pos.x -= math_cos_angle16(heading = HEADING_BASE - angle) * 5.0f;
        fighter->opponent->pos.z -= math_sin_angle16(heading) * 5.0f;
    }
    pl_step_motion(fighter);
    if (fighter->pressed & BTN_Y) {
        fighter->timer++;
    }
    if (--fighter->timer == 0) {
        if (fighter->ground_mode == GROUND_STAND) {
            pl_start_motion(fighter, MOT_BANK_ATTACK, 100);
            fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
            fighter->step2++;
        } else {
            pl_end_action_choose_state(fighter);
        }
    }
}

/* Waits for the end of the motion. */
void pl_wangtang_wait_anim_end_f(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
    }
}

/* Phase dispatcher. */
void pl_wangtang_attack_kind24(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_wangtang_attack_kind24_phase0(fighter);
        break;
    case 1:
        pl_wangtang_attack_kind24_phase1(fighter);
        break;
    case 2:
        pl_wangtang_attack_kind24_phase2(fighter);
        break;
    case 3:
        pl_wangtang_wait_anim_end_f(fighter);
        break;
    }
}

/* Result pose: starts one of four motions of bank 3 by step2 and holds it. (It is state 21, not 11.) */
void pl_wangtang_state11_update(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        switch (fighter->step2) {
        case 0:
            pl_start_motion(fighter, MOT_BANK_SCENE, MOT_RESULT_A);
            break;
        case 1:
            pl_start_motion(fighter, MOT_BANK_SCENE, MOT_RESULT_B);
            break;
        case 2:
            pl_start_motion(fighter, MOT_BANK_SCENE, MOT_RESULT_A_NEXT);
            break;
        case 3:
            pl_start_motion(fighter, MOT_BANK_SCENE, MOT_RESULT_B_NEXT);
            break;
        }
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step++;
        break;
    case 1:
        pl_step_motion(fighter);
        break;
    }
}
