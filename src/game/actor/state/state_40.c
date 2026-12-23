/* @unit 0c0975c8-0c0976fc -extra=a=400 */
#define OWN_g_cam_yaw16
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    short count;
    signed char used;
} Work;
extern int g_cam_yaw16;

void pl_state40_phase0(Fighter *p)
{
    pl_step_motion(p);
    p->rot.y = (p->rot.y + 0x800) & 0xFFFF;
    if (p->timer-- <= 0) {
        p->rot.y = pl_angle_to_opponent(p);
        pl_end_action_choose_state(p);
    }
}

void pl_state40_phase1(Fighter *p)
{
    int d;

    d = g_cam_yaw16 + pl_stick_dir_angle(p);
    d -= p->rot.y;
    d &= 0xFFFF;
    if (d & 0x8000) {
        d |= 0xFFFF0000;
    }
    if (d <= -1456) {
        p->rot.y -= 1456;
    } else if (d >= 1456) {
        p->rot.y += 1456;
    } else {
        p->rot.y += d / 2;
    }
    p->rot.y &= 0xFFFF;
    if (pl_step_motion(p)) {
        p->rot.y = pl_angle_to_opponent(p);
        pl_change_state(p, 10, 15);
    }
}

void pl_state40_phase2(Fighter *p)
{
    if (pl_step_motion(p) || p->timer-- <= 0) {
        pl_end_action_choose_state(p);
    }
}

void pl_state40_update(Fighter *p)
{
    switch (p->step) {
    case 0:
        pl_state40_phase0(p);
        break;
    case 1:
        pl_state40_phase1(p);
        break;
    case 2:
        pl_state40_phase2(p);
        break;
    }
}
