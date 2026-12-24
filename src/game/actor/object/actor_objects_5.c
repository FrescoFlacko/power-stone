/* @unit 0c08c5c0-0c08c648 */
/* Final boss, throw 2: the jump. */
#include "game/globals.h"
#include "game/protos.h"

/* Boss throw 2, phase 1: waits, then jumps up */
void pl_boss_special_id2_phase1(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (--fighter->timer == 0) {
        fighter->vel.z = 0.0f;
        fighter->vel.x = 0.0f;
        fighter->acc.z = 0.0f;
        fighter->acc.x = 0.0f;
        fighter->vel.y = 16.8f;
        fighter->acc.y = -1.1999999f;
        fighter->timer = 8;
        fighter->target_yaw = 0;
        fighter->step++;
    }
    if (--fighter->count_a == 0) {
        if (!fighter->opponent->power_form)
            fighter->opponent->effect_flag_a = 1;
    }
}
