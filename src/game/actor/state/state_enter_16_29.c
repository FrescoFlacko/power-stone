/* @unit 0c0a0eec-0c0a10b6 -extra=a=400 */
/* Start of the state get up. */
#define OWN_g_cam_yaw16
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern int g_cam_yaw16;

/* Gets up. With a direction held, or a `mode`, it crawls away first for up to 60 frames; mode 2 goes backwards.
   Otherwise it gets up on the spot, from the back or the front (hit_side); Jack has his own motions. */
void pl_enter_state_16_29(Fighter *fighter, char mode)
{
    fighter->state_id = PL_STATE_GET_UP;
    fighter->ground_mode = GROUND_RISE;
    pl_reset_pose(fighter);
    fighter->effect_flag_a = 0;
    fighter->effect_flag_b = 0;
    fighter->effect_flag_c = 0;
    fighter->timer = 30;
    fighter->count_a = 0;
    fighter->count_c = 0;
    fighter->step_up_timer = 4;
    fighter->hit_on[1] = 1;
    fighter->vel.y = fighter->acc.x = fighter->acc.y = fighter->acc.z = 0.0f;
    if (fighter->stun_meter || fighter->was_stunned) {
        if (fighter->was_stunned)
            fighter->stun_meter = k_pl_stun_limit_by_char[fighter->chara];
        if ((fighter->held & BTN_DIRS) || mode) {
            pl_start_motion(fighter, MOT_BANK_COMMON, MOT_CRAWL_START);
            fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
            fighter->rot.y = pl_angle_to_opponent(fighter);
            fighter->step = 1;
            fighter->timer = 60;
            fighter->count_a = 0;
            fighter->count_b = 4;
            switch (mode) {
            case 0:
                fighter->rot.y = pl_stick_dir_angle(fighter) + g_cam_yaw16;
                fighter->rot.y &= ANGLE_MASK;
                break;
            case 1:
                fighter->count_a = 20;
                break;
            case 2:
                fighter->count_a = 20;
                fighter->rot.y = (unsigned short)(fighter->rot.y + ANGLE_180);
                break;
            }
        } else {
            if (fighter->hit_side) {
                if (fighter->chara != CHARA_JACK)
                    pl_start_motion(fighter, MOT_BANK_COMMON, MOT_GET_UP_FRONT);
                else
                    pl_start_motion(fighter, MOT_BANK_BASIC, MOT_JACK_GET_UP_FRONT);
            } else {
                if (fighter->chara != CHARA_JACK)
                    pl_start_motion(fighter, MOT_BANK_COMMON, MOT_GET_UP_BACK);
                else
                    pl_start_motion(fighter, MOT_BANK_BASIC, MOT_JACK_GET_UP_BACK);
            }
            fighter->count_b = 10;
        }
    } else {
        if (fighter->hit_side) {
            if (fighter->chara != CHARA_JACK)
                pl_start_motion(fighter, MOT_BANK_COMMON, MOT_GET_UP_FRONT);
            else
                pl_start_motion(fighter, MOT_BANK_BASIC, MOT_JACK_GET_UP_FRONT);
        } else {
            if (fighter->chara != CHARA_JACK)
                pl_start_motion(fighter, MOT_BANK_COMMON, MOT_GET_UP_BACK);
            else
                pl_start_motion(fighter, MOT_BANK_BASIC, MOT_JACK_GET_UP_BACK);
        }
        fighter->count_b = 0;
    }
    fighter->hit_side = 0;
}
