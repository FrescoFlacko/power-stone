/* @unit 0c06f4f0-0c06f8a8 */
/* Wang Tang: end of the dash punch, and the rapid kicks. The game uses neither. */

#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"


/* Unused Wang Tang dash punch: motion after a hit */
void pl_wangtang_dash_punch_hit(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 99);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step2++;
        fighter->step2++;
    }
}

/* Unused Wang Tang dash punch: recovery motion */
void pl_wangtang_dash_punch_recover(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (fighter->key_flags) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 101);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step2++;
    }
}

/* Unused dash punch: ends the attack. */
void pl_wangtang_dash_punch_end(Fighter *fighter)
{
    fighter->attack_kind = 0;
    pl_end_action_choose_state(fighter);
}

/* Unused Wang Tang rapid kicks: dash start */
void pl_wangtang_rapid_kick_start(Fighter *fighter)
{
    char *timer = (char *)&fighter->work[0];

    fighter->ground_mode = GROUND_STAND;
    fighter->vel.x = math_cos_angle16(HEADING_BASE - fighter->rot.y) * 25.0f;
    fighter->vel.z = math_sin_angle16(HEADING_BASE - fighter->rot.y) * 25.0f;
    fighter->acc.x = -fighter->vel.x / 15.0f;
    fighter->acc.z = -fighter->vel.z / 15.0f;
    fighter->timer = 3;
    fighter->vel.y = fighter->acc.y = 0.0f;
    *timer = 15;
    pl_start_motion(fighter, MOT_BANK_ATTACK, 99);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->step2++;
}

/* Unused Wang Tang rapid kicks: dash end and lift off */
void pl_wangtang_rapid_kick_lift(Fighter *fighter)
{
    char *timer = (char *)&fighter->work[0];

    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (*timer) {
        (*timer)--;
    } else {
        fighter->vel.x = fighter->vel.z = fighter->acc.x = fighter->acc.z = 0.0f;
    }
    if (pl_step_motion(fighter)) {
        fighter->vel.y = 7.0f;
        fighter->acc.y = -1.0f;
        pl_start_motion(fighter, MOT_BANK_ATTACK, 100);
        obj_set_record_char((GameObject *)fighter, 115);
        fighter->count_a = 0;
        fighter->count_b = 6;
        fighter->count_c = 3;
        fighter->ground_mode = GROUND_AIR;
        fighter->hitstop_pressed = 0;
        fighter->step2++;
    }
}

/* Unused Wang Tang rapid kicks: repeats kicks while the button is pressed */
void pl_wangtang_rapid_kick_loop(Fighter *fighter)
{
    char *timer = (char *)&fighter->work[0];

    pl_apply_velocity(fighter);
    if (*timer) {
        (*timer)--;
    } else {
        fighter->vel.x = fighter->vel.z = fighter->acc.x = fighter->acc.z = 0.0f;
    }
    if (fighter->pressed & BTN_X) {
        fighter->count_a++;
    }
    if (pl_step_motion(fighter)) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 100);
    }
    if (--fighter->count_b <= 0) {
        if (fighter->timer) {
            fighter->timer--;
            obj_set_record_char((GameObject *)fighter, 115);
            fighter->hitstop_pressed = 0;
            fighter->count_a = 0;
            fighter->count_b = 6;
        } else if (fighter->count_c && (fighter->count_a || (fighter->hitstop_pressed & 0x400))) {
            if (--fighter->count_c <= 0) {
                pl_start_motion(fighter, MOT_BANK_ATTACK, 102);
                fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
                fighter->timer = 25;
                fighter->step2++;
            } else {
                obj_set_record_char((GameObject *)fighter, 115);
                fighter->hitstop_pressed = 0;
                fighter->count_a = 0;
                fighter->count_b = 6;
            }
        } else {
            pl_start_motion(fighter, MOT_BANK_ATTACK, 101);
            fighter->step2 = 4;
        }
    }
}

/* Unused rapid kicks: waits, then falls to the end of the motion. */
void pl_wangtang_rapid_kick_fall(Fighter *fighter)
{
    if (fighter->timer == 0) {
        pl_apply_velocity(fighter);
        pl_apply_acceleration(fighter);
    } else {
        fighter->timer--;
    }
    if (pl_step_motion(fighter)) {
        fighter->step2++;
    }
}

/* Unused Wang Tang rapid kicks: fall and landing */
void pl_wangtang_rapid_kick_land(Fighter *fighter)
{
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    pl_step_motion(fighter);
    if (fighter->vel.y < 0.0f && pl_landed(fighter, 0.0f)) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 108);
        fighter->step2++;
    }
}

/* Waits for the end of the motion. */
void pl_wangtang_wait_anim_end_c(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
    }
}
