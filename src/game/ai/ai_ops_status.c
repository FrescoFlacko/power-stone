/* @unit 0c04e94c-0c04ec40 -macsave=1 -extra=a=400 */
/* AI ops 12 to 15 (own and opposing form, health, stones), 34 to 37 (flags of the slot), 52 (debug print), 75
   (timer) and 77 to 79 (a variable of the script). */

#define OWN_dbg_print_at
#define OWN_g_ai_slots
#include "game/globals.h"
#include "game/protos.h"

extern AiSlot g_ai_slots[2];

extern void dbg_print_at(char *s, float x, float y, int color, float w, float h);

/* Op 52: prints `arg` on the side of the slot. */
void ai_op52_print(void)
{
    sprintf(g_dbg_text_buf, k_fmt_print_x, *g_ai_pc++);
    dbg_print_at(g_dbg_text_buf, g_ai_cur_slot * 240.0f + 144.0f, 360.0f, 7, 8.0f, 8.0f);
    g_ai_slots[g_ai_cur_slot].pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op77_set_var18(void)
{
    g_ai_slots[g_ai_cur_slot].script_var = *g_ai_pc++;
    g_ai_slots[g_ai_cur_slot].pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op78_get_var18(void)
{
    g_ai_slots[g_ai_cur_slot].reg = g_ai_slots[g_ai_cur_slot].script_var;
    g_ai_slots[g_ai_cur_slot].pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op79_clear_var18(void)
{
    g_ai_slots[g_ai_cur_slot].script_var = 0;
    g_ai_slots[g_ai_cur_slot].pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

/* AI op 34: sets flag 24 of the slot */
void ai_op34_set_flag24(void)
{
    g_ai_slots[g_ai_cur_slot].f24 = 1;
}

void ai_op36_clear_flag24(void)
{
    g_ai_slots[g_ai_cur_slot].f24 = 0;
}

void ai_op35_set_flag25(void)
{
    g_ai_slots[g_ai_cur_slot].f25 = 1;
}

void ai_op37_clear_flag25(void)
{
    g_ai_slots[g_ai_cur_slot].f25 = 0;
}

/* Op 75: restarts the time limit of the default script. */
void ai_op75_set_timer(void)
{
    g_ai_slots[g_ai_cur_slot].timer = *g_ai_pc++;
    g_ai_slots[g_ai_cur_slot].pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op12_get_own_form(Fighter *fighter)
{
    g_ai_slots[g_ai_cur_slot].reg = fighter->power_active;
}

void ai_op13_get_target_form(Fighter *fighter)
{
    g_ai_slots[g_ai_cur_slot].reg = fighter->opponent->power_active;
}

void ai_op14_get_own_hp(Fighter *fighter)
{
    g_ai_slots[g_ai_cur_slot].reg = fighter->hp;
}

/* Op 15: number of own power stones. */
void ai_op15(Fighter *fighter)
{
    g_ai_slots[g_ai_cur_slot].reg = fighter->stones;
    g_ai_slots[g_ai_cur_slot].pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}
