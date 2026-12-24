/* @unit 0c04ef24-0c04f044 -macsave=1 -extra=a=400 */
/* AI ops that read the match into the register: opponent state, own progress, stage values. */

#define OWN_g_ai_slots
#include "game/globals.h"
#include "game/protos.h"

extern AiSlot g_ai_slots[2];
typedef struct {
    signed char stage;
    char p1[0x78 - 1];
} StageRecView;
extern StageRecView g_7f2e46[2];

/* AI op 57: reads the opponent's state */
void ai_op57_get_target_state(Fighter *fighter)
{
    g_ai_slots[g_ai_cur_slot].reg = fighter->opponent->state_id;
    g_ai_slots[g_ai_cur_slot].pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

/* Op 22: reads the stage byte from the record of the human player (player 1 when both or none play). */
void ai_op22(void)
{
    int mode;

    mode = g_select_player_mode;
    if (g_select_player_mode == 0) {
        mode = 1;
    }
    if (g_select_player_mode == 3) {
        mode = 1;
    }
    g_ai_slots[g_ai_cur_slot].reg = g_7f2e46[(unsigned char)(mode - 1)].stage;
    g_ai_slots[g_ai_cur_slot].pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

/* Ops 23 and 24 set the register but do not store the script position, so ai_run_script would run them again and
   again: a script cannot use them as they are. */
void ai_op23(void)
{
    g_ai_slots[g_ai_cur_slot].reg = g_7f304b;
}

void ai_op24(void)
{
    g_ai_slots[g_ai_cur_slot].reg = g_7f304d[0];
}
