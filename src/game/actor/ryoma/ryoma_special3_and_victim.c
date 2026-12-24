/* @unit 0c06d3d4-0c06d8b0 */
/* Ryoma: end of throw 2, throw 3 (from the leap of mode 7), and the victim side of the throws. */

#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"


typedef void (*PlFunc)(Fighter *);

/* Waits for the end of the motion. */
void pl_ryoma_special2_phase4(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (pl_landed(fighter, 0.0f)) {
        fighter->vel.y = 0.0f;
    }
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (fighter->key_flags) {
        pl_end_action_choose_state(fighter);
    }
}

/* Throw 2: runs the handler of the phase. */
void pl_ryoma_special2_dispatch(Fighter *fighter)
{
    k_ryoma_special2_dispatch_handlers[fighter->step](fighter);
}

/* Throw 3, phase 0: grabs the opponent on the ground. */
void pl_ryoma_special3_phase0(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 165);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    pl_start_motion_owner(fighter->opponent, MOT_BANK_ATTACK, 166);
    {
        char one;

        one = fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
        if (!fighter->opponent->power_form) {
            fighter->opponent->effect_flag_a = one;
        }
        fighter->opponent->effect_flag_b = one;
        fighter->opponent->effect_flag_c = one;
    }
    fighter->pos.y = fighter->opponent->pos.y = fighter->opponent->ground_height;
    cam_set_shake_ramp(30, 10);
    obj_place_linked_ahead(fighter, 0, 140.0f);
    fighter->opponent->step2 = 3;
    fighter->opponent->step3 = 0;
    fighter->step++;
    fighter->timer = (fighter->step, 0);
}

/* Throw 3, phase 1: cut in frame 28; frame 49 brings the damage (hit record 54) and shakes the camera. */
void pl_ryoma_special3_phase1(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    fighter->timer++;
    if (fighter->timer == 28) {
        snd_play_char_voice(fighter, 5);
        snd_play_hit_se(fighter->opponent->slot, 9);
    }
    if (fighter->timer == 49) {
        fighter->opponent->step3++;
        obj_set_owner_hit_record(fighter, 54);
        cam_set_shake_ramp(40, 40);
    }
    if (fighter->timer == 72) {
        fighter->vel.x = fighter->vel.z = 0.0f;
        fighter->acc.x = fighter->acc.z = 0.0f;
        fighter->step++;
    }
}

/* Throw 3, phase 2: waits for the end of the motion. */
void pl_ryoma_special3_phase2(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (pl_landed(fighter, 0.0f)) {
        fighter->vel.y = 0.0f;
    }
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (fighter->key_flags) {
        pl_end_action_choose_state(fighter);
    }
}

/* Throw 3: phase dispatcher. */
void pl_ryoma_special3_dispatch(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_ryoma_special3_phase0(fighter);
        break;
    case 1:
        pl_ryoma_special3_phase1(fighter);
        break;
    case 2:
        pl_ryoma_special3_phase2(fighter);
        break;
    }
}

/* Follows the throw motion until the thrower lets go. */
void pl_ryoma_victim_phase0(Fighter *fighter)
{
    pl_step_motion_owner(fighter);
    if (fighter->opponent->ctrl != PL_CTRL_THROWING) {
        pl_end_action_choose_state(fighter);
    }
}

/* Follows the throw motion, then lies down. */
void pl_ryoma_victim_phase1(Fighter *fighter)
{
    pl_step_motion_owner(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags) {
        pl_change_state(fighter, PL_STATE_DOWN, 0);
    }
    if (fighter->opponent->ctrl != PL_CTRL_THROWING) {
        pl_end_action_choose_state(fighter);
    }
}

/* Throw 2: carried up, kicked down, hits the floor and lies there until the thrower is done. */
void pl_ryoma_victim_phase2(Fighter *fighter)
{
    switch (fighter->step3) {
    case 0:
        fighter->vel.x = fighter->vel.z = 0.0f;
        fighter->acc.x = fighter->acc.z = 0.0f;
        fighter->vel.y = 14.0f;
        fighter->acc.y = -1.0f;
        fighter->count_b = 0;
        fighter->step3++;
        break;
    case 1:
        pl_apply_velocity(fighter);
        pl_apply_acceleration(fighter);
        pl_step_motion_owner(fighter);
        if (++fighter->count_b >= 26) {
            fighter->vel.y = -30.0f;
            fighter->step3++;
            fighter->count_b = 2;
        }
        break;
    case 2:
        fighter->count_b--;
        if (fighter->count_b == 0) {
            fighter->vel.y = -30.0f;
            fighter->step3++;
        }
        break;
    case 3:
        pl_step_motion_owner(fighter);
        pl_apply_velocity(fighter);
        if (pl_landed(fighter, 0.0f) || fighter->pos.y < fighter->opponent->ground_height) {
            pl_spawn_floor_impact(fighter);
            pl_start_motion_owner(fighter, MOT_BANK_COMMON, MOT_BOUNCE_FRONT);
            fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
            fighter->step3++;
        }
        break;
    case 4:
        pl_step_motion_owner(fighter);
        pl_apply_motion_translation(fighter);
        if (fighter->key_flags) {
            fighter->step3++;
        }
    case 5:
        if (fighter->opponent->ctrl != PL_CTRL_THROWING) {
            pl_change_state(fighter, PL_STATE_DOWN, 1);
        }
        return;
    }
    if (fighter->opponent->ctrl != PL_CTRL_THROWING) {
        pl_end_action_choose_state(fighter);
    }
}

/* Throw 3: held until the cut, then thrown to the floor. */
void pl_ryoma_victim_phase3(Fighter *fighter)
{
    fighter->hit_on[1] = 0;
    switch (fighter->step3) {
    case 0:
        pl_step_motion_owner(fighter);
        pl_apply_motion_translation(fighter);
        break;
    case 1:
        pl_spawn_floor_impact(fighter);
        pl_start_motion_owner(fighter, MOT_BANK_COMMON, MOT_HIT_LYING_FRONT);
        fighter->step3++;
    case 2:
        pl_step_motion_owner(fighter);
        pl_apply_motion_translation(fighter);
        if (fighter->key_flags) {
            pl_change_state(fighter, PL_STATE_DOWN, 1);
            return;
        }
        break;
    }
    if (fighter->opponent->ctrl != PL_CTRL_THROWING) {
        pl_change_state(fighter, PL_STATE_DOWN, 0);
    }
}

/* Runs the victim side of the throw that step2 names. */
void pl_ryoma_victim_dispatch(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_ryoma_victim_phase0(fighter);
        break;
    case 1:
        pl_ryoma_victim_phase1(fighter);
        break;
    case 2:
        pl_ryoma_victim_phase2(fighter);
        break;
    case 3:
        pl_ryoma_victim_phase3(fighter);
        break;
    }
}
