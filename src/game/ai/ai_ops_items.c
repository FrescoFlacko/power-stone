/* @unit 0c04ec40-0c04edbc -macsave=1 -extra=a=400 */
/* AI ops 16, 17, 58, 74 and 84: read the own position, the item and the health of the opponent into the register. */

#define OWN_g_ai_slots
#include "game/globals.h"
#include "game/protos.h"

extern AiSlot g_ai_slots[2];

void ai_op16_get_dist_from_center(Fighter *fighter)
{
    float x;
    float z;

    g_ai_slots[g_ai_cur_slot].reg =
        (short)math_signed_sqrt((x = fighter->pos.x) * x + (z = fighter->pos.z) * z);
}

/* Op 84: kind of the item in reach (near_obj), not of the one in the hands. */
void ai_op84_get_held_item_kind(Fighter *fighter)
{
    if (fighter->near_obj != 0) {
        g_ai_slots[g_ai_cur_slot].reg = fighter->near_obj->item_kind;
    } else {
        g_ai_slots[g_ai_cur_slot].reg = 0;
    }
    g_ai_slots[g_ai_cur_slot].pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

/* Op 58: whether something is held. */
void ai_op58(Fighter *fighter)
{
    g_ai_slots[g_ai_cur_slot].reg = fighter->held_kind;
    g_ai_slots[g_ai_cur_slot].pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

/* Op 74: the own state. */
void ai_op74_get_own_move(Fighter *fighter)
{
    g_ai_slots[g_ai_cur_slot].reg = fighter->state_id;
    g_ai_slots[g_ai_cur_slot].pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op17_get_target_hp(Fighter *fighter)
{
    g_ai_slots[g_ai_cur_slot].reg = fighter->opponent->hp;
}
