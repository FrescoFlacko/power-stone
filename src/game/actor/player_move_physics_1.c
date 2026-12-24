/* @unit 0c09d89c-0c09da1c */
/* Hit stop, side to the camera and simple movement. */

#include "game/globals.h"
#include "../include/ps1_constants.h"

extern Vec3 g_cam_forward_xz;
extern void pl_update_hitstop_shake(Fighter *, int);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern float math_signed_sqrt(float);

/* Counts the hit stop down and returns 1 while it lasts. Buttons pressed meanwhile are kept in hitstop_pressed. */
int pl_tick_hitstop(Fighter *fighter)
{
    if (fighter->hitstop) {
        fighter->hitstop--;
        fighter->hitstop_pressed = fighter->hitstop_pressed | fighter->pressed;
        if (fighter->power_form) {
            if (fighter->state_id != PL_STATE_ATTACK) {
                if (fighter->state_id != PL_STATE_SPECIAL) {
                    pl_update_hitstop_shake(fighter, 10);
                }
            }
        }
        return 1;
    }
    fighter->hitstop_pressed = fighter->pressed;
    return 0;
}

/* Notes on which side of the screen the fighter looks (`mirror` 1 = to the left), for commands and motions. */
void pl_update_camera_side_flag(Fighter *fighter)
{
    float cos_yaw, sin_yaw;
    float dot_x, dot_z;
    float side;

    cos_yaw = math_cos_angle16(-fighter->rot.y + HEADING_BASE);
    sin_yaw = math_sin_angle16(-fighter->rot.y + HEADING_BASE);
    dot_x = g_cam_forward_xz.x * cos_yaw;
    dot_z = g_cam_forward_xz.z * sin_yaw;
    side = (dot_x + dot_z) / (math_signed_sqrt(cos_yaw * cos_yaw + sin_yaw * sin_yaw) *
                              math_signed_sqrt(g_cam_forward_xz.x * g_cam_forward_xz.x +
                                               g_cam_forward_xz.z * g_cam_forward_xz.z));
    if (side > 0.0f) {
        fighter->mirror = 0;
    } else {
        fighter->mirror = 1;
    }
}

/* Moves by the speed. */
void pl_apply_velocity(Fighter *fighter)
{
    fighter->pos.x += fighter->vel.x;
    fighter->pos.z += fighter->vel.z;
    fighter->pos.y += fighter->vel.y;
}

/* Changes the speed by the acceleration. */
void pl_apply_acceleration(Fighter *fighter)
{
    fighter->vel.x += fighter->acc.x;
    fighter->vel.z += fighter->acc.z;
    fighter->vel.y += fighter->acc.y;
}

/* Changes the fall speed by the gravity of the character. */
void pl_apply_gravity(Fighter *fighter)
{
    fighter->vel.y += fighter->gravity;
}
