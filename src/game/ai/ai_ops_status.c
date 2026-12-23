/* @unit 0c04e94c-0c04ec40 -macsave=1 -extra=a=400 */

#define OWN_dbg_print_at
#define OWN_g_ai_slots
#include "game/globals.h"
#include "game/protos.h"

extern AiSlot g_ai_slots[2];

extern void dbg_print_at(char *s, float x, float y, int color, float w, float h);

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
    g_ai_slots[g_ai_cur_slot].f18 = *g_ai_pc++;
    g_ai_slots[g_ai_cur_slot].pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op78_get_var18(void)
{
    g_ai_slots[g_ai_cur_slot].reg = g_ai_slots[g_ai_cur_slot].f18;
    g_ai_slots[g_ai_cur_slot].pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op79_clear_var18(void)
{
    g_ai_slots[g_ai_cur_slot].f18 = 0;
    g_ai_slots[g_ai_cur_slot].pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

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

void ai_op75_set_timer(void)
{
    g_ai_slots[g_ai_cur_slot].timer = *g_ai_pc++;
    g_ai_slots[g_ai_cur_slot].pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op12_get_own_form(Fighter *f)
{
    g_ai_slots[g_ai_cur_slot].reg = f->f71f3;
}

void ai_op13_get_target_form(Fighter *f)
{
    g_ai_slots[g_ai_cur_slot].reg = f->opponent->f71f3;
}

void ai_op14_get_own_hp(Fighter *f)
{
    g_ai_slots[g_ai_cur_slot].reg = f->hp;
}

void ai_op15(Fighter *f)
{
    g_ai_slots[g_ai_cur_slot].reg = f->stones;
    g_ai_slots[g_ai_cur_slot].pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}
