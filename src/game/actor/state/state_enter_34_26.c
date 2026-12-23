/* @unit 0c0a0370-0c0a066c -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"


void pl_enter_state_34(Fighter *p, char quiet)
{
    float top;
    float bottom;

    p->state_id = 34;
    p->ground_mode = 2;
    pl_timer_disable(p);
    p->f721c = 0;
    if (((Fighter *)p->near_obj)) {
        if (obj_can_interact((GameObject *)(((Fighter *)p->near_obj)), 1, p->slot)) {
            if (quiet == 0) {
                p->rot.y = math_angle_between_points_xz(&p->pos, &((Fighter *)p->near_obj)->pos);
            }
            p->pos.x =
                ((Fighter *)p->near_obj)->pos.x - math_cos_angle16(0x14000 - p->rot.y) * 10.0f;
            p->pos.z =
                ((Fighter *)p->near_obj)->pos.z - math_sin_angle16(0x14000 - p->rot.y) * 10.0f;
            if ((top = hit_get_body_top_or_bottom(((Fighter *)p->near_obj), 0)) < hit_get_body_top_or_bottom(p, 0)) {
                p->pos.y = top - hit_get_body_height(p);
            }
            if ((bottom = hit_get_body_top_or_bottom(((Fighter *)p->near_obj), 1)) > hit_get_body_top_or_bottom(p, 1)) {
                p->pos.y = bottom;
            }
        }
    }
    p->vel.x = p->vel.z = p->vel.y = p->acc.x = p->acc.z = p->acc.y = 0.0f;
    if (quiet == 0) {
        snd_play_side_se(p->slot, 14);
        snd_play_char_voice(p, 15);
        pl_start_motion(p, 2, 211);
        p->step = 1;
        p->timer = 15;
    } else {
        pl_start_motion(p, 2, 212);
    }
    p->motion_dirty_a = p->motion_dirty_b = 1;
}

void pl_enter_state_26(Fighter *p, char quiet)
{
    float top;
    float bottom;

    p->state_id = 26;
    p->ground_mode = 2;
    pl_timer_disable(p);
    p->f721c = 0;
    if (((Fighter *)p->near_obj)) {
        if (obj_can_interact((GameObject *)(((Fighter *)p->near_obj)), 2, p->slot)) {
            p->rot.y = ((Fighter *)p->near_obj)->rot.y;
            p->pos.x =
                ((Fighter *)p->near_obj)->pos.x - math_cos_angle16(0x14000 - p->rot.y) * 10.0f;
            p->pos.z =
                ((Fighter *)p->near_obj)->pos.z - math_sin_angle16(0x14000 - p->rot.y) * 10.0f;
            if ((top = hit_get_body_top_or_bottom(((Fighter *)p->near_obj), 0)) < hit_get_body_top_or_bottom(p, 0)) {
                p->pos.y = top - hit_get_body_height(p);
            }
            if ((bottom = hit_get_body_top_or_bottom(((Fighter *)p->near_obj), 1)) > hit_get_body_top_or_bottom(p, 1)) {
                p->pos.y = bottom;
            }
        }
    }
    p->vel.x = p->vel.z = p->vel.y = p->acc.x = p->acc.z = p->acc.y = 0.0f;
    if (quiet == 0) {
        snd_play_side_se(p->slot, 14);
        snd_play_char_voice(p, 15);
        pl_start_motion(p, 2, 215);
        p->step = 1;
        p->timer = 15;
    } else {
        pl_start_motion(p, 2, 216);
    }
    p->motion_dirty_a = p->motion_dirty_b = 1;
}
