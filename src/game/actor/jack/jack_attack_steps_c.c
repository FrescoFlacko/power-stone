/* @unit 0c073a84-0c073bd4 -macsave=1 */
/* Jack: unused punch combo with stretching arms, last punch and landing. */

#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"


/* Unused Jack stretch punch combo: holds the last punch */
void pl_jack_stretch_combo_hold_last(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (--fighter->timer == 0) {
        fighter->timer = 3;
        fighter->step++;
    }
}

/* Unused Jack stretch punch combo: shortens arm A after the last punch */
void pl_jack_stretch_combo_retract_last(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    fighter->body[fighter->power_form][11].scale.y -= 0.59999996f;
    fighter->body[fighter->power_form][12].scale.z =
        1.0f / fighter->body[fighter->power_form][7].scale.y;
    if (--fighter->timer == 0) {
        fighter->timer = 2;
        fighter->step++;
    }
}

/* Unused Jack stretch punch combo: moves until landing or the end of the motion */
void pl_jack_stretch_combo_land(Fighter *fighter)
{
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (pl_step_motion(fighter) || pl_landed(fighter, 0.0f)) {
        fighter->acc.y = -1.5f;
        fighter->step++;
    }
}

/* Unused Jack stretch punch combo: turns around and ends the action */
void pl_jack_stretch_combo_end(Fighter *fighter)
{
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (pl_step_motion(fighter)) {
        fighter->rot.y = (unsigned short)(fighter->rot.y + ANGLE_180);
        pl_end_action_choose_state(fighter);
    }
}
