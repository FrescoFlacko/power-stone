/* @unit 0c07c450-0c07c708 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    char c[20];
} Cmd;
extern Cmd k_garuda_get_state28_action_tab_tbl[];


void pl_garuda_state21_update(Fighter *p)
{
    switch (p->step) {
    case 0:
        switch (p->step2) {
        case 0:
            pl_start_motion(p, 3, 2);
            break;
        case 1:
            pl_start_motion(p, 3, 3);
            break;
        case 2:
            pl_start_motion(p, 3, 5);
            break;
        case 3:
            pl_start_motion(p, 3, 6);
            break;
        }
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->step++;
        break;
    case 1:
        pl_step_motion(p);
        switch (p->step2) {
        case 0:
            break;
        case 1:
            break;
        case 2:
            break;
        case 3:
            break;
        }
        break;
    }
}

void pl_garuda_state22_phase0(Fighter *p)
{
    pl_start_motion(p, 3, p->step2 == 0 ? 1 : 0);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->step++;
}

void pl_garuda_state22_phase1(Fighter *p)
{
    switch ((p->motion_bank << 8) + p->motion_id) {
    case 0x300:
        if (p->motion_frame == 55)
            snd_play_floor_land_se(p->slot, ((signed char *)p)[0x27C]);
        break;
    }
    if (pl_step_motion(p)) {
        pl_end_action_choose_state(p);
        pl_timer_arm_forever(p);
    }
}

void pl_garuda_state22_update(Fighter *p)
{
    switch (p->step) {
    case 0:
        pl_garuda_state22_phase0(p);
        break;
    case 1:
        pl_garuda_state22_phase1(p);
        break;
    }
}

void pl_garuda_state31_phase0(Fighter *p)
{
    pl_start_motion(p, 3, 7);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->step2++;
}

void pl_garuda_state31_phase1(Fighter *p)
{
    if (pl_step_motion(p))
        p->step++;
}

void pl_garuda_state31_update(Fighter *p)
{
    switch (p->step2) {
    case 0:
        pl_garuda_state31_phase0(p);
        break;
    case 1:
        pl_garuda_state31_phase1(p);
        break;
    }
}

int pl_garuda_get_state28_action(Fighter *p)
{
    Cmd *tab = k_garuda_get_state28_action_tab_tbl;

    if (p->state_id == 11) {
        switch (p->attack_kind) {
        case 2:
            if (pl_detect_special_input(p, &tab[3]))
                return 3;
            break;
        case 4:
            if (pl_detect_special_input(p, &tab[4]))
                return 4;
            break;
        case 6:
        case 8:
            if (pl_detect_special_input(p, &tab[5]))
                return 5;
            break;
        }
    } else if (p->move_class == 13) {
        if (pl_detect_special_input(p, &tab[8]))
            return 8;
    } else {
        switch (p->move_slot) {
        case 12:
            if (pl_detect_special_input(p, &tab[6]))
                return 6;
            break;
        case 14:
            if (pl_detect_special_input(p, &tab[7]))
                return 7;
            break;
        default:
            if (pl_detect_special_input(p, &tab[1]))
                return 1;
            if (pl_detect_special_input(p, &k_garuda_get_state28_action_tab_tbl[0]))
                return 0;
            if (pl_detect_special_input(p, &k_garuda_get_state28_action_tab_tbl[2]))
                return 2;
            break;
        }
    }
    return 99;
}

void pl_garuda_special_move_dispatch(Fighter *p)
{
    k_garuda_special_move_dispatch_handlers[p->special_index](p);
}
