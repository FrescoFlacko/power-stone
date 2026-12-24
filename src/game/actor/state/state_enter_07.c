/* @unit 0c09f6a8-0c09f8e0 @fill 00 -macsave=1 -extra=a=400 */
/* Start of the states sidestep and round lost. */

#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    char pad0[0x40];
    float f40;
    float f44;
    short f48;
    short f4a;
} CharSubParam;

extern CharSubParam g_pl_char_param_tbl[][2];


/* Sidestep. Moves 10 and 11 circle around the opponent to one side; move_speed is the length of the arc per frame.
   The others hop in one of eight directions with values of the character. The first frames cannot be hit. */
void pl_enter_state_07(Fighter *fighter, char move)
{
    char dir;
    int angle;

    fighter->state_id = PL_STATE_SIDESTEP;
    fighter->ground_mode = GROUND_STAND;
    fighter->held_kind = 0;
    fighter->rot.y = pl_angle_to_opponent(fighter);
    dir = k_pl_state07_dirs[move - 1];
    fighter->hit_on[1] = 11;
    fighter->count_c = 0;
    if (move == 10 || move == 11) {
        fighter->timer = 20;
        fighter->target_yaw = pl_angle_to_opponent(fighter);
        if (move == 10) {
            fighter->target_yaw = (unsigned short)(fighter->target_yaw + ANGLE_270);
            fighter->aim_angle = ANGLE_90;
        } else {
            fighter->target_yaw = (unsigned short)(fighter->target_yaw + ANGLE_270);
            fighter->aim_angle = ANGLE_270;
        }
        fighter->move_speed = math_sin_angle16(0x16c) * g_fighter_distance * 2.0f;
        fighter->step = 1;
        pl_start_motion(fighter, MOT_BANK_BASIC, MOT_SIDESTEP_CIRCLE);
    } else {
        fighter->timer = g_pl_char_param_tbl[fighter->chara][fighter->power_form].f48;
        angle = (unsigned short)(dir * ANGLE_45 + g_cam_yaw16);
        fighter->vel.x = math_cos_angle16(HEADING_BASE - angle) *
                         g_pl_char_param_tbl[fighter->chara][fighter->power_form].f40;
        fighter->vel.z = math_sin_angle16(HEADING_BASE - angle) *
                         g_pl_char_param_tbl[fighter->chara][fighter->power_form].f40;
        fighter->acc.x = math_cos_angle16(HEADING_BASE - angle) *
                         g_pl_char_param_tbl[fighter->chara][fighter->power_form].f44;
        fighter->acc.z = math_sin_angle16(HEADING_BASE - angle) *
                         g_pl_char_param_tbl[fighter->chara][fighter->power_form].f44;
        fighter->vel.y = fighter->acc.y = 0.0f;
        move = (unsigned short)(fighter->rot.y - angle + 0x1000) / ANGLE_45;
        pl_start_motion(fighter, 0, k_pl_state07_motions[move]);
    }
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
}

/* Round lost: stands still while the winner poses. */
void pl_enter_state_08(Fighter *fighter)
{
    fighter->state_id = PL_STATE_ROUND_LOST;
    fighter->held_kind = 0;
    fighter->held_obj = 0;
}
