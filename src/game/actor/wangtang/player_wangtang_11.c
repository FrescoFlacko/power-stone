/* @unit 0c071b2c-0c071c50 */
/* Wang Tang: throw 2, the hold and the fall. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

/* Holds the opponent for 20 frames; an opponent outside the power form changes the right hand after 14. */
void pl_wangtang_special2_phase1(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    pl_step_motion_owner(fighter->opponent);
    pl_apply_motion_translation(fighter->opponent);
    if (!(--fighter->count_a)) {
        if (!fighter->opponent->power_form) {
            fighter->opponent->effect_flag_a = 1;
        }
    }
    if (fighter->timer) {
        fighter->timer--;
    } else {
        fighter->step++;
        snd_play_char_voice(fighter->opponent, 12);
        pl_wangtang_special2_phase2(fighter);
    }
}
/* Falls with the opponent at the same height. The landing deals the damage (hit record 50). */
void pl_wangtang_special2_phase2(Fighter *fighter)
{
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    fighter->opponent->pos.y = fighter->pos.y;
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    pl_step_motion_owner(fighter->opponent);
    pl_apply_motion_translation(fighter->opponent);
    if (pl_landed(fighter, 0.0f)) {
        cam_set_shake_ramp(10, 10);
        obj_set_owner_hit_record(fighter, 50);
        obj_force_owner_state27(fighter, 50);
        pl_spawn_floor_impact(fighter);
        pl_start_motion(fighter, MOT_BANK_POWER, 4);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->timer = 17;
        fighter->step++;
    }
}
