/* @unit 0c073920-0c073a84 -macsave=1 */

#include "game/globals.h"
#include "game/protos.h"


void pl_jack_stretch_combo_retract_b(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    p->body[p->power_form][7].scale.y -= 0.599999964f;
    p->body[p->power_form][8].scale.z = 1.0f / p->body[p->power_form][7].scale.y;
    if (--p->timer == 0) {
        p->timer = 2;
        p->step++;
    }
}

void pl_jack_stretch_combo_switch_to_a(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    p->body[p->power_form][11].scale.y += 1.0f;
    p->body[p->power_form][12].scale.z = 1.0f / p->body[p->power_form][11].scale.y;
    p->body[p->power_form][7].scale.y -= 0.599999964f;
    p->body[p->power_form][8].scale.z = 1.0f / p->body[p->power_form][7].scale.y;
    if (--p->timer == 0) {
        pl_start_motion(p, 1, -98);
        p->timer = 3;
        p->step++;
    }
}
