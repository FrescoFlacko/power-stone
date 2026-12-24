/* @unit 0c091028-0c091184 */
/* Hit reaction 17: a held item blocked the hit and the fighter is only pushed back. */

#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"


/* Hit reaction 17, phase 0: pushed back */
void pl_hitreact_17_phase0(Fighter *fighter)
{
    int angle;

    fighter->rot.y = pl_angle_to_opponent(fighter);
    angle = (fighter->rot.y + ANGLE_180) & ANGLE_MASK;
    fighter->vel.y = fighter->acc.y = 0.0f;
    fighter->timer = 37;
    fighter->vel.x = math_cos_angle16(HEADING_BASE - angle) * 2.1999998f;
    fighter->vel.z = math_sin_angle16(HEADING_BASE - angle) * 2.1999998f;
    fighter->acc.x = -fighter->vel.x / 32.0f;
    fighter->acc.z = -fighter->vel.z / 32.0f;
    pl_start_motion(fighter, MOT_BANK_COMMON, MOT_GUARD_PUSHED);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->count_a = 0;
    fighter->count_b = 5;
    fighter->step2++;
}

/* Hit reaction 17, phase 1: slows down and recovers */
void pl_hitreact_17_phase1(Fighter *fighter)
{
    if (fighter->timer) {
        pl_apply_velocity(fighter);
        pl_apply_acceleration(fighter);
        fighter->timer--;
    }
    if (pl_step_motion(fighter)) {
        if (!fighter->count_a) {
            pl_start_motion(fighter, MOT_BANK_COMMON, MOT_GUARD_PUSHED_END);
            fighter->count_a++;
        } else {
            pl_change_state(fighter, PL_STATE_RECOVER, 0);
        }
    }
}

/* Hit reaction 17: phase dispatcher. */
void pl_hitreact_17_update(Fighter *fighter)
{
    if (fighter->step2 > 0 && fighter->hitstop) {
        return;
    }
    switch (fighter->step2) {
    case 0:
        pl_hitreact_17_phase0(fighter);
        break;
    case 1:
        pl_hitreact_17_phase1(fighter);
        break;
    }
}
