/* @unit 0c06f4f0-0c06f8a8 */

#include "game/globals.h"
#include "game/protos.h"


void pl_wangtang_dash_punch_hit(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (p->key_flags) {
        pl_start_motion(p, 1, 99);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->step2++;
        p->step2++;
    }
}

void pl_wangtang_dash_punch_recover(Fighter *p)
{
    pl_step_motion(p);
    if (p->key_flags) {
        pl_start_motion(p, 1, 101);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->step2++;
    }
}

void pl_wangtang_dash_punch_end(Fighter *p)
{
    p->attack_kind = 0;
    pl_end_action_choose_state(p);
}

void pl_wangtang_rapid_kick_start(Fighter *p)
{
    char *timer = (char *)&p->work[0];

    p->ground_mode = 0;
    p->vel.x = math_cos_angle16(0x14000 - p->rot.y) * 25.0f;
    p->vel.z = math_sin_angle16(0x14000 - p->rot.y) * 25.0f;
    p->acc.x = -p->vel.x / 15.0f;
    p->acc.z = -p->vel.z / 15.0f;
    p->timer = 3;
    p->vel.y = p->acc.y = 0.0f;
    *timer = 15;
    pl_start_motion(p, 1, 99);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->step2++;
}

void pl_wangtang_rapid_kick_lift(Fighter *p)
{
    char *timer = (char *)&p->work[0];

    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (*timer) {
        (*timer)--;
    } else {
        p->vel.x = p->vel.z = p->acc.x = p->acc.z = 0.0f;
    }
    if (pl_step_motion(p)) {
        p->vel.y = 7.0f;
        p->acc.y = -1.0f;
        pl_start_motion(p, 1, 100);
        obj_set_record_char((GameObject *)p, 115);
        p->count_a = 0;
        p->count_b = 6;
        p->count_c = 3;
        p->ground_mode = 2;
        p->f7200 = 0;
        p->step2++;
    }
}

void pl_wangtang_rapid_kick_loop(Fighter *p)
{
    char *timer = (char *)&p->work[0];

    pl_apply_velocity(p);
    if (*timer) {
        (*timer)--;
    } else {
        p->vel.x = p->vel.z = p->acc.x = p->acc.z = 0.0f;
    }
    if (p->pressed & 0x400) {
        p->count_a++;
    }
    if (pl_step_motion(p)) {
        pl_start_motion(p, 1, 100);
    }
    if (--p->count_b <= 0) {
        if (p->timer) {
            p->timer--;
            obj_set_record_char((GameObject *)p, 115);
            p->f7200 = 0;
            p->count_a = 0;
            p->count_b = 6;
        } else if (p->count_c && (p->count_a || (p->f7200 & 0x400))) {
            if (--p->count_c <= 0) {
                pl_start_motion(p, 1, 102);
                p->motion_dirty_a = p->motion_dirty_b = 1;
                p->timer = 25;
                p->step2++;
            } else {
                obj_set_record_char((GameObject *)p, 115);
                p->f7200 = 0;
                p->count_a = 0;
                p->count_b = 6;
            }
        } else {
            pl_start_motion(p, 1, 101);
            p->step2 = 4;
        }
    }
}

void pl_wangtang_rapid_kick_fall(Fighter *p)
{
    if (p->timer == 0) {
        pl_apply_velocity(p);
        pl_apply_acceleration(p);
    } else {
        p->timer--;
    }
    if (pl_step_motion(p)) {
        p->step2++;
    }
}

void pl_wangtang_rapid_kick_land(Fighter *p)
{
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    pl_step_motion(p);
    if (p->vel.y < 0.0f && pl_landed(p, 0.0f)) {
        pl_start_motion(p, 1, 108);
        p->step2++;
    }
}

void pl_wangtang_wait_anim_end_c(Fighter *p)
{
    if (pl_step_motion(p)) {
        pl_end_action_choose_state(p);
    }
}
