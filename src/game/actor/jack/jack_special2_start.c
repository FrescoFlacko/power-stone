/* @unit 0c076978-0c076a90 @fill 00 */

#include "game/globals.h"
#include "game/protos.h"


void pl_jack_special2_phase0(Fighter *p)
{
    pl_start_motion(p, 4, 3);
    p->motion_dirty_b = 1;
    p->motion_dirty_a = 1;
    p->opponent->pos = p->pos;
    p->opponent->rot.y = (unsigned short)(p->rot.y + 0x8000);
    pl_start_motion_owner(p->opponent, 4, 57);
    p->opponent->motion_dirty_a = p->opponent->motion_dirty_b = 1;
    p->opponent->effect_flag_b = 1;
    p->opponent->effect_flag_c = 1;
    p->opponent->step2 = 2;
    p->opponent->f0c = 0;
    p->timer = 12;
    p->count_a = 10;
    p->step++;
}

void pl_jack_special2_phase1(Fighter *p)
{
    pl_step_motion(p);
    if (--p->count_a == 0 && !p->opponent->power_form)
        p->opponent->effect_flag_a = 1;
    if (--p->timer == 0) {
        p->vel.z = 0.0f;
        p->vel.x = 0.0f;
        p->acc.z = 0.0f;
        p->acc.x = 0.0f;
        p->vel.y = 16.8f;
        p->acc.y = -1.19999993f;
        p->timer = 8;
        p->target_yaw = 0;
        p->step++;
    }
}
