/* @unit 0c098fbe-0c099390 @fill 00 -extra=a=400 */
#define OWN_pl_landed
#include "game/globals.h"
#include "game/protos.h"

extern char pl_landed(Fighter *p);

void pl_hitreact_12_sub3_update(Fighter *p)
{
    switch (p->f0c) {
    case 0:
        p->f0c = 1;
        pl_start_motion(p, 2, 152);
        p->vel.x = 10.0f;
        p->vel.y = 0.0f;
        p->vel.z = 0.0f;
        p->acc.y = -2.17599988f;
        p->count_b = 40;
        break;
    case 1:
        if (!(p->vel.y < 0.0f && pl_landed(p))) {
            pl_step_motion(p);
            pl_apply_velocity(p);
            pl_apply_acceleration(p);
            pl_mash_reduce_counter(p, (unsigned char *)&p->count_b);
            ui_draw_mash_prompt(p->slot);
        } else {
            p->f0c = 2;
            pl_start_motion(p, 2, 145);
            p->count_c = 60;
        }
        break;
    case 2:
        if (--p->count_c != 0) {
            pl_step_motion(p);
            pl_mash_reduce_counter(p, (unsigned char *)&p->count_b);
            ui_draw_mash_prompt(p->slot);
            break;
        }
        p->f0c = 3;
        p->scale.y = 0.099999994f;
        p->count_c = 120;
        break;
    case 3:
        if (p->count_c)
            p->count_c--;
        if (p->count_b && p->count_c) {
            pl_mash_reduce_counter(p, (unsigned char *)&p->count_b);
            ui_draw_mash_prompt(p->slot);
        } else {
            p->f0c = 4;
            p->scale.y = 1.0f;
        }
        break;
    case 4:
        pl_change_state(p, 15, 1);
        break;
    }
}

void pl_hitreact_12_sub4_update(Fighter *p)
{
    switch (p->f0c) {
    case 0:
        cam_set_shake_ramp(10, 10);
        pl_start_motion(p, 2, 171);
        p->vel.x = -(p->vel.x / 4.0f);
        p->vel.y = 20.0f;
        p->vel.z = -(p->vel.z / 4.0f);
        p->acc.x = 0.0f;
        p->acc.y = -1.08799994f;
        p->acc.z = 0.0f;
        p->count_b = 18;
        p->f0c = 1;
        break;
    case 1:
        pl_step_motion(p);
        pl_apply_velocity(p);
        pl_apply_acceleration(p);
        pl_mash_reduce_counter(p, (unsigned char *)&p->count_b);
        ui_draw_mash_prompt(p->slot);
        if (p->vel.y < 0.0f)
            p->f0c = 2;
        break;
    case 2:
        pl_step_motion(p);
        pl_apply_velocity(p);
        pl_apply_acceleration(p);
        pl_mash_reduce_counter(p, (unsigned char *)&p->count_b);
        ui_draw_mash_prompt(p->slot);
        if (pl_landed(p)) {
            p->count_c = 60;
            p->f0c = 3;
        }
        break;
    case 3:
        if (p->count_c)
            p->count_c--;
        if (p->count_b && p->count_c) {
            pl_step_motion(p);
            pl_mash_reduce_counter(p, (unsigned char *)&p->count_b);
            ui_draw_mash_prompt(p->slot);
        } else {
            p->scale.x = 1.29999995f;
            p->scale.y = 0.099999994f;
            p->scale.z = 1.29999995f;
            p->count_c = 120;
            p->f0c = 4;
        }
        break;
    case 4:
        if (--p->count_c == 0) {
            p->count_c = 3;
            p->f0c = 5;
        }
        break;
    case 5:
        p->scale.x -= 0.099999994f;
        p->scale.y = 0.099999994f;
        p->scale.z -= 0.099999994f;
        if (--p->count_c == 0) {
            p->count_c = 5;
            p->f0c = 6;
        }
        break;
    case 6:
        p->scale.x = 1.0f;
        p->scale.y += 0.29999998f;
        p->scale.z = 1.0f;
        if (--p->count_c == 0) {
            p->count_c = 3;
            p->f0c = 7;
        }
        break;
    case 7:
        p->scale.x = 1.0f;
        p->scale.y -= 0.19999999f;
        p->scale.z = 1.0f;
        if (--p->count_c == 0)
            p->f0c = 8;
        break;
    case 8:
        pl_change_state(p, 15, 1);
        break;
    }
}

void pl_hitreact_12_update(Fighter *p)
{
    k_hitreact_12_handlers[p->step2](p);
}
