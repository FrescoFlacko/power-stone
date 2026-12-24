/* @unit 0c098fbe-0c099390 @fill 00 -extra=a=400 */
/* Hit reaction 12, part 2: caught by a stage object of kind 14 (the first subs are in player_setup.c). */
#define OWN_pl_landed
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern char pl_landed(Fighter *p);

/* Hit reaction 12, sub 3: falls and is flattened */
void pl_hitreact_12_sub3_update(Fighter *fighter)
{
    switch (fighter->step3) {
    case 0:
        fighter->step3 = 1;
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_KNOCKBACK);
        fighter->vel.x = 10.0f;
        fighter->vel.y = 0.0f;
        fighter->vel.z = 0.0f;
        fighter->acc.y = -2.17599988f;
        fighter->count_b = 40;
        break;
    case 1:
        if (!(fighter->vel.y < 0.0f && pl_landed(fighter))) {
            pl_step_motion(fighter);
            pl_apply_velocity(fighter);
            pl_apply_acceleration(fighter);
            pl_mash_reduce_counter(fighter, (unsigned char *)&fighter->count_b);
            ui_draw_mash_prompt(fighter->slot);
        } else {
            fighter->step3 = 2;
            pl_start_motion(fighter, MOT_BANK_COMMON, MOT_DOWN_FRONT);
            fighter->count_c = 60;
        }
        break;
    case 2:
        if (--fighter->count_c != 0) {
            pl_step_motion(fighter);
            pl_mash_reduce_counter(fighter, (unsigned char *)&fighter->count_b);
            ui_draw_mash_prompt(fighter->slot);
            break;
        }
        fighter->step3 = 3;
        fighter->scale.y = 0.099999994f;
        fighter->count_c = 120;
        break;
    case 3:
        if (fighter->count_c)
            fighter->count_c--;
        if (fighter->count_b && fighter->count_c) {
            pl_mash_reduce_counter(fighter, (unsigned char *)&fighter->count_b);
            ui_draw_mash_prompt(fighter->slot);
        } else {
            fighter->step3 = 4;
            fighter->scale.y = 1.0f;
        }
        break;
    case 4:
        pl_change_state(fighter, PL_STATE_DOWN, 1);
        break;
    }
}

/* Hit reaction 12, sub 4: bounces back, lands and is squashed */
void pl_hitreact_12_sub4_update(Fighter *fighter)
{
    switch (fighter->step3) {
    case 0:
        cam_set_shake_ramp(10, 10);
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_LAUNCH_UP_BACK);
        fighter->vel.x = -(fighter->vel.x / 4.0f);
        fighter->vel.y = 20.0f;
        fighter->vel.z = -(fighter->vel.z / 4.0f);
        fighter->acc.x = 0.0f;
        fighter->acc.y = -1.08799994f;
        fighter->acc.z = 0.0f;
        fighter->count_b = 18;
        fighter->step3 = 1;
        break;
    case 1:
        pl_step_motion(fighter);
        pl_apply_velocity(fighter);
        pl_apply_acceleration(fighter);
        pl_mash_reduce_counter(fighter, (unsigned char *)&fighter->count_b);
        ui_draw_mash_prompt(fighter->slot);
        if (fighter->vel.y < 0.0f)
            fighter->step3 = 2;
        break;
    case 2:
        pl_step_motion(fighter);
        pl_apply_velocity(fighter);
        pl_apply_acceleration(fighter);
        pl_mash_reduce_counter(fighter, (unsigned char *)&fighter->count_b);
        ui_draw_mash_prompt(fighter->slot);
        if (pl_landed(fighter)) {
            fighter->count_c = 60;
            fighter->step3 = 3;
        }
        break;
    case 3:
        if (fighter->count_c)
            fighter->count_c--;
        if (fighter->count_b && fighter->count_c) {
            pl_step_motion(fighter);
            pl_mash_reduce_counter(fighter, (unsigned char *)&fighter->count_b);
            ui_draw_mash_prompt(fighter->slot);
        } else {
            fighter->scale.x = 1.29999995f;
            fighter->scale.y = 0.099999994f;
            fighter->scale.z = 1.29999995f;
            fighter->count_c = 120;
            fighter->step3 = 4;
        }
        break;
    case 4:
        if (--fighter->count_c == 0) {
            fighter->count_c = 3;
            fighter->step3 = 5;
        }
        break;
    case 5:
        fighter->scale.x -= 0.099999994f;
        fighter->scale.y = 0.099999994f;
        fighter->scale.z -= 0.099999994f;
        if (--fighter->count_c == 0) {
            fighter->count_c = 5;
            fighter->step3 = 6;
        }
        break;
    case 6:
        fighter->scale.x = 1.0f;
        fighter->scale.y += 0.29999998f;
        fighter->scale.z = 1.0f;
        if (--fighter->count_c == 0) {
            fighter->count_c = 3;
            fighter->step3 = 7;
        }
        break;
    case 7:
        fighter->scale.x = 1.0f;
        fighter->scale.y -= 0.19999999f;
        fighter->scale.z = 1.0f;
        if (--fighter->count_c == 0)
            fighter->step3 = 8;
        break;
    case 8:
        pl_change_state(fighter, PL_STATE_DOWN, 1);
        break;
    }
}

/* Hit reaction 12: calls the handler of the sub phase. */
void pl_hitreact_12_update(Fighter *fighter)
{
    k_hitreact_12_handlers[fighter->step2](fighter);
}
