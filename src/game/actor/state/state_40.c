/* @unit 0c0975c8-0c0976fc -extra=a=400 */
/* State 40: turns on the spot, then attacks. */
#define OWN_g_cam_yaw16
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    short count;
    signed char used;
} Work;
extern int g_cam_yaw16;

/* State 40, phase 0: turns around itself until the time is up. */
void pl_state40_phase0(Fighter *fighter)
{
    pl_step_motion(fighter);
    fighter->rot.y = (fighter->rot.y + 0x800) & ANGLE_MASK;
    if (fighter->timer-- <= 0) {
        fighter->rot.y = pl_angle_to_opponent(fighter);
        pl_end_action_choose_state(fighter);
    }
}

/* State 40, phase 1: aims with the stick, then uses the held item. */
void pl_state40_phase1(Fighter *fighter)
{
    int diff;

    diff = g_cam_yaw16 + pl_stick_dir_angle(fighter);
    diff -= fighter->rot.y;
    diff &= ANGLE_MASK;
    if (diff & ANGLE_SIGN) {
        diff |= ANGLE_SIGN_EXT;
    }
    if (diff <= -1456) {
        fighter->rot.y -= 1456;
    } else if (diff >= 1456) {
        fighter->rot.y += 1456;
    } else {
        fighter->rot.y += diff / 2;
    }
    fighter->rot.y &= ANGLE_MASK;
    if (pl_step_motion(fighter)) {
        fighter->rot.y = pl_angle_to_opponent(fighter);
        pl_change_state(fighter, PL_STATE_ATTACK, MOVE_CLASS_ITEM);
    }
}

/* State 40, phase 2: ends. */
void pl_state40_phase2(Fighter *fighter)
{
    if (pl_step_motion(fighter) || fighter->timer-- <= 0) {
        pl_end_action_choose_state(fighter);
    }
}

/* State 40: phase dispatcher. */
void pl_state40_update(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_state40_phase0(fighter);
        break;
    case 1:
        pl_state40_phase1(fighter);
        break;
    case 2:
        pl_state40_phase2(fighter);
        break;
    }
}
