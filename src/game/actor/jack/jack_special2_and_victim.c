/* @unit 0c076a90-0c076d98  */
#include "game/globals.h"
#include "game/protos.h"

typedef void (*PlFunc)(Fighter *);

void pl_jack_special2_phase2(Fighter *p)
{
    pl_step_motion(p);
    p->opponent->pos = p->pos;
    if (p->timer-- <= 0) {
        p->target_yaw = (p->target_yaw + 0x160) & 0xffff;
        p->rot.y = (p->rot.y + p->target_yaw) & 0xffff;
        p->opponent->rot.y = (p->rot.y + 0x8000) & 0xffff;
    }
    if (pl_landed(p, 0.0f)) {
        cam_set_shake_ramp(10, 10);
        p->rot.y = (unsigned short)p->rot.y;
        pl_start_motion(p, 4, 4);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        snd_play_hit_se(1 - p->slot, 3);
        snd_play_char_voice(p->opponent, 12);
        obj_set_owner_hit_record(p, 50);
        obj_force_owner_state27(p, 50);
        p->vel.y = 18.0f;
        p->acc.y = -0.9f;
        p->vel.x = -(math_cos_angle16(0x14000 - p->rot.y) * 3.3f);
        p->vel.z = -(math_sin_angle16(0x14000 - p->rot.y) * 3.3f);
        p->step++;
        return;
    }
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
}

void pl_jack_special2_phase3(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (p->vel.y < 0.0f && pl_landed(p, 0.0f)) {
        pl_start_motion(p, 1, -110);
        p->step++;
        return;
    }
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
}

void pl_jack_special2_phase4(Fighter *p)
{
    if (pl_step_motion(p)) {
        pl_end_action_choose_state(p);
    }
}

void pl_jack_special2_dispatch(Fighter *p)
{
    k_jack_special2_dispatch_handlers[p->step](p);
}

void pl_jack_victim_phase0(Fighter *p)
{
    if (p->opponent->ctrl != 2) {
        pl_end_action_choose_state(p);
    }
}

void pl_jack_victim_phase1(Fighter *p)
{
    pl_step_motion_owner(p);
    pl_apply_motion_translation(p);
    if (p->key_flags) {
        pl_change_state(p, 15, 0);
    }
}

void pl_jack_victim_phase2(Fighter *p)
{
    switch (p->f0c) {
    case 0:
        pl_step_motion_owner(p);
        pl_apply_motion_translation(p);
        break;
    case 1:
        pl_start_motion_owner(p, 4, 60);
        p->motion_dirty_a = p->motion_dirty_b = 1;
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
        if (p->key_flags) {
            pl_change_state(p, 15, 0);
        }
        break;
    }
}

void pl_jack_victim_dispatch(Fighter *p)
{
    switch (p->step2) {
    case 0:
        pl_jack_victim_phase0(p);
        break;
    case 1:
        pl_jack_victim_phase1(p);
        break;
    case 2:
        pl_jack_victim_phase2(p);
        break;
    }
}
