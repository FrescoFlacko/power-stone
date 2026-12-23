/* @unit 0c04ef24-0c04f044 -macsave=1 -extra=a=400 */

#define OWN_g_ai_slots
#include "game/globals.h"
#include "game/protos.h"

extern AiSlot g_ai_slots[2];
typedef struct {
    signed char stage;
    char p1[0x78 - 1];
} StageRecView;
extern StageRecView g_7f2e46[2];

void ai_op57_get_target_state(Fighter *f)
{
    g_ai_slots[g_ai_cur_slot].reg = f->opponent->state_id;
    g_ai_slots[g_ai_cur_slot].pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op22(void)
{
    int n;

    n = g_select_player_mode;
    if (g_select_player_mode == 0) {
        n = 1;
    }
    if (g_select_player_mode == 3) {
        n = 1;
    }
    g_ai_slots[g_ai_cur_slot].reg = g_7f2e46[(unsigned char)(n - 1)].stage;
    g_ai_slots[g_ai_cur_slot].pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op23(void)
{
    g_ai_slots[g_ai_cur_slot].reg = g_7f304b;
}

void ai_op24(void)
{
    g_ai_slots[g_ai_cur_slot].reg = g_7f304d[0];
}
