/* @unit 0c076a90-0c076d98  */
/* Jack: throw 2 from the spin to the landing, and the thrown fighter's side of his throws (state 29). */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef void (*PlFunc)(Fighter *);

/* In the air: after 8 frames both turn, faster every frame. On the ground the opponent is thrown off with a camera
   shake, and Jack jumps back. */
void pl_jack_special2_phase2(Fighter *fighter)
{
    pl_step_motion(fighter);
    fighter->opponent->pos = fighter->pos;
    if (fighter->timer-- <= 0) {
        fighter->target_yaw = (fighter->target_yaw + 0x160) & ANGLE_MASK;
        fighter->rot.y = (fighter->rot.y + fighter->target_yaw) & ANGLE_MASK;
        fighter->opponent->rot.y = (fighter->rot.y + ANGLE_180) & ANGLE_MASK;
    }
    if (pl_landed(fighter, 0.0f)) {
        cam_set_shake_ramp(10, 10);
        fighter->rot.y = (unsigned short)fighter->rot.y;
        pl_start_motion(fighter, MOT_BANK_POWER, 4);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        snd_play_hit_se(1 - fighter->slot, 3);
        snd_play_char_voice(fighter->opponent, 12);
        obj_set_owner_hit_record(fighter, 50);
        obj_force_owner_state27(fighter, 50);
        fighter->vel.y = 18.0f;
        fighter->acc.y = -0.9f;
        fighter->vel.x = -(math_cos_angle16(HEADING_BASE - fighter->rot.y) * 3.3f);
        fighter->vel.z = -(math_sin_angle16(HEADING_BASE - fighter->rot.y) * 3.3f);
        fighter->step++;
        return;
    }
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
}

/* Jumps back until he lands. */
void pl_jack_special2_phase3(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->vel.y < 0.0f && pl_landed(fighter, 0.0f)) {
        pl_start_motion(fighter, 1, -110);
        fighter->step++;
        return;
    }
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
}

/* Landing motion, then the state ends. */
void pl_jack_special2_phase4(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
    }
}

/* Throw 2, the thrower's side: calls the handler of the step. */
void pl_jack_special2_dispatch(Fighter *fighter)
{
    k_jack_special2_dispatch_handlers[fighter->step](fighter);
}

/* Jack throw victim, phase 0: waits until the thrower lets go */
void pl_jack_victim_phase0(Fighter *fighter)
{
    if (fighter->opponent->ctrl != PL_CTRL_THROWING) {
        pl_end_action_choose_state(fighter);
    }
}

/* Follows the throw motion, then lies down. */
void pl_jack_victim_phase1(Fighter *fighter)
{
    pl_step_motion_owner(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags) {
        pl_change_state(fighter, PL_STATE_DOWN, 0);
    }
}

/* Victim of throw 2: held, spun, then thrown to the ground. */
void pl_jack_victim_phase2(Fighter *fighter)
{
    switch (fighter->step3) {
    case 0:
        pl_step_motion_owner(fighter);
        pl_apply_motion_translation(fighter);
        break;
    case 1:
        pl_start_motion_owner(fighter, MOT_BANK_POWER, 60);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->effect_flag_b = 1;
        fighter->effect_flag_c = 1;
        fighter->step3++;
    case 2:
        pl_step_motion_owner(fighter);
        pl_apply_motion_translation(fighter);
        if (fighter->key_flags) {
            pl_start_motion_owner(fighter, MOT_BANK_COMMON, MOT_BOUNCE_BACK);
            fighter->step3++;
        }
        break;
    case 3:
        pl_step_motion_owner(fighter);
        pl_apply_motion_translation(fighter);
        if (fighter->key_flags) {
            pl_change_state(fighter, PL_STATE_DOWN, 0);
        }
        break;
    }
}

/* Runs the victim side of the throw that step2 names. */
void pl_jack_victim_dispatch(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_jack_victim_phase0(fighter);
        break;
    case 1:
        pl_jack_victim_phase1(fighter);
        break;
    case 2:
        pl_jack_victim_phase2(fighter);
        break;
    }
}
