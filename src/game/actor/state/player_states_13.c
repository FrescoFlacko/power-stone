/* @unit 0c0976fc-0c09788c */
/* The states swing (41) and transform (42). */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern void pl_valgas_transform_update();
/* Swing, step 0: hangs below the object, then leaps off in the direction it faces. */
void pl_state41_phase_launch(Fighter *fighter)
{
    char contact;
    Fighter *bar;
    if (pl_step_motion(fighter) && fighter->count_a == 0) {
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_HANG);
        fighter->count_a++;
    }
    if ((contact = hit_find_interactable_contact(fighter, INTERACT_SWING))) {
        bar = fighter->contacts[contact - 1];
        fighter->pos.x = bar->pos.x;
        fighter->pos.z = bar->pos.z;
        fighter->pos.y = bar->pos.y - hit_get_body_height(fighter);
    }
    if (--fighter->timer == 0) {
        fighter->vel.x = math_cos_angle16(HEADING_BASE - fighter->rot.y) * 5.0f;
        fighter->vel.z = math_sin_angle16(HEADING_BASE - fighter->rot.y) * 5.0f;
        fighter->acc.x = fighter->acc.z = 0.0f;
        fighter->vel.y = 18.0f;
        fighter->acc.y = -1.5f;
        pl_start_motion(fighter, MOT_BANK_BASIC, MOT_FALL_AFTER_MOVE);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step++;
    }
}
/* Swing, step 1: flies until the landing. */
void pl_state41_phase_air(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (fighter->vel.y < 0.0f && pl_landed(fighter, 0.0f)) {
        pl_spawn_hit_effect_with_se(fighter);
        pl_change_state(fighter, PL_STATE_LAND, 0);
        return;
    }
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
}
/* Swing: step dispatcher. */
void pl_state41_update(Fighter *fighter)
{
    switch (fighter->step) {
    case 1:
        pl_state41_phase_air(fighter);
        break;
    case 0:
    case 2:
        pl_state41_phase_launch(fighter);
        break;
    }
}
/* Transform. */
void pl_state42_update()
{
    pl_valgas_transform_update();
}
