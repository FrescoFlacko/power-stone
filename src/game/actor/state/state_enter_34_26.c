/* @unit 0c0a0370-0c0a066c -extra=a=400 */
/* Start of the states climb and climb on a front. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"


/* Climb: goes to the pole, within its height. With `quiet` the fighter was already there and does not turn. */
void pl_enter_state_34(Fighter *fighter, char quiet)
{
    float top;
    float bottom;

    fighter->state_id = PL_STATE_CLIMB;
    fighter->ground_mode = GROUND_AIR;
    pl_timer_disable(fighter);
    fighter->air_attack_count = 0;
    if (((Fighter *)fighter->near_obj)) {
        if (obj_can_interact((GameObject *)(((Fighter *)fighter->near_obj)), INTERACT_CLIMB,
                             fighter->slot)) {
            if (quiet == 0) {
                fighter->rot.y = math_angle_between_points_xz(&fighter->pos,
                                                              &((Fighter *)fighter->near_obj)->pos);
            }
            fighter->pos.x = ((Fighter *)fighter->near_obj)->pos.x -
                             math_cos_angle16(HEADING_BASE - fighter->rot.y) * 10.0f;
            fighter->pos.z = ((Fighter *)fighter->near_obj)->pos.z -
                             math_sin_angle16(HEADING_BASE - fighter->rot.y) * 10.0f;
            if ((top = hit_get_body_top_or_bottom(((Fighter *)fighter->near_obj), 0)) <
                hit_get_body_top_or_bottom(fighter, 0)) {
                fighter->pos.y = top - hit_get_body_height(fighter);
            }
            if ((bottom = hit_get_body_top_or_bottom(((Fighter *)fighter->near_obj), 1)) >
                hit_get_body_top_or_bottom(fighter, 1)) {
                fighter->pos.y = bottom;
            }
        }
    }
    fighter->vel.x = fighter->vel.z = fighter->vel.y = fighter->acc.x = fighter->acc.z =
        fighter->acc.y = 0.0f;
    if (quiet == 0) {
        snd_play_side_se(fighter->slot, SE_GRAB);
        snd_play_char_voice(fighter, VOICE_GRAB);
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_CLIMB_GRAB);
        fighter->step = 1;
        fighter->timer = 15;
    } else {
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_CLIMB_HOLD);
    }
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
}

/* Climb on a front: goes to it and faces the way it does. */
void pl_enter_state_26(Fighter *fighter, char quiet)
{
    float top;
    float bottom;

    fighter->state_id = PL_STATE_CLIMB_FRONT;
    fighter->ground_mode = GROUND_AIR;
    pl_timer_disable(fighter);
    fighter->air_attack_count = 0;
    if (((Fighter *)fighter->near_obj)) {
        if (obj_can_interact((GameObject *)(((Fighter *)fighter->near_obj)), INTERACT_CLIMB_FRONT,
                             fighter->slot)) {
            fighter->rot.y = ((Fighter *)fighter->near_obj)->rot.y;
            fighter->pos.x = ((Fighter *)fighter->near_obj)->pos.x -
                             math_cos_angle16(HEADING_BASE - fighter->rot.y) * 10.0f;
            fighter->pos.z = ((Fighter *)fighter->near_obj)->pos.z -
                             math_sin_angle16(HEADING_BASE - fighter->rot.y) * 10.0f;
            if ((top = hit_get_body_top_or_bottom(((Fighter *)fighter->near_obj), 0)) <
                hit_get_body_top_or_bottom(fighter, 0)) {
                fighter->pos.y = top - hit_get_body_height(fighter);
            }
            if ((bottom = hit_get_body_top_or_bottom(((Fighter *)fighter->near_obj), 1)) >
                hit_get_body_top_or_bottom(fighter, 1)) {
                fighter->pos.y = bottom;
            }
        }
    }
    fighter->vel.x = fighter->vel.z = fighter->vel.y = fighter->acc.x = fighter->acc.z =
        fighter->acc.y = 0.0f;
    if (quiet == 0) {
        snd_play_side_se(fighter->slot, SE_GRAB);
        snd_play_char_voice(fighter, VOICE_GRAB);
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_CLIMB_FRONT_GRAB);
        fighter->step = 1;
        fighter->timer = 15;
    } else {
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_CLIMB_FRONT_HOLD);
    }
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
}
