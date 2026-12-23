/* @unit 0c071c50-0c071e60 */
#include "game/globals.h"
#include "game/protos.h"

typedef Fighter *P;

void pl_wangtang_special2_phase3(P p)
{
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (--p->timer == 0) {
        p->opponent->step = 2;
        p->opponent->timer = 0;
        p->rot.y = pl_angle_to_opponent(p);
        p->vel.x = -(math_cos_angle16(0x14000 - p->rot.y) * 5.0f);
        p->vel.z = -(math_sin_angle16(0x14000 - p->rot.y) * 5.0f);
        p->vel.y = 15.0f;
        p->acc.y = -0.75f;
        p->step++;
    }
}
void pl_wangtang_special2_phase4(P p)
{
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (p->key_flags)
        pl_end_action_choose_state(p);
}
void pl_wangtang_victim_phase0(P p)
{
    if (p->opponent->ctrl != 2)
        pl_end_action_choose_state(p);
}
void pl_wangtang_victim_phase1(P p)
{
    pl_step_motion_owner(p);
    pl_apply_motion_translation(p);
    if (p->key_flags)
        pl_change_state(p, 15, 0);
}
void pl_wangtang_victim_phase2(P p)
{
    switch (p->f0c) {
    case 0:
        pl_step_motion_owner(p);
        pl_apply_motion_translation(p);
        break;
    case 1:
        pl_start_motion_owner(p, 4, 64);
        p->motion_dirty_b = 1;
        p->motion_dirty_a = 1;
        p->effect_flag_b = 1;
        p->effect_flag_c = 1;
        p->f0c++;
    case 2:
        pl_step_motion_owner(p);
        pl_apply_motion_translation(p);
        if (p->key_flags) {
            pl_start_motion_owner(p, 2, 99);
            p->f0c++;
        }
        break;
    case 3:
        pl_step_motion_owner(p);
        pl_apply_motion_translation(p);
        if (p->key_flags)
            pl_change_state(p, 15, 0);
        break;
    }
}
void pl_wangtang_victim_dispatch(P p)
{
    switch (p->step2) {
    case 0:
        pl_wangtang_victim_phase0(p);
        break;
    case 1:
        pl_wangtang_victim_phase1(p);
        break;
    case 2:
        pl_wangtang_victim_phase2(p);
        break;
    }
}
