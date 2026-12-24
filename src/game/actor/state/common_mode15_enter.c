/* @unit 0c0658b8-0c065cb4 -extra=a=400 */
/* Attack with a held item: start. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern void pl_set_hand_face_by_char(Fighter *f, char *p);

/* Mode 15: starts the motion for the class of the held item. step keeps the class, step2 is 0 on the ground and 1
   in the air, timer the frames in which the fighter turns to the opponent. Weapons that shoot also set the recoil
   here, and the ones that fire without pause slow the fall. */
void pl_mode15_enter(Fighter *fighter)
{
    float dist_limit;

    switch (fighter->step = pl_get_held_item_class(fighter)) {
    case ITEM_CLASS_BIG_BOMB:
        if (fighter->ground_mode != GROUND_AIR) {
            pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_THROW_OBJECT);
            fighter->timer = 8;
            fighter->step2 = 0;
        } else {
            pl_start_motion(fighter, MOT_BANK_COMMON, MOT_CARRY_THROW_AIR);
            fighter->timer = 8;
            fighter->step2 = 1;
        }
        break;
    case ITEM_CLASS_RECOIL_GUN:
        if (fighter->ground_mode != GROUND_AIR) {
            pl_start_motion(fighter, MOT_BANK_COMMON, MOT_RECOIL_GUN_USE);
            fighter->timer = 10;
            fighter->count_b = 9;
            fighter->vel.x = -4.0f;
            fighter->acc.x = -fighter->vel.x / fighter->count_b;
            fighter->acc.y = 0.0f;
            fighter->vel.y = 0.0f;
            fighter->step2 = 0;
        } else {
            pl_start_motion(fighter, MOT_BANK_COMMON, MOT_RECOIL_GUN_USE_AIR);
            fighter->timer = 10;
            fighter->count_b = 20;
            fighter->vel.x = -4.0f;
            fighter->acc.x = -fighter->vel.x / fighter->count_b;
            fighter->vel.y = 10.0f;
            fighter->step2 = 1;
        }
        break;
    case ITEM_CLASS_STREAM_GUN:
        if (fighter->ground_mode != GROUND_AIR) {
            pl_start_motion(fighter, MOT_BANK_COMMON, MOT_STREAM_GUN_USE);
            pl_held_item_fire(fighter);
            fighter->timer = 10;
            fighter->count_a = 0;
            fighter->count_c = 30;
            fighter->step2 = 0;
        } else {
            pl_start_motion(fighter, MOT_BANK_COMMON, MOT_STREAM_GUN_USE_AIR);
            pl_held_item_fire(fighter);
            fighter->vel.x = fighter->vel.z = fighter->acc.x = fighter->acc.z = 0.0f;
            fighter->vel.y /= 8.0f;
            fighter->saved_acc_y = fighter->acc.y;
            fighter->acc.y /= 16.0f;
            fighter->timer = 7;
            fighter->count_a = 0;
            fighter->count_b = 50;
            fighter->count_c = 30;
            fighter->step2 = 1;
        }
        break;
    case ITEM_CLASS_BURST_GUN_A:
    case ITEM_CLASS_BURST_GUN_B:
        if (fighter->ground_mode != GROUND_AIR) {
            pl_start_motion(fighter, MOT_BANK_COMMON, MOT_BURST_USE);
            pl_set_hand_face_by_char(fighter, k_mode15_enter_hand_faces);
            fighter->timer = 10;
            fighter->count_a = 0;
            fighter->step2 = 0;
        } else {
            pl_start_motion(fighter, MOT_BANK_COMMON, MOT_BURST_USE_AIR);
            pl_set_hand_face_by_char(fighter, k_mode15_enter_hand_faces);
            fighter->timer = 10;
            fighter->count_a = 0;
            fighter->step2 = 1;
        }
        break;
    case ITEM_CLASS_AUTO_GUN:
        if (fighter->ground_mode != GROUND_AIR) {
            pl_start_motion(fighter, MOT_BANK_COMMON, MOT_AUTO_USE);
            fighter->timer = 10;
            fighter->count_a = 0;
            fighter->count_b = 30;
            fighter->step2 = 0;
        } else {
            pl_start_motion(fighter, MOT_BANK_COMMON, MOT_AUTO_USE_AIR);
            fighter->timer = 10;
            fighter->count_a = 0;
            fighter->count_b = 30;
            fighter->vel.x = fighter->vel.z = fighter->acc.x = fighter->acc.z = 0.0f;
            fighter->vel.y /= 8.0f;
            fighter->saved_acc_y = fighter->acc.y;
            fighter->acc.y /= 16.0f;
            fighter->step2 = 1;
        }
        break;
    case ITEM_CLASS_SWING_A:
    case ITEM_CLASS_SWING_B:
    case ITEM_CLASS_SWING_C:
        if (fighter->ground_mode != GROUND_AIR) {
            pl_start_motion(fighter, MOT_BANK_COMMON, MOT_SWING_USE);
            fighter->timer = 13;
            fighter->count_a = 13;
            fighter->step2 = 0;
            fighter->step3 = 0;
            if (fighter->step == 6) {
                obj_set_record_char((GameObject *)fighter, 98);
            }
            if (fighter->step == 7) {
                obj_set_record_char((GameObject *)fighter, 100);
            }
        } else {
            pl_start_motion(fighter, MOT_BANK_COMMON, MOT_SWING_USE_AIR);
            fighter->timer = 13;
            fighter->count_a = 13;
            fighter->step2 = 1;
            fighter->step3 = 0;
            if (fighter->step == 6) {
                obj_set_record_char((GameObject *)fighter, 99);
            }
            if (fighter->step == 7) {
                obj_set_record_char((GameObject *)fighter, 101);
            }
        }
        break;
    case ITEM_CLASS_STRETCH:
        if (fighter->ground_mode != GROUND_AIR) {
            pl_start_motion(fighter, MOT_BANK_COMMON, MOT_STRETCH_USE);
            fighter->timer = 10;
            fighter->count_a = 13;
            fighter->step2 = 0;
            fighter->step3 = 0;
        } else {
            pl_start_motion(fighter, MOT_BANK_COMMON, MOT_STRETCH_USE_AIR);
            fighter->timer = 10;
            fighter->count_a = 13;
            fighter->step2 = 1;
            fighter->step3 = 0;
            dist_limit = g_fighter_distance;
            if (200.0f > dist_limit) {
                dist_limit = 200.0f;
            }
            if (dist_limit == 0.0f) {
                dist_limit = 1.0e-4f;
            }
            fighter->move_speed = fighter->pos.y - fighter->opponent->pos.y + -50.0f;
            fighter->rot.x = math_atan_angle16(fighter->move_speed / dist_limit);
        }
        break;
    case ITEM_CLASS_GROUND_STRIKE:
        if (fighter->ground_mode != GROUND_AIR) {
            pl_start_motion(fighter, MOT_BANK_COMMON, MOT_STRIKE_USE);
            fighter->timer = 20;
            fighter->step2 = 0;
            fighter->step3 = 0;
        } else {
            pl_start_motion(fighter, MOT_BANK_COMMON, MOT_STRIKE_USE_AIR);
            fighter->timer = 20;
            fighter->step2 = 1;
            fighter->step3 = 0;
        }
        break;
    case ITEM_CLASS_BOMB_A:
    case ITEM_CLASS_BOMB_B:
    case ITEM_CLASS_BOTTLE:
        if (fighter->ground_mode != GROUND_AIR) {
            pl_start_motion(fighter, MOT_BANK_COMMON, MOT_BOMB_USE);
            fighter->timer = 8;
            fighter->count_a = 10;
            fighter->step2 = 0;
            fighter->step3 = 0;
            break;
        } else {
            pl_start_motion(fighter, MOT_BANK_COMMON, MOT_BOMB_USE_AIR);
            fighter->timer = 8;
            if (0U) { /* no effect: steers SHC's registers */
                fighter->timer = 20;
            }
            fighter->count_a = 10;
            fighter->step2 = 1;
            fighter->step3 = 0;
        }
        break;
    default:
        break;
    }
}
