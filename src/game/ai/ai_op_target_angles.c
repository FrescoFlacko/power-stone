/* @unit 0c052630-0c0526a0 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"


int ai_calc_relative_angle_to_opponent(Fighter *p)
{
    float dx;
    float dz;
    int a;

    dx = p->opponent->pos.x - p->pos.x;
    dz = p->opponent->pos.z - p->pos.z;
    if (dx == 0.0f) {
        dx = 9.99999997e-07f;
    }
    a = math_atan_angle16(-dz / dx);
    if (dx < 0.0f) {
        a += 0x8000;
    }
    a += 0x5000;
    a -= p->rot.y;
    a += 0x1000;
    return (unsigned short)a;
}

int ai_get_yaw(Fighter *p)
{
    int a = p->rot.y;

    return (unsigned short)a;
}
