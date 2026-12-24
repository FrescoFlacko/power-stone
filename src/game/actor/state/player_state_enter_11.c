/* @unit 0c0a0ccc-0c0a0dd0 */
/* Start of the item guard. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern void pl_vib_start_preset(void *p, int a);
extern void fx_spawn_item_model_flash(Fighter *p);
/* A held item blocks a hit: pushed back for 15 frames, with flash and vibration. */
void pl_enter_state_09(Fighter *fighter)
{
    fighter->state_id = PL_STATE_ITEM_GUARD;
    if (fighter->ground_mode != GROUND_AIR) {
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_GUARD_BLOCK);
    } else {
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_GUARD_BLOCK_AIR);
        fighter->vel.y /= 2.0f;
    }
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    if (fighter->state_prev != PL_STATE_ITEM_GUARD)
        fighter->rot.y = pl_angle_to_opponent(fighter);
    fighter->vel.x = math_cos_angle16(HEADING_BACK - fighter->rot.y) * 10.0f;
    fighter->vel.z = math_sin_angle16(HEADING_BACK - fighter->rot.y) * 10.0f;
    fighter->acc.x = -fighter->vel.x / 15.0f;
    fighter->acc.z = -fighter->vel.z / 15.0f;
    fighter->vel.y = fighter->acc.y = 0;
    *(short *)((char *)fighter + 236) = 15;
    snd_play_side_se(fighter->slot, SE_ITEM_GUARD);
    pl_vib_start_preset(fighter, 10);
    pl_vib_start_preset((void *)((int)fighter->opponent), 6);
    fx_spawn_item_model_flash(fighter);
}
