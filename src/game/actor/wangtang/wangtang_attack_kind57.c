/* @unit 0c070e84-0c0712d8 */
#include "game/globals.h"

extern signed char pl_step_motion(Fighter *);
extern void pl_start_motion(Fighter *, int, int);
extern void pl_end_action_choose_state(Fighter *);
extern void pl_start_hit_freeze(void *, int);
extern int math_atan_angle16(float);
extern float math_signed_sqrt(float);
extern void fx_spawn_15(void *, int);
extern void fx_spawn_16(GameObject *, char);

void pl_wangtang_aimed_shot_last(Fighter *p)
{
    float dx, dy, dz;
    int a;
    int b;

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
    p->rot.y = (a + 0x4000) & 0xffff;
    b = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
    if (dy < 0.0f) {
        b += 0x8000;
    }
    p->rot.x = -((b + 0x4000) & 0xffff);
    p->timer++;
    if (p->timer == 14) {
        fx_spawn_15(p, 2);
    }
    if (pl_step_motion(p)) {
        pl_end_action_choose_state(p);
    }
}

void pl_wangtang_attack_kind57_phase0(Fighter *p)
{
    p->vel.x = p->vel.z = p->vel.y = 0.0f;
    p->acc.x = p->acc.z = p->acc.y = 0.0f;
    if (p->ground_mode == 0) {
        pl_start_motion(p, 1, 101);
    } else {
        pl_start_motion(p, 1, 112);
    }
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->timer = 0;
    p->count_a = 0;
    p->step2++;
}

void pl_wangtang_attack_kind57_phase1(Fighter *p)
{
    float dx, dy, dz;
    int a;
    int b;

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
    p->rot.y = (a + 0x4000) & 0xffff;
    b = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
    if (dy < 0.0f) {
        b += 0x8000;
    }
    pl_step_motion(p);
    p->timer++;
    if (p->timer == 1) {
        fx_spawn_16((GameObject *)p, p->power_level);
        p->timer = 70;
        p->count_a = 0;
        p->step2++;
    }
}

void pl_wangtang_attack_kind57_phase2(Fighter *p)
{
    float dx, dy, dz;
    int a;
    int b;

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
    p->rot.y = (a + 0x4000) & 0xffff;
    b = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
    if (dy < 0.0f) {
        b += 0x8000;
    }
    pl_step_motion(p);
    if (--p->timer == 0) {
        if (p->ground_mode == 0) {
            pl_start_motion(p, 1, 102);
        } else {
            pl_start_motion(p, 1, 113);
        }
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->timer = 0;
        p->count_a = 0;
        p->step2++;
    }
    if (p->timer == 41) {
        pl_start_hit_freeze(p, 0);
    }
}

void pl_wangtang_attack_kind57_phase3(Fighter *p)
{
    float dx, dy, dz;
    int a;
    int b;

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
    p->rot.y = (a + 0x4000) & 0xffff;
    b = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
    if (dy < 0.0f) {
        b += 0x8000;
    }
    if (pl_step_motion(p)) {
        pl_start_motion(p, 1, 111);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->step2++;
    }
}

void pl_wangtang_wait_anim_end_e(Fighter *p)
{
    if (pl_step_motion(p)) {
        pl_end_action_choose_state(p);
    }
}

void pl_wangtang_attack_kind57(Fighter *p)
{
    switch (p->step2) {
    case 0:
        pl_wangtang_attack_kind57_phase0(p);
        break;
    case 1:
        pl_wangtang_attack_kind57_phase1(p);
        break;
    case 2:
        pl_wangtang_attack_kind57_phase2(p);
        break;
    case 3:
        pl_wangtang_attack_kind57_phase3(p);
        break;
    case 4:
        pl_wangtang_wait_anim_end_e(p);
        break;
    }
}
