/* @unit 0c070598-0c070b98 */
/* Wang Tang: power attacks 1 and 3, up to three shots at the opponent, on the ground and in the air. */

#include "game/globals.h"
#include "../include/ps1_constants.h"

extern void pl_start_motion(Fighter *p, int bank, int id);
extern void pl_apply_velocity(Fighter *p);
extern void pl_apply_acceleration(Fighter *p);
extern int math_atan_angle16(float x);
extern float math_signed_sqrt(float x);
extern signed char pl_step_motion(Fighter *p);
extern void pl_end_action_choose_state(Fighter *p);
extern void fx_spawn_14(Fighter *, unsigned char);
extern void fx_spawn_15(void *, int);

/* Wang Tang power attacks 1 and 3, phase 0: spends gauge */
void pl_wangtang_attack_kind13_phase0(Fighter *fighter)
{
    if ((fighter->power_gauge -= 240.0f) < 0) {
        fighter->power_gauge = 0;
    }
    if (!fighter->ground_mode) {
        fighter->vel.y = 0.0f;
        fighter->acc.z = 0.0f;
        fighter->acc.y = 0.0f;
        fighter->acc.x = 0.0f;
        pl_start_motion(fighter, MOT_BANK_ATTACK, 96);
    } else {
        fighter->vel.y = 0.0f;
        fighter->acc.z = 0.0f;
        fighter->acc.y = 0.0f;
        fighter->acc.x = 0.0f;
        pl_start_motion(fighter, MOT_BANK_ATTACK, 103);
    }
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->timer = 0;
    fighter->count_a = 0;
    fighter->step2++;
}

/* First shot in frame 14. A press of X in time asks for the second one, for 240 gauge. Drifts to a stop and keeps
   facing the opponent, in the air also up and down. */
void pl_wangtang_attack_kind13_phase1(Fighter *fighter)
{
    float dx;
    float dz;
    float dy;
    float damp;
    int angle;

    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (!fighter->ground_mode) {
        damp = 10.0f;
    } else {
        damp = 20.0f;
    }
    fighter->vel.x -= fighter->vel.x / damp;
    fighter->vel.y -= fighter->vel.y / damp;
    fighter->vel.z -= fighter->vel.z / damp;
    dx = fighter->opponent->pos.x - fighter->pos.x;
    dy = fighter->opponent->pos.y - fighter->pos.y;
    dz = fighter->opponent->pos.z - fighter->pos.z;
    if (dx == 0.0f) {
        dx = 0.000001f;
    }
    if (dy == 0.0f) {
        dy = 0.000001f;
    }
    if (dz == 0.0f) {
        dz = 0.000001f;
    }
    angle = math_atan_angle16(-dz / dx);
    if (dx < 0.0f) {
        angle += ANGLE_180;
    }
    fighter->rot.y = (unsigned short)(angle + ANGLE_90);
    if (fighter->ground_mode) {
        angle = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
        if (dy < 0.0f) {
            angle += ANGLE_180;
        }
        fighter->rot.x = -(unsigned short)(angle + ANGLE_90);
    }
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
    }
    if (++fighter->timer == 14) {
        fx_spawn_14(fighter, 0);
    }
    if (fighter->timer >= 2 && fighter->timer <= 22) {
        if (((unsigned int)fighter->pressed) & BTN_X) {
            fighter->count_a = 1;
        }
    }
    if (!fighter->power_gauge)
        return;
    if (fighter->timer >= 20 && fighter->count_a) {
        if ((fighter->power_gauge -= 240.0f) < 0) {
            fighter->power_gauge = 0;
        }
        if (!fighter->ground_mode) {
            pl_start_motion(fighter, MOT_BANK_ATTACK, 97);
        } else {
            pl_start_motion(fighter, MOT_BANK_ATTACK, 104);
        }
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->timer = 0;
        fighter->count_a = 0;
        fighter->step2++;
    }
}

