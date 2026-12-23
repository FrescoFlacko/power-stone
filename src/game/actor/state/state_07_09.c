/* @unit 0c0942dc-0c09468c */

#include "game/globals.h"
#include "game/protos.h"

extern void fx_spawn_player_afterimage(int slot, int arg);
extern signed char hit_calc_step_up_height(Fighter *p, float arg, float *out);

void pl_state07_phase0(Fighter *p)
{
    p->rot.y = pl_angle_to_opponent(p);
    pl_step_motion(p);
    switch ((p->motion_bank << 8) + p->motion_id) {
    case 20:
        if (p->motion_frame == 15) {
            snd_play_floor_step_se(p->slot, p->surface_type);
        }
        break;
    case 21:
        if (p->motion_frame == 15) {
            snd_play_floor_step_se(p->slot, p->surface_type);
        }
        break;
    case 22:
        if (p->motion_frame == 10) {
            snd_play_floor_step_se(p->slot, p->surface_type);
        }
        break;
    case 23:
        if (p->motion_frame == 10) {
            snd_play_floor_step_se(p->slot, p->surface_type);
        }
        break;
    }
    switch (p->step2) {
    case 0:
        if (pl_no_ground(p)) {
            pl_apply_gravity(p);
        } else {
            p->vel.y = 0.0f;
        }
        if (--p->timer > 0) {
            pl_apply_velocity(p);
            pl_apply_acceleration(p);
        } else if (pl_no_ground(p)) {
            pl_start_motion(p, 0, 8);
            p->motion_dirty_a = p->motion_dirty_b = 1;
            p->vel.x = p->vel.z = 0.0f;
            p->acc.x = p->acc.z = 0.0f;
            p->step2++;
        } else {
            p->vel.x = p->vel.z = p->vel.y = 0.0f;
            p->acc.x = p->acc.z = p->acc.y = 0.0f;
            pl_end_action_choose_state(p);
        }
        break;
    case 1:
        pl_apply_gravity(p);
        pl_apply_velocity(p);
        pl_step_motion(p);
        if (p->vel.y < 0.0f && pl_landed(p, 0.0f)) {
            pl_end_action_choose_state(p);
        }
        break;
    }
    if (p->motion_frame == 1) {
        fx_spawn_player_afterimage(p->slot, 1);
    }
}

void pl_state07_phase1(Fighter *p)
{
    pl_step_motion(p);
    if (p->motion_frame == 5) {
        snd_play_floor_step_se(p->slot, p->surface_type);
    }
    if (hit_calc_step_up_height(p, 60.0f, &p->f7258) == 2) {
        p->pos.y += p->f7258;
    }
    if (p->timer-- != 0) {
        p->rot.y = pl_angle_to_opponent(p);
        p->target_yaw = (p->rot.y + (*(short *)&p->f7244)) & 0xffff;
        p->pos.x += math_cos_angle16(0x14000 - p->target_yaw) * p->move_speed;
        p->pos.z += math_sin_angle16(0x14000 - p->target_yaw) * p->move_speed;
    } else {
        pl_end_action_choose_state(p);
        return;
    }
    if (p->motion_frame == 1) {
        fx_spawn_player_afterimage(p->slot, 1);
    }
}

void pl_state07_update(Fighter *p)
{
    switch (p->step) {
    case 0:
        pl_state07_phase0(p);
        break;
    case 1:
        pl_state07_phase1(p);
        break;
    }
}

void pl_state09_phase0(Fighter *p)
{
    if (p->ground_mode != 2) {
        pl_start_motion(p, 2, 110);
    } else {
        pl_start_motion(p, 2, 114);
    }
    p->count_a = 20;
    p->motion_dirty_a = 0;
    p->motion_dirty_b = 6;
    p->step++;
}

void pl_state09_phase1(Fighter *p)
{
    pl_step_motion(p);
    if (p->count_a) {
        p->count_a--;
    }
    if (!p->opponent->record_id && !p->count_a) {
        pl_end_action_choose_state(p);
    }
}

void pl_state09_update(Fighter *p)
{
    if (p->timer) {
        pl_apply_velocity(p);
        pl_apply_acceleration(p);
        p->timer--;
    }
    switch (p->step) {
    case 0:
        pl_state09_phase0(p);
        break;
    case 1:
        pl_state09_phase1(p);
        break;
    }
}
