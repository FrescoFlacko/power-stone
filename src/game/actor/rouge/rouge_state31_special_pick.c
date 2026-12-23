/* @unit 0c0830b4-0c083194 */
#include "game/globals.h"
#include "game/protos.h"


typedef void (*PlFunc)(Fighter *);

void pl_rouge_state31_phase0(Fighter *p)
{
    p->rot.y = pl_angle_to_opponent(p);
    pl_start_motion(p, 3, 7);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->step2++;
}

void pl_rouge_state31_phase1(Fighter *p)
{
    if (pl_step_motion(p)) {
        p->step++;
    }
}

void pl_rouge_state31_update(Fighter *p)
{
    switch (p->step2) {
    case 0:
        pl_rouge_state31_phase0(p);
        break;
    case 1:
        pl_rouge_state31_phase1(p);
        break;
    }
}

int pl_rouge_get_state28_action(Fighter *p)
{
    if (pl_detect_special_input(p, k_rouge_get_state28_action_commands[1])) {
        return 1;
    }
    if (pl_detect_special_input(p, k_rouge_get_state28_action_commands[0])) {
        return 0;
    }
    if (pl_detect_special_input(p, k_rouge_get_state28_action_commands[2])) {
        return 2;
    }
    return 99;
}

void pl_rouge_special_move_dispatch(Fighter *p)
{
    k_rouge_special_move_dispatch_handlers[p->special_index](p);
}
