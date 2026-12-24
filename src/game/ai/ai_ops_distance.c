/* @unit 0c04edbc-0c04ef24 -macsave=1 -extra=a=400 */
/* AI ops 18 to 21: read stones, distance and height difference into the register. */

#define OWN_g_ai_slots
#include "game/globals.h"
#include "game/protos.h"

extern AiSlot g_ai_slots[2];

/* AI op 18: reads the opponent's power stone mask */
void ai_op18_get_target_stone_mask(Fighter *fighter)
{
    g_ai_slots[g_ai_cur_slot].reg = fighter->opponent->stone_bits;
}

/* Op 19: distance on the ground, without the body radius. */
void ai_op19_get_dist_to_target(Fighter *fighter)
{
    float dx;
    float dz;

    g_ai_slots[g_ai_cur_slot].reg =
        (short)math_signed_sqrt((dx = fighter->pos.x - fighter->opponent->pos.x) * dx +
                                (dz = fighter->pos.z - fighter->opponent->pos.z) * dz);
    g_ai_slots[g_ai_cur_slot].pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

/* Op 20: how far the opponent is above. */
void ai_op20_get_target_height_diff(Fighter *fighter)
{
    g_ai_slots[g_ai_cur_slot].reg = (short)(fighter->opponent->pos.y - fighter->pos.y);
    g_ai_slots[g_ai_cur_slot].pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

/* Op 21: how far the opponent is below. */
void ai_op21_get_own_height_diff(Fighter *fighter)
{
    g_ai_slots[g_ai_cur_slot].reg = (short)(fighter->pos.y - fighter->opponent->pos.y);
    g_ai_slots[g_ai_cur_slot].pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}
