/* @unit 0c06d3d4-0c06d8b0 */

#include "game/globals.h"
#include "game/protos.h"


typedef void (*PlFunc)(Fighter *);

void pl_ryoma_special2_phase4(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (pl_landed(p, 0.0f)) {
        p->vel.y = 0.0f;
    }
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (p->key_flags) {
        pl_end_action_choose_state(p);
    }
}

void pl_ryoma_special2_dispatch(Fighter *p)
{
    k_ryoma_special2_dispatch_handlers[p->step](p);
}

void pl_ryoma_special3_phase0(Fighter *p)
{
    pl_start_motion(p, 1, 165);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    pl_start_motion_owner(p->opponent, 1, 166);
    {
        char one;

        one = p->opponent->motion_dirty_a = p->opponent->motion_dirty_b = 1;
        if (!p->opponent->power_form) {
            p->opponent->effect_flag_a = one;
        }
        p->opponent->effect_flag_b = one;
        p->opponent->effect_flag_c = one;
    }
    p->pos.y = p->opponent->pos.y = p->opponent->ground_height;
    cam_set_shake_ramp(30, 10);
    obj_place_linked_ahead(p, 0, 140.0f);
    p->opponent->step2 = 3;
    p->opponent->f0c = 0;
    p->step++;
    p->timer = (p->step, 0);
}

void pl_ryoma_special3_phase1(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    p->timer++;
    if (p->timer == 28) {
        snd_play_char_voice(p, 5);
        snd_play_hit_se(p->opponent->slot, 9);
    }
    if (p->timer == 49) {
        p->opponent->f0c++;
        obj_set_owner_hit_record(p, 54);
        cam_set_shake_ramp(40, 40);
    }
    if (p->timer == 72) {
        p->vel.x = p->vel.z = 0.0f;
        p->acc.x = p->acc.z = 0.0f;
        p->step++;
    }
}

void pl_ryoma_special3_phase2(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (pl_landed(p, 0.0f)) {
        p->vel.y = 0.0f;
    }
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (p->key_flags) {
        pl_end_action_choose_state(p);
    }
}

void pl_ryoma_special3_dispatch(Fighter *p)
{
    switch (p->step) {
    case 0:
        pl_ryoma_special3_phase0(p);
        break;
    case 1:
        pl_ryoma_special3_phase1(p);
        break;
    case 2:
        pl_ryoma_special3_phase2(p);
        break;
    }
}

void pl_ryoma_victim_phase0(Fighter *p)
{
    pl_step_motion_owner(p);
    if (p->opponent->ctrl != 2) {
        pl_end_action_choose_state(p);
    }
}

void pl_ryoma_victim_phase1(Fighter *p)
{
    pl_step_motion_owner(p);
    pl_apply_motion_translation(p);
    if (p->key_flags) {
        pl_change_state(p, 15, 0);
    }
    if (p->opponent->ctrl != 2) {
        pl_end_action_choose_state(p);
    }
}

void pl_ryoma_victim_phase2(Fighter *p)
{
    switch (p->f0c) {
    case 0:
        p->vel.x = p->vel.z = 0.0f;
        p->acc.x = p->acc.z = 0.0f;
        p->vel.y = 14.0f;
        p->acc.y = -1.0f;
        p->count_b = 0;
        p->f0c++;
        break;
    case 1:
        pl_apply_velocity(p);
        pl_apply_acceleration(p);
        pl_step_motion_owner(p);
        if (++p->count_b >= 26) {
            p->vel.y = -30.0f;
            p->f0c++;
            p->count_b = 2;
        }
        break;
    case 2:
        p->count_b--;
        if (p->count_b == 0) {
            p->vel.y = -30.0f;
            p->f0c++;
        }
        break;
    case 3:
        pl_step_motion_owner(p);
        pl_apply_velocity(p);
        if (pl_landed(p, 0.0f) || p->pos.y < p->opponent->ground_height) {
            pl_spawn_floor_impact(p);
            pl_start_motion_owner(p, 2, 131);
            p->motion_dirty_a = p->motion_dirty_b = 1;
            p->f0c++;
        }
        break;
    case 4:
        pl_step_motion_owner(p);
        pl_apply_motion_translation(p);
        if (p->key_flags) {
            p->f0c++;
        }
    case 5:
        if (p->opponent->ctrl != 2) {
            pl_change_state(p, 15, 1);
        }
        return;
    }
    if (p->opponent->ctrl != 2) {
        pl_end_action_choose_state(p);
    }
}

void pl_ryoma_victim_phase3(Fighter *p)
{
    p->hit_on[1] = 0;
    switch (p->f0c) {
    case 0:
        pl_step_motion_owner(p);
        pl_apply_motion_translation(p);
        break;
    case 1:
        pl_spawn_floor_impact(p);
        pl_start_motion_owner(p, 2, 185);
        p->f0c++;
    case 2:
        pl_step_motion_owner(p);
        pl_apply_motion_translation(p);
        if (p->key_flags) {
            pl_change_state(p, 15, 1);
            return;
        }
        break;
    }
    if (p->opponent->ctrl != 2) {
        pl_change_state(p, 15, 0);
    }
}

void pl_ryoma_victim_dispatch(Fighter *p)
{
    switch (p->step2) {
    case 0:
        pl_ryoma_victim_phase0(p);
        break;
    case 1:
        pl_ryoma_victim_phase1(p);
        break;
    case 2:
        pl_ryoma_victim_phase2(p);
        break;
    case 3:
        pl_ryoma_victim_phase3(p);
        break;
    }
}
