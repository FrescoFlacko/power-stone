/* @unit 0c0a0b78-0c0a0ccc */
/* Start of the states swing and transform, and the input for a jump off a wall. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

struct S2 {
    char pad[0x71ba];
    char state_id;
    char pad0[0x71cc - 0x71bb];
    int i71cc;
    char pad1[0x7225 - 0x71d0];
    char extra_push;
    char pad2[0x7236 - 0x7226];
    char held_kind;
};
/* Swing: takes hold of the object above. */
void pl_enter_state_41(Fighter *fighter)
{
    fighter->state_id = PL_STATE_SWING;
    fighter->ground_mode = GROUND_AIR;
    pl_timer_arm_forever(fighter);
    fighter->vel.y = 0;
    fighter->vel.z = 0;
    fighter->vel.x = 0;
    fighter->acc.y = 0;
    fighter->acc.z = 0;
    fighter->acc.x = 0;
    pl_start_motion(fighter, MOT_BANK_COMMON, MOT_HANG_GRAB);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    snd_play_char_voice(fighter, VOICE_GRAB);
    snd_play_side_se(fighter->slot, SE_GRAB);
    if (fighter->near_obj) {
        if (obj_can_interact(fighter->near_obj, INTERACT_SWING, fighter->slot)) {
            fighter->pos.x = fighter->near_obj->pos.x;
            fighter->pos.z = fighter->near_obj->pos.z;
            fighter->pos.y = fighter->near_obj->pos.y - hit_get_body_height(fighter);
            obj_set_mode_owner(fighter->near_obj, OBJ_MODE_COMES_LOOSE, fighter->slot);
        }
    }
    *(short *)((char *)fighter + 236) = 20;
    *(short *)((char *)fighter + 238) = 0;
}
/* Transform: Valgas becomes the last boss. */
void pl_enter_state_42(struct S2 *fighter)
{
    fighter->state_id = PL_STATE_TRANSFORM;
    fighter->extra_push = 0;
    fighter->held_kind = 0;
    fighter->i71cc = 0;
}
/* Tests for a jump off a wall: jump and a direction at a wall, with free hands and only once per jump. Returns the
   side of the wall. (It has nothing to do with picking up.) */
char pl_check_pickup_input(Fighter *fighter)
{
    volatile char side;
    if (pl_get_held_item_class(fighter))
        return 0;
    if (*((char *)fighter + 0x721a))
        return 0;
    if (!(fighter->pressed & BTN_A))
        return 0;
    if (!(fighter->held & BTN_DIRS))
        return 0;
    if ((side = hit_find_contact_direction(fighter)) != 0)
        return side;
    return 0;
}
