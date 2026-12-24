/* @unit 0c070b98-0c070bf4 */
/* Wang Tang: start of the unused aimed shots. */

#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"


/* Unused Wang Tang aimed shots: stops and starts motion 96 */
void pl_wangtang_aimed_shot_start(Fighter *fighter)
{
    fighter->vel.y = 0.0f;
    fighter->vel.z = 0.0f;
    fighter->vel.x = 0.0f;
    fighter->acc.y = 0.0f;
    fighter->acc.z = 0.0f;
    fighter->acc.x = 0.0f;
    fighter->ground_mode = GROUND_STAND;
    pl_start_motion(fighter, MOT_BANK_ATTACK, 96);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->timer = 0;
    fighter->count_a = 0;
    fighter->step2++;
}
