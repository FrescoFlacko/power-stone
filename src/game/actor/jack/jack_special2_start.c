/* @unit 0c076978-0c076a90 @fill 00 */
/* Jack: throw 2, the grab and the take-off. */

#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"


/* Grabs the opponent at the same spot, face to face. */
void pl_jack_special2_phase0(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_POWER, 3);
    fighter->motion_dirty_b = 1;
    fighter->motion_dirty_a = 1;
    fighter->opponent->pos = fighter->pos;
    fighter->opponent->rot.y = (unsigned short)(fighter->rot.y + ANGLE_180);
    pl_start_motion_owner(fighter->opponent, MOT_BANK_POWER, 57);
    fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
    fighter->opponent->effect_flag_b = 1;
    fighter->opponent->effect_flag_c = 1;
    fighter->opponent->step2 = 2;
    fighter->opponent->step3 = 0;
    fighter->timer = 12;
    fighter->count_a = 10;
    fighter->step++;
}

/* Waits 12 frames, then jumps straight up with the opponent. */
void pl_jack_special2_phase1(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (--fighter->count_a == 0 && !fighter->opponent->power_form)
        fighter->opponent->effect_flag_a = 1;
    if (--fighter->timer == 0) {
        fighter->vel.z = 0.0f;
        fighter->vel.x = 0.0f;
        fighter->acc.z = 0.0f;
        fighter->acc.x = 0.0f;
        fighter->vel.y = 16.8f;
        fighter->acc.y = -1.19999993f;
        fighter->timer = 8;
        fighter->target_yaw = 0;
        fighter->step++;
    }
}
