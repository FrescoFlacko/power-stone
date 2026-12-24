/* @unit 0c070e84-0c0712d8 */
/* Wang Tang: the last of the unused aimed shots, and power attacks 5 and 7, the big ball, on the ground and in the
   air. */
#include "game/globals.h"
#include "../include/ps1_constants.h"

extern signed char pl_step_motion(Fighter *);
extern void pl_start_motion(Fighter *, int, int);
extern void pl_end_action_choose_state(Fighter *);
extern void pl_start_hit_freeze(void *, int);
extern int math_atan_angle16(float);
extern float math_signed_sqrt(float);
extern void fx_spawn_15(void *, int);
extern void fx_spawn_16(GameObject *, char);

/* Unused Wang Tang aimed shots: aims and fires shot 2 */
void pl_wangtang_aimed_shot_last(Fighter *fighter)
{
    float dx, dy, dz;
    int yaw;
    int pitch;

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
    fighter->rot.y = (yaw + ANGLE_90) & ANGLE_MASK;
    pitch = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
    if (dy < 0.0f) {
        pitch += ANGLE_180;
    }
    fighter->rot.x = -((pitch + ANGLE_90) & ANGLE_MASK);
    fighter->timer++;
    if (fighter->timer == 14) {
        fx_spawn_15(fighter, 2);
    }
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
    }
}

/* Stops and starts the motion. */
void pl_wangtang_attack_kind57_phase0(Fighter *fighter)
{
    fighter->vel.x = fighter->vel.z = fighter->vel.y = 0.0f;
    fighter->acc.x = fighter->acc.z = fighter->acc.y = 0.0f;
    if (fighter->ground_mode == GROUND_STAND) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 101);
    } else {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 112);
    }
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->timer = 0;
    fighter->count_a = 0;
    fighter->step2++;
}

/* Creates the ball between the hands; its size depends on the power level. */
void pl_wangtang_attack_kind57_phase1(Fighter *fighter)
{
    float dx, dy, dz;
    int yaw;
    int pitch;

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
    fighter->rot.y = (yaw + ANGLE_90) & ANGLE_MASK;
    pitch = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
    if (dy < 0.0f) {
        pitch += ANGLE_180;
    }
    pl_step_motion(fighter);
    fighter->timer++;
    if (fighter->timer == 1) {
        fx_spawn_16((GameObject *)fighter, fighter->power_level);
        fighter->timer = 70;
        fighter->count_a = 0;
        fighter->step2++;
    }
}

/* Charges for 70 frames while turning with the opponent. Both fighters freeze on the way. */
void pl_wangtang_attack_kind57_phase2(Fighter *fighter)
{
    float dx, dy, dz;
    int yaw;
    int pitch;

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
    fighter->rot.y = (yaw + ANGLE_90) & ANGLE_MASK;
    pitch = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
    if (dy < 0.0f) {
        pitch += ANGLE_180;
    }
    pl_step_motion(fighter);
    if (--fighter->timer == 0) {
        if (fighter->ground_mode == GROUND_STAND) {
            pl_start_motion(fighter, MOT_BANK_ATTACK, 102);
        } else {
            pl_start_motion(fighter, MOT_BANK_ATTACK, 113);
        }
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->timer = 0;
        fighter->count_a = 0;
        fighter->step2++;
    }
    if (fighter->timer == 41) {
        pl_start_hit_freeze(fighter, 0);
    }
}

/* Throws the ball, then goes on to the closing motion. */
void pl_wangtang_attack_kind57_phase3(Fighter *fighter)
{
    float dx, dy, dz;
    int yaw;
    int pitch;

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
    fighter->rot.y = (yaw + ANGLE_90) & ANGLE_MASK;
    pitch = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
    if (dy < 0.0f) {
        pitch += ANGLE_180;
    }
    if (pl_step_motion(fighter)) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 111);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step2++;
    }
}

/* Waits for the end of the motion. */
void pl_wangtang_wait_anim_end_e(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
    }
}

/* Phase dispatcher. */
void pl_wangtang_attack_kind57(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_wangtang_attack_kind57_phase0(fighter);
        break;
    case 1:
        pl_wangtang_attack_kind57_phase1(fighter);
        break;
    case 2:
        pl_wangtang_attack_kind57_phase2(fighter);
        break;
    case 3:
        pl_wangtang_attack_kind57_phase3(fighter);
        break;
    case 4:
        pl_wangtang_wait_anim_end_e(fighter);
        break;
    }
}
