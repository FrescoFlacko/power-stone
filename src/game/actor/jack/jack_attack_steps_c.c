/* @unit 0c073a84-0c073bd4 -macsave=1 */

#include "game/globals.h"
#include "game/protos.h"


void pl_jack_stretch_combo_hold_last(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (--p->timer == 0) {
        p->timer = 3;
        p->step++;
    }
}

void pl_jack_stretch_combo_retract_last(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    p->body[p->power_form][11].scale.y -= 0.59999996f;
    p->body[p->power_form][12].scale.z = 1.0f / p->body[p->power_form][7].scale.y;
    if (--p->timer == 0) {
        p->timer = 2;
        p->step++;
    }
}

void pl_jack_stretch_combo_land(Fighter *p)
{
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (pl_step_motion(p) || pl_landed(p, 0.0f)) {
        p->acc.y = -1.5f;
        p->step++;
    }
}

void pl_jack_stretch_combo_end(Fighter *p)
{
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (pl_step_motion(p)) {
        p->rot.y = (unsigned short)(p->rot.y + 0x8000);
        pl_end_action_choose_state(p);
    }
}
