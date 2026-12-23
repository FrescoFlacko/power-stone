/* @unit 0c070bf4-0c070d3c */

#include "game/globals.h"
#include "game/protos.h"


void pl_wangtang_aimed_shot_first(Fighter *p)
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
        fx_spawn_15(p, 0);
    }
    if (pl_step_motion(p)) {
        pl_end_action_choose_state(p);
    }
    if (p->timer >= 2 && p->timer <= 22) {
        if (p->pressed & 0x400) {
            p->count_a = 1;
        }
    }
    if (p->timer >= 20 && p->count_a) {
        pl_start_motion(p, 1, 97);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->timer = 0;
        p->count_a = 0;
        p->step2++;
    }
}
