/* @unit 0c071c50-0c071e60 */
/* Wang Tang: end of throw 2, and the victim side of the throws. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef Fighter *P;

/* After 17 frames lets go of the opponent and hops back. */
void pl_wangtang_special2_phase3(P fighter)
{
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (--fighter->timer == 0) {
        fighter->opponent->step = 2;
        fighter->opponent->timer = 0;
        fighter->rot.y = pl_angle_to_opponent(fighter);
        fighter->vel.x = -(math_cos_angle16(HEADING_BASE - fighter->rot.y) * 5.0f);
        fighter->vel.z = -(math_sin_angle16(HEADING_BASE - fighter->rot.y) * 5.0f);
        fighter->vel.y = 15.0f;
        fighter->acc.y = -0.75f;
        fighter->step++;
    }
}
/* Waits for the end of the motion. */
void pl_wangtang_special2_phase4(P fighter)
{
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags)
        pl_end_action_choose_state(fighter);
}
/* Waits until the thrower lets go. */
void pl_wangtang_victim_phase0(P fighter)
{
    if (fighter->opponent->ctrl != PL_CTRL_THROWING)
        pl_end_action_choose_state(fighter);
}
/* Follows the throw motion, then lies down. */
void pl_wangtang_victim_phase1(P fighter)
{
    pl_step_motion_owner(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags)
        pl_change_state(fighter, PL_STATE_DOWN, 0);
}
/* Held until the thrower moves on, then falls through two motions and lies down. */
void pl_wangtang_victim_phase2(P fighter)
{
    switch (fighter->step3) {
    case 0:
        pl_step_motion_owner(fighter);
        pl_apply_motion_translation(fighter);
        break;
    case 1:
        pl_start_motion_owner(fighter, MOT_BANK_POWER, 64);
        fighter->motion_dirty_b = 1;
        fighter->motion_dirty_a = 1;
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
        if (fighter->key_flags)
            pl_change_state(fighter, PL_STATE_DOWN, 0);
        break;
    }
}
/* Runs the victim side of the throw that step2 names. */
void pl_wangtang_victim_dispatch(P fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_wangtang_victim_phase0(fighter);
        break;
    case 1:
        pl_wangtang_victim_phase1(fighter);
        break;
    case 2:
        pl_wangtang_victim_phase2(fighter);
        break;
    }
}
