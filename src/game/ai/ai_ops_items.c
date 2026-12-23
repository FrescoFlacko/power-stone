/* @unit 0c04ec40-0c04edbc -macsave=1 -extra=a=400 */

#define OWN_g_ai_slots
#include "game/globals.h"
#include "game/protos.h"

extern AiSlot g_ai_slots[2];

void ai_op16_get_dist_from_center(Fighter *f)
{
    float x;
    float z;

    g_ai_slots[g_ai_cur_slot].reg =
        (short)math_signed_sqrt((x = f->pos.x) * x + (z = f->pos.z) * z);
}

void ai_op84_get_held_item_kind(Fighter *f)
{
    if (f->near_obj != 0) {
        g_ai_slots[g_ai_cur_slot].reg = f->near_obj->item_kind;
    } else {
        g_ai_slots[g_ai_cur_slot].reg = 0;
    }
    g_ai_slots[g_ai_cur_slot].pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op58(Fighter *f)
{
    g_ai_slots[g_ai_cur_slot].reg = f->held_kind;
    g_ai_slots[g_ai_cur_slot].pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op74_get_own_move(Fighter *f)
{
    g_ai_slots[g_ai_cur_slot].reg = f->state_id;
    g_ai_slots[g_ai_cur_slot].pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op17_get_target_hp(Fighter *f)
{
    g_ai_slots[g_ai_cur_slot].reg = f->opponent->hp;
}
