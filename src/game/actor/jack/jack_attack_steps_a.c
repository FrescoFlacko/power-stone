/* @unit 0c073814-0c073920 -macsave=1 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct Obj Obj;

void pl_jack_stretch_combo_switch_to_b(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    p->body[p->power_form][11].scale.y -= 0.599999964f;
    p->body[p->power_form][12].scale.z = 1.0f / p->body[p->power_form][11].scale.y;
    p->body[p->power_form][7].scale.y += 1.0f;
    p->body[p->power_form][8].scale.z = 1.0f / p->body[p->power_form][7].scale.y;
    if (--p->timer == 0) {
        p->timer = 3;
        p->step++;
    }
}

void pl_jack_stretch_combo_hold_b(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (--p->timer == 0) {
        p->timer = 3;
        p->step++;
    }
}
