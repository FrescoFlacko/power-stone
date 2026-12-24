/* @unit 0c08a6c0-0c08a7d4 @fill 00 */
/* Final boss: reset at the start of a round and the hook that runs once per frame. */

#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern void pl_boss_spawn_hit_bodies(Fighter *);

/* Resets the boss: AI slot, eight hit bodies and part glow */
void pl_boss_reset(Fighter *fighter)
{
    if (fighter->cpu_controlled != 0)
        ai_reset_slot(fighter);
    pl_boss_spawn_hit_bodies(fighter);
    fx_spawn_player_part_glow((GameObject *)fighter);
}

/* Keeps the boss inside the arena, plays its sounds and reads chained attack input */
int pl_boss_update_limits(Fighter *fighter)
{
    fighter->special_flag = PUSH_FIXED;
    fighter->pos.y = 0.0f;
    if (-950.0f > fighter->pos.x)
        fighter->pos.x = -950.0f;
    if (fighter->pos.x > 950.0f)
        fighter->pos.x = 950.0f;
    if (-950.0f > fighter->pos.z)
        fighter->pos.z = -950.0f;
    if (fighter->pos.z > 950.0f)
        fighter->pos.z = 950.0f;
    pl_boss_play_motion_sounds(fighter);
    if (0U) /* no effect: steers SHC's registers */
        fighter->pressed = BTN_A;
    if (fighter->state_id == PL_STATE_SPECIAL) {
        if (fighter->attack_kind == 6 && !fighter->count_b && fighter->step == 2 &&
            !fighter->count_a) {
            if ((4 & fighter->pressed) != 0 && (fighter->held & BTN_X) != 0) {
                fighter->step = 3;
                fighter->count_b = 1;
            }
        } else if (fighter->state_id == PL_STATE_SPECIAL && fighter->attack_kind == 4 &&
                   !fighter->count_b && fighter->timer && fighter->step == 1) {
            if ((4 & fighter->pressed) != 0)
                fighter->count_b = 1;
        }
    }
    return 0;
}
