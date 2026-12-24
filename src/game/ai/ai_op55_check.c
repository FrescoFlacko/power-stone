/* @unit 0c051e2c-0c05203c -macsave=1 */
/* AI op 55, the run to a point. */
#define OWN_g_ai_slots
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern AiSlot g_ai_slots[2];
extern int ai_calc_angle_to_goal_point(Fighter *f);
extern int ai_calc_dist_to_goal_point(Fighter *f);

/* Op 55: op 4 with the goal point: double taps the stick, then runs until the point is `arg` away (within 20
   units). */
void ai_op55(Fighter *fighter)
{
    unsigned short away;
    short dist;
    unsigned short toward;
    short range;
    int angle;

    angle = ai_calc_angle_to_goal_point(fighter);
    if ((unsigned short)(angle - (short)g_ai_slots[g_ai_cur_slot].goal_angle + 0x1000) < ANGLE_45) {
        angle = g_ai_slots[g_ai_cur_slot].goal_angle;
    } else {
        g_ai_slots[g_ai_cur_slot].goal_angle = angle;
    }
    toward = ai_angle_to_pad_dir(angle);
    away = ai_angle_to_pad_dir(angle + ANGLE_180);
    range = *g_ai_pc++;
    dist = ai_calc_dist_to_goal_point(fighter);
    switch (g_ai_slots[g_ai_cur_slot].phase) {
    case 0:
        g_ai_run_flag = 0;
        if (31 == fighter->state_id) {
            g_ai_slots[g_ai_cur_slot].phase = 4;
            goto case4;
        }
        g_ai_slots[g_ai_cur_slot].timer1c = 1;
        g_ai_slots[g_ai_cur_slot].phase++;
    case 1:
        g_ai_run_flag = 0;
        if (0U) { /* no effect: steers SHC's registers */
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
            fighter->held |= toward;
        }
        if (range > dist + 20) {
            fighter->held |= away;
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
            fighter->held |= toward;
            break;
        } else if (range > dist + 20) {
            fighter->held |= away;
            break;
        }
        if (0U) { /* no effect: steers SHC's registers */
        }
        if (range < dist - 10) {
            fighter->held |= toward;
        }
        if (range > dist + 10) {
            fighter->held |= away;
        }
        g_ai_slots[g_ai_cur_slot].phase++;
        break;
    case 5:
        g_ai_run_flag = 1;
        if (0U) { /* no effect: steers SHC's registers */
        }
        ai_clear_op_state();
        g_ai_slots[g_ai_cur_slot].pc = (unsigned short *)g_ai_pc;
        break;
    }
}