/* Second shot in frame 12. A press of X in time asks for the last one, for 360 gauge. */
void pl_wangtang_attack_kind13_phase2(Fighter *fighter)
{
    float dx;
    float dz;
    float dy;
    float damp;
    int angle;

    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (!fighter->ground_mode) {
        damp = 10.0f;
    } else {
        damp = 20.0f;
    }
    fighter->vel.x -= fighter->vel.x / damp;
    fighter->vel.y -= fighter->vel.y / damp;
    fighter->vel.z -= fighter->vel.z / damp;
    dx = fighter->opponent->pos.x - fighter->pos.x;
    dy = fighter->opponent->pos.y - fighter->pos.y;
    dz = fighter->opponent->pos.z - fighter->pos.z;
    if (dx == 0.0f) {
        dx = 0.000001f;
    }
    if (dy == 0.0f) {
        dy = 0.000001f;
    }
    if (dz == 0.0f) {
        dz = 0.000001f;
    }
    angle = math_atan_angle16(-dz / dx);
    if (dx < 0.0f) {
        angle += ANGLE_180;
    }
    fighter->rot.y = (unsigned short)(angle + ANGLE_90);
    if (fighter->ground_mode) {
        angle = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
        if (dy < 0.0f) {
            angle += ANGLE_180;
        }
        fighter->rot.x = -(unsigned short)(angle + ANGLE_90);
    }
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
    }
    if (++fighter->timer == 12) {
        fx_spawn_14(fighter, 1);
    }
    if (fighter->timer >= 2 && fighter->timer <= 22) {
        if (((unsigned int)fighter->pressed) & BTN_X) {
            fighter->count_a = 1;
        }
    }
    if (!fighter->power_gauge)
        return;
    if (fighter->timer >= 17 && fighter->count_a) {
        if ((fighter->power_gauge -= 360.0f) < 0) {
            fighter->power_gauge = 0;
        }
        if (!fighter->ground_mode) {
            pl_start_motion(fighter, MOT_BANK_ATTACK, 98);
        } else {
            pl_start_motion(fighter, MOT_BANK_ATTACK, 105);
        }
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->timer = 0;
        fighter->count_a = 0;
        fighter->step2++;
    }
}

/* Last and biggest shot in frame 29. */
void pl_wangtang_attack_kind13_phase3(Fighter *fighter)
{
    float dx;
    float dz;
    float dy;
    float damp;
    int angle;

    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (!fighter->ground_mode) {
        damp = 10.0f;
    } else {
        damp = 20.0f;
    }
    fighter->vel.x -= fighter->vel.x / damp;
    fighter->vel.y -= fighter->vel.y / damp;
    fighter->vel.z -= fighter->vel.z / damp;
    dx = fighter->opponent->pos.x - fighter->pos.x;
    dy = fighter->opponent->pos.y - fighter->pos.y;
    dz = fighter->opponent->pos.z - fighter->pos.z;
    if (dx == 0.0f) {
        dx = 0.000001f;
    }
    if (dy == 0.0f) {
        dy = 0.000001f;
    }
    if (dz == 0.0f) {
        dz = 0.000001f;
    }
    angle = math_atan_angle16(-dz / dx);
    if (dx < 0.0f) {
        angle += ANGLE_180;
    }
    fighter->rot.y = (unsigned short)(angle + ANGLE_90);
    if (fighter->ground_mode) {
        angle = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
        if (dy < 0.0f) {
            angle += ANGLE_180;
        }
        fighter->rot.x = -(unsigned short)(angle + ANGLE_90);
    }
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
    }
    if (++fighter->timer == 29) {
        fx_spawn_15(fighter, 2);
    }
}

/* Phase dispatcher. */
void pl_wangtang_attack_kind13(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_wangtang_attack_kind13_phase0(fighter);
        break;
    case 1:
        pl_wangtang_attack_kind13_phase1(fighter);
        break;
    case 2:
        pl_wangtang_attack_kind13_phase2(fighter);
        break;
    case 3:
        pl_wangtang_attack_kind13_phase3(fighter);
        break;
    }
}
