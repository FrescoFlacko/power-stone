/* @unit 0c04fa64-0c04fb04 -macsave=1 */
#define OWN_g_ai_slots
#include "game/globals.h"
#include "game/protos.h"

extern AiSlot g_ai_slots[2];

void ai_op45_set_goal_target(Fighter *p)
{
    g_ai_slots[g_ai_cur_slot].goal_obj = p->opponent;
    g_ai_slots[g_ai_cur_slot].goal_pos.x = g_ai_slots[g_ai_cur_slot].goal_obj->pos.x;
    g_ai_slots[g_ai_cur_slot].goal_pos.y = g_ai_slots[g_ai_cur_slot].goal_obj->pos.y;
    g_ai_slots[g_ai_cur_slot].goal_pos.z = g_ai_slots[g_ai_cur_slot].goal_obj->pos.z;
    g_ai_slots[g_ai_cur_slot].pc = (unsigned short *)g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}
