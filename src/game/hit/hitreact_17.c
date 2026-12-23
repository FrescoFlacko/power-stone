/* @unit 0c091028-0c091184 */

#include "game/globals.h"
#include "game/protos.h"


void pl_hitreact_17_phase0(Fighter *p)
{
    int ang;

    p->rot.y = pl_angle_to_opponent(p);
    ang = (p->rot.y + 0x8000) & 0xFFFF;
    p->vel.y = p->acc.y = 0.0f;
    p->timer = 37;
    p->vel.x = math_cos_angle16(0x14000 - ang) * 2.1999998f;
    p->vel.z = math_sin_angle16(0x14000 - ang) * 2.1999998f;
    p->acc.x = -p->vel.x / 32.0f;
    p->acc.z = -p->vel.z / 32.0f;
    pl_start_motion(p, 2, 192);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->count_a = 0;
    p->count_b = 5;
    p->step2++;
}

void pl_hitreact_17_phase1(Fighter *p)
{
    if (p->timer) {
        pl_apply_velocity(p);
        pl_apply_acceleration(p);
        p->timer--;
    }
    if (pl_step_motion(p)) {
        if (!p->count_a) {
            pl_start_motion(p, 2, 186);
            p->count_a++;
        } else {
            pl_change_state(p, 24, 0);
        }
    }
}

void pl_hitreact_17_update(Fighter *p)
{
    if (p->step2 > 0 && p->hitstop) {
        return;
    }
    switch (p->step2) {
    case 0:
        pl_hitreact_17_phase0(p);
        break;
    case 1:
        pl_hitreact_17_phase1(p);
        break;
    }
}
