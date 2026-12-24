/* @unit 0c073920-0c073a84 -macsave=1 */
/* Jack: unused punch combo with stretching arms, change back to the first arm. */

#include "game/globals.h"
#include "game/protos.h"


/* Unused Jack stretch punch combo: shortens arm B */
void pl_jack_stretch_combo_retract_b(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    fighter->body[fighter->power_form][7].scale.y -= 0.599999964f;
    fighter->body[fighter->power_form][8].scale.z =
        1.0f / fighter->body[fighter->power_form][7].scale.y;
    if (--fighter->timer == 0) {
        fighter->timer = 2;
        fighter->step++;
    }
}

/* Unused Jack stretch punch combo: shortens arm B, stretches arm A and starts motion -98 */
void pl_jack_stretch_combo_switch_to_a(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    fighter->body[fighter->power_form][11].scale.y += 1.0f;
    fighter->body[fighter->power_form][12].scale.z =
        1.0f / fighter->body[fighter->power_form][11].scale.y;
    fighter->body[fighter->power_form][7].scale.y -= 0.599999964f;
    fighter->body[fighter->power_form][8].scale.z =
        1.0f / fighter->body[fighter->power_form][7].scale.y;
    if (--fighter->timer == 0) {
        pl_start_motion(fighter, 1, -98);
        fighter->timer = 3;
        fighter->step++;
    }
}
