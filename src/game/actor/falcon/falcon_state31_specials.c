/* @unit 0c068d3a-0c068e10 @fill 00 */
#include "game/globals.h"
#include "game/protos.h"


typedef void (*PlFunc)(Fighter *);

void pl_falcon_state31_phase0(Fighter *p)
{
    pl_start_motion(p, 3, 7);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->step2++;
}

void pl_falcon_state31_phase1(Fighter *p)
{
    if (pl_step_motion(p)) {
        p->step++;
    }
}

void pl_falcon_state31_update(Fighter *p)
{
    switch (p->step2) {
    case 0:
        pl_falcon_state31_phase0(p);
        break;
    case 1:
        pl_falcon_state31_phase1(p);
        break;
    }
}

int pl_falcon_check_special_input(Fighter *p)
{
    if (pl_detect_special_input(p, k_falcon_check_special_input_commands[1])) {
        return 1;
    }
    if (pl_detect_special_input(p, k_falcon_check_special_input_commands[0])) {
        return 0;
    }
    if (pl_detect_special_input(p, k_falcon_check_special_input_commands[2])) {
        return 2;
    }
    return 99;
}

void pl_falcon_special_move_dispatch(Fighter *p)
{
    g_pl_falcon_special_tbl[p->special_index](p);
}
