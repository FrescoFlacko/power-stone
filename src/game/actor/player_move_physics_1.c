/* @unit 0c09d89c-0c09da1c */

#include "game/globals.h"

extern Vec3 g_cam_forward_xz;
extern void pl_update_hitstop_shake(Fighter *, int);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern float math_signed_sqrt(float);

int pl_tick_hitstop(Fighter *p)
{
    if (p->hitstop) {
        p->hitstop--;
        p->f7200 = p->f7200 | p->pressed;
        if (p->power_form) {
            if (p->state_id != 10) {
                if (p->state_id != 11) {
                    pl_update_hitstop_shake(p, 10);
                }
            }
        }
        return 1;
    }
    p->f7200 = p->pressed;
    return 0;
}

void pl_update_camera_side_flag(Fighter *p)
{
    float c, s;
    float a, b;
    float side;

    c = math_cos_angle16(-p->rot.y + 0x14000);
    s = math_sin_angle16(-p->rot.y + 0x14000);
    a = g_cam_forward_xz.x * c;
    b = g_cam_forward_xz.z * s;
    side = (a + b) / (math_signed_sqrt(c * c + s * s) *
                      math_signed_sqrt(g_cam_forward_xz.x * g_cam_forward_xz.x +
                                       g_cam_forward_xz.z * g_cam_forward_xz.z));
    if (side > 0.0f) {
        p->mirror = 0;
    } else {
        p->mirror = 1;
    }
}

void pl_apply_velocity(Fighter *p)
{
    p->pos.x += p->vel.x;
    p->pos.z += p->vel.z;
    p->pos.y += p->vel.y;
}

void pl_apply_acceleration(Fighter *p)
{
    p->vel.x += p->acc.x;
    p->vel.z += p->acc.z;
    p->vel.y += p->acc.y;
}

void pl_apply_gravity(Fighter *p)
{
    p->vel.y += p->gravity;
}
