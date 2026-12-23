/* @unit 0c06924c-0c0693e2 */

#include "game/globals.h"
#include "game/protos.h"


void pl_falcon_special2_phase2(Fighter *p)
{
    pl_step_motion(p);
    p->opponent->pos = p->pos;
    if (p->timer-- <= 0) {
        p->target_yaw = ((short)p->target_yaw + 352) & 0xffff;
        p->rot.y = (p->rot.y + (short)p->target_yaw) & 0xffff;
        p->opponent->rot.y = (p->rot.y + 0x8000) & 0xffff;
    }
    if (pl_landed(p, 0.0f)) {
        pl_start_motion(p, 4, 3);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->vel.y = 18.0f;
        p->acc.y = -0.89999998f;
        p->vel.x = math_cos_angle16(0x14000 - p->rot.y) * 3.29999995f;
        p->vel.z = math_sin_angle16(0x14000 - p->rot.y) * 3.29999995f;
        p->rot.y = (p->rot.y + 0x8000) & 0xffff;
        cam_set_shake_ramp(10, 10);
        obj_set_owner_hit_record(p, 50);
        obj_force_owner_state27(p, 50);
        p->step++;
        return;
    }
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
}

void pl_falcon_special2_phase3(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (p->vel.y < 0.0f && pl_landed(p, 0.0f)) {
        pl_spawn_hit_effect_with_se(p);
        pl_start_motion(p, 1, 146);
        p->step++;
        return;
    }
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
}
