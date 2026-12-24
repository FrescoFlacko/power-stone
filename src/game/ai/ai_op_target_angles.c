/* @unit 0c052630-0c0526a0 -extra=a=400 */
/* AI helpers: the own heading and the direction of the opponent. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"


/* Returns the opponent angle relative to the fighter yaw */
int ai_calc_relative_angle_to_opponent(Fighter *fighter)
{
    float dx;
    float dz;
    int angle;

    dx = fighter->opponent->pos.x - fighter->pos.x;
    dz = fighter->opponent->pos.z - fighter->pos.z;
    if (dx == 0.0f) {
        dx = 9.99999997e-07f;
    }
    angle = math_atan_angle16(-dz / dx);
    if (dx < 0.0f) {
        angle += ANGLE_180;
    }
    angle += 0x5000;
    angle -= fighter->rot.y;
    angle += 0x1000;
    return (unsigned short)angle;
}

/* Returns the fighter yaw */
int ai_get_yaw(Fighter *fighter)
{
    int angle = fighter->rot.y;

    return (unsigned short)angle;
}
