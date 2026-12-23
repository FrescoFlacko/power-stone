/* @unit 0c08c648-0c08c864 */
#include "game/globals.h"

extern signed char pl_step_motion(Fighter *);
extern signed char pl_landed(Fighter *, float);
extern void pl_start_motion(Fighter *, int, int), pl_apply_velocity(Fighter *),
    pl_apply_acceleration(Fighter *), pl_apply_motion_translation(Fighter *);
extern float math_cos_angle16(int), math_sin_angle16(int);
extern void cam_set_shake_ramp(int, int), obj_set_owner_hit_record(Fighter *, int),
    obj_force_owner_state27(Fighter *, int), pl_spawn_hit_effect_with_se(Fighter *),
    pl_end_action_reset(Fighter *), pl_end_action_choose_state(Fighter *);
extern char _quick_odd_mvn;
void pl_boss_special_id2_phase2(Fighter *p)
{
    pl_step_motion(p);
    p->opponent->pos = p->pos;
    if (p->timer-- <= 0) {
        p->target_yaw = (unsigned short)((short)p->target_yaw + 0x160);
        p->rot.y = (unsigned short)(p->rot.y + (short)p->target_yaw);
        p->opponent->rot.y = (unsigned short)(p->rot.y + 0x8000);
    }
    if (pl_landed(p, 0.0f)) {
        pl_start_motion(p, 4, 3);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->vel.y = 18.0f;
        p->acc.y = -0.9f;
        p->vel.x = math_cos_angle16(0x14000 - p->rot.y) * 3.3f;
        p->vel.z = math_sin_angle16(0x14000 - p->rot.y) * 3.3f;
        p->rot.y = (unsigned short)(p->rot.y + 0x8000);
        cam_set_shake_ramp(10, 10);
        obj_set_owner_hit_record(p, 50);
        obj_force_owner_state27(p, 50);
        p->step++;
        return;
    }
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
}
void pl_boss_special_id2_phase3(Fighter *p)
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
void pl_boss_special_id2_phase4(Fighter *p)
{
    if (pl_step_motion(p))
        pl_end_action_reset(p);
}
void obj_run_phase_handler(Fighter *p)
{
    g_obj_phase_handler_tab[p->step](p);
}
void pl_boss_victim_phase0(Fighter *p)
{
    if (((Fighter *)p->opponent)->state_id != 11)
        pl_end_action_choose_state(p);
}
void pl_boss_victim_phase1(Fighter *p)
{
    if (((Fighter *)p->opponent)->state_id != 11)
        pl_end_action_choose_state(p);
}
void pl_boss_victim_dispatch(Fighter *p)
{
    switch (p->step2) {
    case 0:
        pl_boss_victim_phase0(p);
        break;
    case 1:
        pl_boss_victim_phase1(p);
        break;
    }
}
