/* @unit 0c08a06c-0c08a140 */
#include "game/globals.h"
#include "game/protos.h"


void pl_valgas_victim_phase0(Fighter *p)
{
    if (p->opponent->ctrl != 2) {
        pl_end_action_choose_state(p);
    }
    switch (p->motion_frame) {
    case 55:
        snd_play_char_voice(p, 10);
        break;
    }
}

void pl_valgas_victim_phase1(Fighter *p)
{
    pl_step_motion_owner(p);
    pl_apply_motion_translation(p);
    if (p->key_flags) {
        pl_change_state(p, 15, 0);
    }
}

void pl_valgas_victim_phase2(Fighter *p)
{
    switch (p->f0c) {
    case 0:
        p->f0c++;
        break;
    case 1:
        if (p->motion_frame < 60) {
            pl_step_motion_owner(p);
            pl_apply_motion_translation(p);
        }
        break;
    }
}

void pl_valgas_victim_dispatch(Fighter *p)
{
    switch (p->step2) {
    case 0:
        pl_valgas_victim_phase0(p);
        break;
    case 1:
        pl_valgas_victim_phase1(p);
        break;
    case 2:
        pl_valgas_victim_phase2(p);
        break;
    }
}
