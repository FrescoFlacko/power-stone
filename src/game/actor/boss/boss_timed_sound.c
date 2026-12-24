/* @unit 0c08bf90-0c08c074 @fill 00 -extra=a=400 */
/* Final boss: result pose with its timed voices. */

#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"


/* Boss state 21: result poses with timed voices */
void pl_boss_win_pose_update(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        switch (fighter->step2) {
        case 0:
        case 1:
            pl_start_motion(fighter, MOT_BANK_SCENE, MOT_RESULT_A);
            fighter->timer = 40;
            break;
        case 2:
        case 3:
            pl_start_motion(fighter, MOT_BANK_SCENE, MOT_ENTRANCE_B);
            break;
        }
        if (0U) /* no effect: steers SHC's registers */
            pl_start_motion(fighter, MOT_BANK_SCENE, MOT_ENTRANCE_B);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step++;
        break;
    case 1:
        switch (fighter->step2) {
        case 0:
        case 1:
            if (--fighter->timer == 0) {
                fighter->step++;
                snd_play_char_voice(fighter, 1);
                fighter->timer = 118;
            }
            break;
        }
        goto step;
    case 2:
        switch (fighter->step2) {
        case 0:
        case 1:
            if (--fighter->timer == 0) {
                fighter->step++;
                snd_play_char_voice(fighter, 1);
            }
            break;
        }
        goto step;
    case 3:
    step:
        pl_step_motion(fighter);
        break;
    }
}
