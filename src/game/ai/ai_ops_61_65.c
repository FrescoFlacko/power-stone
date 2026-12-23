/* @unit 0c05203c-0c052150 @fill 00 -macsave=1 */

#define OWN_g_ai_slots
#include "game/globals.h"
#include "game/protos.h"

extern AiSlot g_ai_slots[4];
extern unsigned char g8_c3f3[2];
extern void ai_calc_goal_angle(GameObject *);

void ai_op61(GameObject *f)
{
    ai_calc_goal_angle(f);
    switch (g_ai_slots[g_ai_cur_slot].phase) {
    case 0:
        g_ai_run_flag = 0;
        g_ai_slots[g_ai_cur_slot].phase++;
    case 1:
        g_ai_run_flag = 0;
        if (!f->owner->record_id) {
            g_ai_slots[g_ai_cur_slot].phase++;
        } else {
            return;
        }
    case 2:
        g_ai_run_flag = 1;
        ai_clear_op_state();
        g_ai_slots[g_ai_cur_slot].pc = (unsigned short *)(*(unsigned char **)&g_ai_pc);
        break;
    }
    if (0U)
        f = f->owner;
}

void ai_op65(void)
{
    if (g8_c3f1[0] == *(unsigned short *)(*(unsigned char **)&g_ai_pc) &&
        g8_c3f1[1] == *(unsigned short *)(*(unsigned char **)&g_ai_pc)) {
        g_ai_slots[g_ai_cur_slot].pc = (unsigned short *)((*(unsigned char **)&g_ai_pc) += 2);
        g8_c3f3[0] = g8_c3f1[0];
        g8_c3f3[1] = g8_c3f1[1];
        ai_clear_op_state();
    }
    g_ai_run_flag = 0;
}
