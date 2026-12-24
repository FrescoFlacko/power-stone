/* @unit 0c0a066c-0c0a07e4 */
/* Picking up objects and items. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

struct S3 {
    char pad[0x7236];
    char held_kind;
};
/* Starts the motion in which the new item is lifted. */
void pl_set_item_carry_motion(Fighter *player, int unused_arg)
{
    register Fighter *fighter = player;
    register void (*start_motion)(Fighter *, int, int) = pl_start_motion;
    int unused;
    switch (((struct S3 *)fighter)->held_kind = pl_get_held_item_class(fighter)) {
    case ITEM_CLASS_NONE:
    case ITEM_CLASS_CARRY:
    case ITEM_CLASS_BIG_BOMB:
    case ITEM_CLASS_PICKUP_A:
    case ITEM_CLASS_PICKUP_B:
    case ITEM_CLASS_PICKUP_C:
        start_motion(fighter, 2, 219);
        break;
    case ITEM_CLASS_GUARD:
        start_motion(fighter, 2, 54);
        break;
    case ITEM_CLASS_SWING_A:
    case ITEM_CLASS_SWING_B:
    case ITEM_CLASS_SWING_C:
        start_motion(fighter, 2, 195);
        break;
    case ITEM_CLASS_STRETCH:
        start_motion(fighter, 2, 30);
        break;
    case ITEM_CLASS_RECOIL_GUN:
    case ITEM_CLASS_STREAM_GUN:
        start_motion(fighter, 2, 237);
        break;
    case ITEM_CLASS_AUTO_GUN:
        start_motion(fighter, 2, 103);
        break;
    case ITEM_CLASS_BOMB_A:
    case ITEM_CLASS_BOMB_B:
    case ITEM_CLASS_BOTTLE:
        start_motion(fighter, 2, 229);
        break;
    case ITEM_CLASS_BURST_GUN_A:
    case ITEM_CLASS_BURST_GUN_B:
        start_motion(fighter, 2, 80);
        break;
    case ITEM_CLASS_GROUND_STRIKE:
        start_motion(fighter, 2, 247);
        break;
    }
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->step = 0;
}
/* Pick up: turns to the object first when it is more than 90 degrees aside. */
void pl_enter_state_35_pickup_item(Fighter *player)
{
    register Fighter *fighter = player;
    register GameObject *obj;
    int diff, unused_a;
    unsigned short unused_b;
    fighter->state_id = PL_STATE_PICKUP;
    fighter->ground_mode = GROUND_STAND;
    obj = fighter->near_obj;
    if (obj) {
        if (fighter->near_obj->kind == OBJ_KIND_ITEM) {
            snd_play_char_voice(fighter, VOICE_ITEM_PICKUP);
            snd_play_side_se(fighter->slot, SE_GRAB);
        }
        diff = math_angle_between_points_xz((Vec3 *)(((char *)&fighter->pos)),
                                            (Vec3 *)((char *)obj + 32));
        diff = (unsigned short)(diff - fighter->rot.y);
        if (diff & ANGLE_SIGN)
            diff |= ANGLE_SIGN_EXT;
        if (diff >= ANGLE_90 || diff <= -ANGLE_90) {
            *(short *)((char *)fighter + 236) = 5;
            fighter->step = 1;
            return;
        }
        if (obj_touched_by_slot(obj, fighter->slot)) {
            obj_set_mode_owner(obj, OBJ_MODE_HELD, fighter->slot);
            fighter->held_obj = obj;
        }
    }
    pl_set_item_carry_motion(fighter, 0);
}
