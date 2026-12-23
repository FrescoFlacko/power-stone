/* @unit 0c051e2c-0c05203c -macsave=1 */
#define OWN_g_ai_slots
#include "game/globals.h"
#include "game/protos.h"

extern AiSlot g_ai_slots[2];
extern int ai_calc_angle_to_goal_point(Fighter *f);
extern int ai_calc_dist_to_goal_point(Fighter *f);

void ai_op55(Fighter *f)
{
    unsigned short away;
    short dist;
    unsigned short toward;
    short range;
    int ang;

    ang = ai_calc_angle_to_goal_point(f);
    if ((unsigned short)(ang - (short)g_ai_slots[g_ai_cur_slot].goal_angle + 0x1000) < 0x2000) {
        ang = g_ai_slots[g_ai_cur_slot].goal_angle;
    } else {
        g_ai_slots[g_ai_cur_slot].goal_angle = ang;
    }
    toward = ai_angle_to_pad_dir(ang);
    away = ai_angle_to_pad_dir(ang + 0x8000);
    range = *g_ai_pc++;
    dist = ai_calc_dist_to_goal_point(f);
    switch (g_ai_slots[g_ai_cur_slot].phase) {
    case 0:
        g_ai_run_flag = 0;
        if (31 == f->state_id) {
            g_ai_slots[g_ai_cur_slot].phase = 4;
            goto case4;
        }
        g_ai_slots[g_ai_cur_slot].timer1c = 1;
        g_ai_slots[g_ai_cur_slot].phase++;
    case 1:
        g_ai_run_flag = 0;
        if (0U) {
            ai_clear_op_state();
            ai_calc_dist_to_goal_point(0);
        }
        if (--g_ai_slots[g_ai_cur_slot].timer1c != 0) {
            break;
        }
        g_ai_slots[g_ai_cur_slot].phase++;
        return;
    case 2:
        g_ai_run_flag = 0;
        if (range < dist - 20) {
            f->held |= toward;
        }
        if (range > dist + 20) {
            f->held |= away;
        }
        g_ai_slots[g_ai_cur_slot].phase++;
        break;
    case 3:
        g_ai_run_flag = 0;
        g_ai_slots[g_ai_cur_slot].phase++;
        break;
    case 4:
    case4:;
        g_ai_run_flag = 0;
        if (range < dist - 20) {
            f->held |= toward;
            break;
        } else if (range > dist + 20) {
            f->held |= away;
            break;
        }
        if (0U) {
        }
        if (range < dist - 10) {
            f->held |= toward;
        }
        if (range > dist + 10) {
            f->held |= away;
        }
        g_ai_slots[g_ai_cur_slot].phase++;
        break;
    case 5:
        g_ai_run_flag = 1;
        if (0U) {
        }
        ai_clear_op_state();
        g_ai_slots[g_ai_cur_slot].pc = (unsigned short *)g_ai_pc;
        break;
    }
}
