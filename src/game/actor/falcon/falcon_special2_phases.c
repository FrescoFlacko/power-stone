/* @unit 0c06924c-0c0693e2 */
/* Falcon: throw 2, the spin in the air and the crash. */

#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"


/* In the air: after 8 frames both turn, faster every frame. On the ground the opponent is thrown off with a camera
   shake, and Falcon jumps back. */
void pl_falcon_special2_phase2(Fighter *fighter)
{
    pl_step_motion(fighter);
    fighter->opponent->pos = fighter->pos;
    if (fighter->timer-- <= 0) {
        fighter->target_yaw = ((short)fighter->target_yaw + 352) & ANGLE_MASK;
        fighter->rot.y = (fighter->rot.y + (short)fighter->target_yaw) & ANGLE_MASK;
        fighter->opponent->rot.y = (fighter->rot.y + ANGLE_180) & ANGLE_MASK;
    }
    if (pl_landed(fighter, 0.0f)) {
        pl_start_motion(fighter, MOT_BANK_POWER, 3);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->vel.y = 18.0f;
        fighter->acc.y = -0.89999998f;
        fighter->vel.x = math_cos_angle16(HEADING_BASE - fighter->rot.y) * 3.29999995f;
        fighter->vel.z = math_sin_angle16(HEADING_BASE - fighter->rot.y) * 3.29999995f;
        fighter->rot.y = (fighter->rot.y + ANGLE_180) & ANGLE_MASK;
        cam_set_shake_ramp(10, 10);
        obj_set_owner_hit_record(fighter, 50);
        obj_force_owner_state27(fighter, 50);
        fighter->step++;
        return;
    }
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
}

/* Jump back until he lands. */
void pl_falcon_special2_phase3(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->vel.y < 0.0f && pl_landed(fighter, 0.0f)) {
        pl_spawn_hit_effect_with_se(fighter);
        pl_start_motion(fighter, MOT_BANK_ATTACK, 146);
        fighter->step++;
        return;
    }
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
}
