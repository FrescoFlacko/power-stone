/* @unit 0c0a16bc-0c0a18f8 @fill 00 */
/* Start of the states recover and pick up from use. */

#define OWN_pl_start_motion
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"


extern void pl_start_motion(Fighter *p, char a, int b);

/* Recovery from a hit, by `mode`: 0 on the feet, 1 on the ground, 2 in the air, 3 after a throw escape, 4 a jump
   away from the direction held, slower toward the opponent's side. */
void pl_enter_state_24(Fighter *fighter, char mode)
{
    int diff;
    float speed;

    fighter->state_id = PL_STATE_RECOVER;
    fighter->was_stunned = 0;
    pl_reset_pose(fighter);
    fighter->effect_flag_c = fighter->effect_flag_b = fighter->effect_flag_a = 0;
    pl_reset_combo_counter(fighter);
    fighter->count_b = mode;
    switch (mode) {
    case 0:
    default:
        if (fighter->ground_mode == GROUND_RISE) {
            pl_start_motion(fighter, MOT_BANK_BASIC, 1);
        } else {
            pl_start_motion(fighter, MOT_BANK_BASIC, MOT_IDLE);
        }
        fighter->key_frames_left = fighter->key_length = 8;
        fighter->timer = 8;
        fighter->count_a = 0;
        fighter->throw_protect_timer = 5;
        break;
    case 1:
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_RECOVER_A);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->throw_protect_timer = 5;
        break;
    case 2:
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_RECOVER_B);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->throw_protect_timer = 5;
        break;
    case 3:
        fighter->rot.y = pl_angle_to_opponent(fighter);
        pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_THROW_ESCAPE);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        break;
    case 4:
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_RECOVER_B);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->throw_protect_timer = 5;
        if (fighter->held & BTN_DIRS) {
            fighter->rot.y =
                (unsigned short)(pl_stick_dir_angle(fighter) + g_cam_yaw16 + ANGLE_180);
        }
        speed = -9.0f;
        diff = (unsigned short)(fighter->rot.y - pl_angle_to_opponent(fighter));
        if (diff & ANGLE_SIGN) {
            diff |= ANGLE_SIGN_EXT;
        }
        if (diff > ANGLE_90 || diff < -ANGLE_90) {
            speed = -4.5f;
        }
        fighter->vel.y = 18.0f;
        fighter->vel.x = math_cos_angle16(-fighter->rot.y + HEADING_BASE) * speed;
        fighter->vel.z = math_sin_angle16(-fighter->rot.y + HEADING_BASE) * speed;
        fighter->hit_on[1] = 10;
        break;
    }
}

/* Takes an object out of the air or from its use. */
void pl_enter_state_25_pickup_item(Fighter *fighter)
{
    void *item;

    fighter->state_id = PL_STATE_PICKUP_BUSY;
    fighter->ground_mode = GROUND_STAND;
    pl_start_motion(fighter, MOT_BANK_COMMON, MOT_ITEM_PICKUP);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->rot.y = pl_angle_to_opponent(fighter);
    item = (void *)fighter->near_obj;
    if (item) {
        if (obj_touched_by_slot(item, fighter->slot)) {
            obj_set_mode_owner(item, ITEM_MODE_HELD, fighter->slot);
            fighter->held_obj = (GameObject *)item;
            fighter->held_kind = 1;
        }
    }
}
