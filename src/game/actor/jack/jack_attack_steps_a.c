/* @unit 0c073814-0c073920 -macsave=1 */
/* Jack: unused punch combo with stretching arms, second punch. Starts in jack_modes.c
   (pl_jack_stretch_combo_start). */
#include "game/globals.h"
#include "game/protos.h"

typedef struct Obj Obj;

/* Unused Jack stretch punch combo: shortens arm A and stretches arm B */
void pl_jack_stretch_combo_switch_to_b(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    fighter->body[fighter->power_form][11].scale.y -= 0.599999964f;
    fighter->body[fighter->power_form][12].scale.z =
        1.0f / fighter->body[fighter->power_form][11].scale.y;
    fighter->body[fighter->power_form][7].scale.y += 1.0f;
    fighter->body[fighter->power_form][8].scale.z =
        1.0f / fighter->body[fighter->power_form][7].scale.y;
    if (--fighter->timer == 0) {
        fighter->timer = 3;
        fighter->step++;
    }
}

/* Unused Jack stretch punch combo: holds the second punch */
void pl_jack_stretch_combo_hold_b(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (--fighter->timer == 0) {
        fighter->timer = 3;
        fighter->step++;
    }
}
