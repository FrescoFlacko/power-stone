/* @unit 0c0712d8-0c07164c */
#include "game/globals.h"

extern signed char pl_step_motion(Fighter *);
extern void pl_start_motion(Fighter *, int, int);
extern void pl_end_action_choose_state(Fighter *);
extern void pl_apply_velocity(Fighter *);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void pl_set_velocity_toward_target(Fighter *);
extern void fx_spawn_wangtang_atk24_burst(GameObject *, signed char);
extern int pl_angle_to_target_pos(void *);
extern int pl_stick_dir_angle(Fighter *);
extern void pl_set_velocity_from_move_table(Fighter *, int);
extern int math_atan_angle16(float);
extern float math_signed_sqrt(float);

void pl_wangtang_attack_kind24_phase0(Fighter *p)
{
    if ((p->power_gauge -= 360.0f) < 0) {
        p->power_gauge = 0;
    }
    p->vel.x = p->vel.z = p->vel.y = 0.0f;
    p->acc.x = p->acc.z = p->acc.y = 0.0f;
    pl_start_motion(p, 1, 99);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->timer = 20;
    p->step2++;
}

void pl_wangtang_attack_kind24_phase1(Fighter *p)
{
    pl_set_velocity_toward_target(p);
    p->vel.x = p->vel.x * 2.0f;
    p->vel.y = 0.0f;
    p->vel.z = p->vel.z * 2.0f;
    pl_apply_velocity(p);
    pl_step_motion(p);
    if (--p->timer == 0) {
        if (p->ground_mode == 0) {
            fx_spawn_wangtang_atk24_burst((GameObject *)p, 0);
            fx_spawn_wangtang_atk24_burst((GameObject *)p, 1);
            fx_spawn_wangtang_atk24_burst((GameObject *)p, 2);
            fx_spawn_wangtang_atk24_burst((GameObject *)p, 3);
        } else {
            fx_spawn_wangtang_atk24_burst((GameObject *)p, 0);
            fx_spawn_wangtang_atk24_burst((GameObject *)p, 1);
            fx_spawn_wangtang_atk24_burst((GameObject *)p, 2);
        }
        p->timer = 60;
        p->step2++;
    }
}

void pl_wangtang_attack_kind24_phase2(Fighter *p)
{
    float dx, dy, dz;
    int ang;
    int a;
    int t;

    if (p->held & 0xf0) {
        p->rot.y = pl_angle_to_target_pos(p);
        p->target_yaw = (pl_stick_dir_angle(p) + g_cam_yaw16) & 0xffff;
        pl_set_velocity_from_move_table(p, p->target_yaw);
        pl_apply_velocity(p);
    }
    dx = p->opponent->pos.x - p->pos.x;
    dy = p->opponent->pos.y - p->pos.y;
    dz = p->opponent->pos.z - p->pos.z;
    if (dx == 0.0f) {
        dx = 1e-6f;
    }
    if (dy == 0.0f) {
        dy = 1e-6f;
    }
    if (dz == 0.0f) {
        dz = 1e-6f;
    }
    a = math_atan_angle16(-dz / dx);
    if (dx < 0.0f) {
        a += 0x8000;
    }
    ang = (a + 0x4000) & 0xffff;
    if (math_signed_sqrt(dx * dx + dz * dz) < 300.0f) {
        p->opponent->pos.x -= math_cos_angle16(t = 0x14000 - ang) * 5.0f;
        p->opponent->pos.z -= math_sin_angle16(t) * 5.0f;
    }
    pl_step_motion(p);
    if (p->pressed & 0x200) {
        p->timer++;
    }
    if (--p->timer == 0) {
        if (p->ground_mode == 0) {
            pl_start_motion(p, 1, 100);
            p->motion_dirty_a = p->motion_dirty_b = 1;
            p->step2++;
        } else {
            pl_end_action_choose_state(p);
        }
    }
}

void pl_wangtang_wait_anim_end_f(Fighter *p)
{
    if (pl_step_motion(p)) {
        pl_end_action_choose_state(p);
    }
}

void pl_wangtang_attack_kind24(Fighter *p)
{
    switch (p->step2) {
    case 0:
        pl_wangtang_attack_kind24_phase0(p);
        break;
    case 1:
        pl_wangtang_attack_kind24_phase1(p);
        break;
    case 2:
        pl_wangtang_attack_kind24_phase2(p);
        break;
    case 3:
        pl_wangtang_wait_anim_end_f(p);
        break;
    }
}

void pl_wangtang_state11_update(Fighter *p)
{
    switch (p->step) {
    case 0:
        switch (p->step2) {
        case 0:
            pl_start_motion(p, 3, 2);
            break;
        case 1:
            pl_start_motion(p, 3, 3);
            break;
        case 2:
            pl_start_motion(p, 3, 5);
            break;
        case 3:
            pl_start_motion(p, 3, 6);
            break;
        }
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->step++;
        break;
    case 1:
        pl_step_motion(p);
        break;
    }
}
