/* @unit 0c08759a-0c087604 @fill 00 */

#include "game/globals.h"
#include "game/protos.h"


void pl_kraken_state31_phase0(Fighter *p)
{
    pl_start_motion(p, 3, 7);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->step2++;
}

void pl_kraken_state31_phase1(Fighter *p)
{
    if (pl_step_motion(p)) {
        p->step++;
    }
}

void pl_kraken_state31_update(Fighter *p)
{
    switch (p->step2) {
    case 0:
        pl_kraken_state31_phase0(p);
        break;
    case 1:
        pl_kraken_state31_phase1(p);
        break;
    }
}
