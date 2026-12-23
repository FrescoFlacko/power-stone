/* @unit 0c0693e2-0c069536  */
#include "game/globals.h"
#include "game/protos.h"

typedef void (*PlFunc)(Fighter *);

void pl_falcon_special2_phase4(Fighter *p)
{
    if (pl_step_motion(p)) {
        pl_end_action_choose_state(p);
    }
}

void pl_falcon_special2_dispatch(Fighter *p)
{
    k_falcon_special2_dispatch_handlers[p->step](p);
}

void pl_falcon_victim_phase0(Fighter *p)
{
    if (p->opponent->ctrl != 2) {
        pl_end_action_choose_state(p);
    }
}

void pl_falcon_victim_phase1(Fighter *p)
{
    pl_step_motion_owner(p);
    pl_apply_motion_translation(p);
    if (p->key_flags) {
        pl_change_state(p, 15, 0);
    }
}

void pl_falcon_victim_phase2(Fighter *p)
{
    switch (p->f0c) {
    case 0:
        pl_step_motion_owner(p);
        pl_apply_motion_translation(p);
        break;
    case 1:
        pl_start_motion_owner(p, 4, 64);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->effect_flag_b = 1;
        p->effect_flag_c = 1;
        p->f0c++;
    case 2:
        pl_step_motion_owner(p);
        pl_apply_motion_translation(p);
        if (p->key_flags) {
            pl_start_motion_owner(p, 2, 99);
            p->f0c++;
        }
        break;
    case 3:
        pl_step_motion_owner(p);
        pl_apply_motion_translation(p);
        if (p->key_flags) {
            pl_change_state(p, 15, 0);
        }
        break;
    }
}

void pl_falcon_victim_dispatch(Fighter *p)
{
    switch (p->step2) {
    case 0:
        pl_falcon_victim_phase0(p);
        break;
    case 1:
        pl_falcon_victim_phase1(p);
        break;
    case 2:
        pl_falcon_victim_phase2(p);
        break;
    }
}
