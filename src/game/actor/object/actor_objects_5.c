/* @unit 0c08c5c0-0c08c648 */
#include "game/globals.h"
#include "game/protos.h"

void pl_boss_special_id2_phase1(Fighter *p)
{
    pl_step_motion(p);
    if (--p->timer == 0) {
        p->vel.z = 0.0f;
        p->vel.x = 0.0f;
        p->acc.z = 0.0f;
        p->acc.x = 0.0f;
        p->vel.y = 16.8f;
        p->acc.y = -1.1999999f;
        p->timer = 8;
        p->target_yaw = 0;
        p->step++;
    }
    if (--p->count_a == 0) {
        if (!p->opponent->power_form)
            p->opponent->effect_flag_a = 1;
    }
}
