/* @unit 0c070d3c-0c070e84 */
/* Wang Tang: second of three aimed shots that the game never uses. */

#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"


/* Unused Wang Tang aimed shots: aims, fires shot 1 and tests for the next */
void pl_wangtang_aimed_shot_second(Fighter *fighter)
{
    float dx, dy, dz;
    int yaw;
    int pitch;

    dx = fighter->opponent->pos.x - fighter->pos.x;
    dy = fighter->opponent->pos.y - fighter->pos.y;
    dz = fighter->opponent->pos.z - fighter->pos.z;
    if (dx == 0.0f) {
        dx = 1e-6f;
    }
    if (dy == 0.0f) {
        dy = 1e-6f;
    }
    if (dz == 0.0f) {
        dz = 1e-6f;
    }
    yaw = math_atan_angle16(-dz / dx);
    if (dx < 0.0f) {
        yaw += ANGLE_180;
    }
    fighter->rot.y = (yaw + ANGLE_90) & ANGLE_MASK;
    pitch = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
    if (dy < 0.0f) {
        pitch += ANGLE_180;
    }
    fighter->rot.x = -((pitch + ANGLE_90) & ANGLE_MASK);
    fighter->timer++;
    if (fighter->timer == 12) {
        fx_spawn_15(fighter, 1);
    }
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
    }
    if (fighter->timer >= 2 && fighter->timer <= 22) {
        if (fighter->pressed & BTN_X) {
            fighter->count_a = 1;
        }
    }
    if (fighter->timer >= 17 && fighter->count_a) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 96);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->timer = 0;
        fighter->count_a = 0;
        fighter->step2++;
    }
}
