/* @unit 0c0834c0-0c0835dc -extra=a=400 */
/* Rouge: end of the unused throw 1 and start of throw 2. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    short count;
    signed char used;
} Work;

/* Unused Rouge throw 1, phase 1: impact, damage and end */
void pl_rouge_special_id1_phase1(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (--fighter->count_a == 0 && !fighter->opponent->power_form) {
        fighter->opponent->effect_flag_a = 1;
    }
    if (--fighter->timer == 0) {
        obj_set_owner_hit_record(fighter, 51);
        cam_set_shake_ramp(10, 10);
    }
    if (fighter->key_flags) {
        pl_end_action_choose_state(fighter);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    }
}

/* Throw 2, phase 0: puts the opponent in Rouge's place, turned around, and starts both motions. */
void pl_rouge_special_id4(Fighter *fighter)
{
    fighter->opponent->pos = fighter->pos;
    fighter->opponent->rot.y = (fighter->rot.y + ANGLE_180) & ANGLE_MASK;
    pl_start_motion(fighter, MOT_BANK_POWER, 2);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    pl_start_motion_owner(fighter->opponent, MOT_BANK_POWER, 55);
    fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
    fighter->opponent->effect_flag_b = 1;
    fighter->opponent->effect_flag_c = 1;
    fighter->timer = 0;
    fighter->count_a = 85;
    fighter->step++;
    fighter->opponent->step2 = 2;
    fighter->opponent->step3 = 0;
}
