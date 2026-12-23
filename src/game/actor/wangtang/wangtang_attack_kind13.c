/* @unit 0c070598-0c070b98 */

#include "game/globals.h"

extern void pl_start_motion(Fighter *p, int bank, int id);
extern void pl_apply_velocity(Fighter *p);
extern void pl_apply_acceleration(Fighter *p);
extern int math_atan_angle16(float x);
extern float math_signed_sqrt(float x);
extern signed char pl_step_motion(Fighter *p);
extern void pl_end_action_choose_state(Fighter *p);
extern void fx_spawn_14(Fighter *, unsigned char);
extern void fx_spawn_15(void *, int);

void pl_wangtang_attack_kind13_phase0(Fighter *p)
{
    if ((p->power_gauge -= 240.0f) < 0) {
        p->power_gauge = 0;
    }
    if (!p->ground_mode) {
        p->vel.y = 0.0f;
        p->acc.z = 0.0f;
        p->acc.y = 0.0f;
        p->acc.x = 0.0f;
        pl_start_motion(p, 1, 96);
    } else {
        p->vel.y = 0.0f;
        p->acc.z = 0.0f;
        p->acc.y = 0.0f;
        p->acc.x = 0.0f;
        pl_start_motion(p, 1, 103);
    }
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->timer = 0;
    p->count_a = 0;
    p->step2++;
}

void pl_wangtang_attack_kind13_phase1(Fighter *p)
{
    float dx;
    float dz;
    float dy;
    float damp;
    int ang;

    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (!p->ground_mode) {
        damp = 10.0f;
    } else {
        damp = 20.0f;
    }
    p->vel.x -= p->vel.x / damp;
    p->vel.y -= p->vel.y / damp;
    p->vel.z -= p->vel.z / damp;
    dx = p->opponent->pos.x - p->pos.x;
    dy = p->opponent->pos.y - p->pos.y;
    dz = p->opponent->pos.z - p->pos.z;
    if (dx == 0.0f) {
        dx = 0.000001f;
    }
    if (dy == 0.0f) {
        dy = 0.000001f;
    }
    if (dz == 0.0f) {
        dz = 0.000001f;
    }
    ang = math_atan_angle16(-dz / dx);
    if (dx < 0.0f) {
        ang += 0x8000;
    }
    p->rot.y = (unsigned short)(ang + 0x4000);
    if (p->ground_mode) {
        ang = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
        if (dy < 0.0f) {
            ang += 0x8000;
        }
        p->rot.x = -(unsigned short)(ang + 0x4000);
    }
    if (pl_step_motion(p)) {
        pl_end_action_choose_state(p);
    }
    if (++p->timer == 14) {
        fx_spawn_14(p, 0);
    }
    if (p->timer >= 2 && p->timer <= 22) {
        if (((unsigned int)p->pressed) & 0x400) {
            p->count_a = 1;
        }
    }
    if (!p->power_gauge)
        return;
    if (p->timer >= 20 && p->count_a) {
        if ((p->power_gauge -= 240.0f) < 0) {
            p->power_gauge = 0;
        }
        if (!p->ground_mode) {
            pl_start_motion(p, 1, 97);
        } else {
            pl_start_motion(p, 1, 104);
        }
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->timer = 0;
        p->count_a = 0;
        p->step2++;
    }
}

void pl_wangtang_attack_kind13_phase2(Fighter *p)
{
    float dx;
    float dz;
    float dy;
    float damp;
    int ang;

    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (!p->ground_mode) {
        damp = 10.0f;
    } else {
        damp = 20.0f;
    }
    p->vel.x -= p->vel.x / damp;
    p->vel.y -= p->vel.y / damp;
    p->vel.z -= p->vel.z / damp;
    dx = p->opponent->pos.x - p->pos.x;
    dy = p->opponent->pos.y - p->pos.y;
    dz = p->opponent->pos.z - p->pos.z;
    if (dx == 0.0f) {
        dx = 0.000001f;
    }
    if (dy == 0.0f) {
        dy = 0.000001f;
    }
    if (dz == 0.0f) {
        dz = 0.000001f;
    }
    ang = math_atan_angle16(-dz / dx);
    if (dx < 0.0f) {
        ang += 0x8000;
    }
    p->rot.y = (unsigned short)(ang + 0x4000);
    if (p->ground_mode) {
        ang = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
        if (dy < 0.0f) {
            ang += 0x8000;
        }
        p->rot.x = -(unsigned short)(ang + 0x4000);
    }
    if (pl_step_motion(p)) {
        pl_end_action_choose_state(p);
    }
    if (++p->timer == 12) {
        fx_spawn_14(p, 1);
    }
    if (p->timer >= 2 && p->timer <= 22) {
        if (((unsigned int)p->pressed) & 0x400) {
            p->count_a = 1;
        }
    }
    if (!p->power_gauge)
        return;
    if (p->timer >= 17 && p->count_a) {
        if ((p->power_gauge -= 360.0f) < 0) {
            p->power_gauge = 0;
        }
        if (!p->ground_mode) {
            pl_start_motion(p, 1, 98);
        } else {
            pl_start_motion(p, 1, 105);
        }
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->timer = 0;
        p->count_a = 0;
        p->step2++;
    }
}

void pl_wangtang_attack_kind13_phase3(Fighter *p)
{
    float dx;
    float dz;
    float dy;
    float damp;
    int ang;

    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (!p->ground_mode) {
        damp = 10.0f;
    } else {
        damp = 20.0f;
    }
    p->vel.x -= p->vel.x / damp;
    p->vel.y -= p->vel.y / damp;
    p->vel.z -= p->vel.z / damp;
    dx = p->opponent->pos.x - p->pos.x;
    dy = p->opponent->pos.y - p->pos.y;
    dz = p->opponent->pos.z - p->pos.z;
    if (dx == 0.0f) {
        dx = 0.000001f;
    }
    if (dy == 0.0f) {
        dy = 0.000001f;
    }
    if (dz == 0.0f) {
        dz = 0.000001f;
    }
    ang = math_atan_angle16(-dz / dx);
    if (dx < 0.0f) {
        ang += 0x8000;
    }
    p->rot.y = (unsigned short)(ang + 0x4000);
    if (p->ground_mode) {
        ang = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
        if (dy < 0.0f) {
            ang += 0x8000;
        }
        p->rot.x = -(unsigned short)(ang + 0x4000);
    }
    if (pl_step_motion(p)) {
        pl_end_action_choose_state(p);
    }
    if (++p->timer == 29) {
        fx_spawn_15(p, 2);
    }
}

void pl_wangtang_attack_kind13(Fighter *p)
{
    switch (p->step2) {
    case 0:
        pl_wangtang_attack_kind13_phase0(p);
        break;
    case 1:
        pl_wangtang_attack_kind13_phase1(p);
        break;
    case 2:
        pl_wangtang_attack_kind13_phase2(p);
        break;
    case 3:
        pl_wangtang_attack_kind13_phase3(p);
        break;
    }
}
