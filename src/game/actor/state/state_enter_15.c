/* @unit 0c0a0dd0-0c0a0eec -extra=a=400 */
/* Start of the state down. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    short count;
    signed char used;
} Work;
#define RAND(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))

/* Lies on the ground, by `mode` on the back or on the front. */
void pl_enter_state_15(Fighter *fighter, char mode)
{
    fighter->state_id = PL_STATE_DOWN;
    fighter->ground_mode = GROUND_LYING;
    fighter->vel.x = fighter->vel.z = fighter->vel.y = fighter->acc.x = fighter->acc.z = 0.0f;
    fighter->acc.y = fighter->gravity;
    fighter->hit_on[1] = 1;
    pl_reset_pose(fighter);
    fighter->effect_flag_a = 0;
    fighter->effect_flag_b = 0;
    fighter->effect_flag_c = 0;
    switch (mode) {
    case 0:
    default:
        fighter->hit_side = 0;
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_DOWN_BACK);
        break;
    case 1:
        fighter->hit_side = 1;
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_DOWN_FRONT);
        break;
    case 2:
        fighter->hit_side = 0;
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_DOWN_BACK);
        fighter->rot.y = (fighter->rot.y + ANGLE_180) & ANGLE_MASK;
        break;
    case 3:
        fighter->hit_side = 1;
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_DOWN_FRONT);
        fighter->rot.y = (fighter->rot.y + ANGLE_180) & ANGLE_MASK;
        break;
    }
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->push_frame = 0;
    fighter->timer = g_state15_wait_tbl[RAND(32)];
}
