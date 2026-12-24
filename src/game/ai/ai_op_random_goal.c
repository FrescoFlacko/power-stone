/* @unit 0c04fb04-0c04fc3c -macsave=1 -extra=a=400 */
/* AI op 72: makes a random point the goal. */

#define OWN_g_ai_slots
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern AiSlot g_ai_slots[2];
#define RAND(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))

/* Chooses a point within 500 units of the stage centre, on the ground. */
void ai_op72_set_random_goal(void)
{
    g_ai_slots[g_ai_cur_slot].goal_pos.x = (short)(RAND(100) * 10.0f - 500.0f);
    g_ai_slots[g_ai_cur_slot].goal_pos.y = 0.0f;
    g_ai_slots[g_ai_cur_slot].goal_pos.z = (short)(RAND(100) * 10.0f - 500.0f);
    g_ai_slots[g_ai_cur_slot].pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}
