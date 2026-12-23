/* @unit 0c07164c-0c07179a */

#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    char data[20];
} SpecialCmd;

extern SpecialCmd k_wangtang_check_special_input_commands[];

void pl_wangtang_state12_phase0(Fighter *p)
{
    pl_start_motion(p, 3, p->step2 == 0 ? 1 : 0);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->step++;
}

void pl_wangtang_state12_phase1(Fighter *p)
{
    if (pl_step_motion(p)) {
        pl_end_action_choose_state(p);
        pl_timer_arm_forever(p);
    }
    if (!p->step2 && p->motion_frame == 56) {
        snd_play_floor_land_se(p->slot, 0);
    }
}

void pl_wangtang_state12_update(Fighter *p)
{
    switch (p->step) {
    case 0:
        pl_wangtang_state12_phase0(p);
        break;
    case 1:
        pl_wangtang_state12_phase1(p);
        break;
    }
}

void pl_wangtang_state31_phase0(Fighter *p)
{
    pl_start_motion(p, 3, 7);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->step2++;
}

void pl_wangtang_state31_phase1(Fighter *p)
{
    if (pl_step_motion(p)) {
        p->step++;
    }
}

void pl_wangtang_state31_update(Fighter *p)
{
    switch (p->step2) {
    case 0:
        pl_wangtang_state31_phase0(p);
        break;
    case 1:
        pl_wangtang_state31_phase1(p);
        break;
    }
}

int pl_wangtang_check_special_input(Fighter *p)
{
    if (pl_detect_special_input(p, &k_wangtang_check_special_input_commands[1])) {
        return 1;
    }
    if (pl_detect_special_input(p, &k_wangtang_check_special_input_commands[0])) {
        return 0;
    }
    if (pl_detect_special_input(p, &k_wangtang_check_special_input_commands[2])) {
        return 2;
    }
    return 99;
}
