/* @unit 0c04edbc-0c04ef24 -macsave=1 -extra=a=400 */

#define OWN_g_ai_slots
#include "game/globals.h"
#include "game/protos.h"

extern AiSlot g_ai_slots[2];

void ai_op18_get_target_stone_mask(Fighter *f)
{
    g_ai_slots[g_ai_cur_slot].reg = f->opponent->stone_bits;
}

void ai_op19_get_dist_to_target(Fighter *f)
{
    float dx;
    float dz;

    g_ai_slots[g_ai_cur_slot].reg = (short)math_signed_sqrt(
        (dx = f->pos.x - f->opponent->pos.x) * dx + (dz = f->pos.z - f->opponent->pos.z) * dz);
    g_ai_slots[g_ai_cur_slot].pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op20_get_target_height_diff(Fighter *f)
{
    g_ai_slots[g_ai_cur_slot].reg = (short)(f->opponent->pos.y - f->pos.y);
    g_ai_slots[g_ai_cur_slot].pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op21_get_own_height_diff(Fighter *f)
{
    g_ai_slots[g_ai_cur_slot].reg = (short)(f->pos.y - f->opponent->pos.y);
    g_ai_slots[g_ai_cur_slot].pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}
