/* @unit 0c052150-0c052630 -macsave=1 -extra=a=400 */
/* AI ops 66 to 69: side steps, timed runs and walking around the opponent. */

#define OWN_g_ai_slots
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    unsigned char f00;
    unsigned char active; /* 0x01 */
} AiTarget;

extern AiSlot g_ai_slots[4];
extern int ai_calc_goal_angle(Fighter *);
extern int ai_calc_angle_to_goal_point(Fighter *);
extern int ai_calc_angle_to_target(Fighter *);

/* Op 66: taps the stick twice to one side of the goal, chosen by chance. */
void ai_op66(Fighter *fighter)
{
    int angle;
    unsigned short pad_dir_b, pad_dir_a;

    angle = ai_calc_goal_angle(fighter);
    (void)&pad_dir_a;
    pad_dir_a = ai_angle_to_pad_dir(angle + ANGLE_90);
    pad_dir_b = ai_angle_to_pad_dir(angle - ANGLE_90);
    if (0U) /* no effect: steers SHC's registers */
        fighter++;
    switch (g_ai_slots[g_ai_cur_slot].phase) {
    case 0:
        g_ai_run_flag = 0;
        g_ai_slots[g_ai_cur_slot].choice = (unsigned int)(math_rand_float() * RAND_SPAN) % 2;
        g_ai_slots[g_ai_cur_slot].phase++;
    case 1:
        g_ai_run_flag = 0;
        if (g_ai_slots[g_ai_cur_slot].choice) {
            fighter->held |= pad_dir_a;
        } else {
            fighter->held |= pad_dir_b;
        }
        g_ai_slots[g_ai_cur_slot].phase++;
        break;
    case 2:
        g_ai_run_flag = 0;
        g_ai_slots[g_ai_cur_slot].phase++;
        break;
    case 3:
        g_ai_run_flag = 0;
        if (g_ai_slots[g_ai_cur_slot].choice) {
            fighter->held |= pad_dir_a;
        } else {
            fighter->held |= pad_dir_b;
        }
        g_ai_slots[g_ai_cur_slot].phase++;
        break;
    case 4:
        g_ai_run_flag = 1;
        ai_clear_op_state();
        g_ai_slots[g_ai_cur_slot].pc = (unsigned short *)g_ai_pc;
        break;
    }
}

/* Op 67: runs toward the goal for `arg` frames, or away from it when `arg` is negative. Phases 1 and 2 tap the
   stick, phase 3 holds it; someone who runs already starts there. Ends at once when the goal object is gone. */
void ai_op67(Fighter *fighter)
{
    short arg;
    int angle;
    unsigned short pad_dir_b, pad_dir_a;

    arg = *g_ai_pc++;
    angle = ai_calc_goal_angle(fighter);
    if ((unsigned short)(angle - g_ai_slots[g_ai_cur_slot].goal_angle + 0x1000) < ANGLE_45) {
        angle = g_ai_slots[g_ai_cur_slot].goal_angle;
    } else {
        g_ai_slots[g_ai_cur_slot].goal_angle = angle;
    }
    pad_dir_a = ai_angle_to_pad_dir(angle);
    pad_dir_b = ai_angle_to_pad_dir(angle + ANGLE_180);
    if (!((AiTarget *)g_ai_slots[g_ai_cur_slot].goal_obj)->active) {
        goto case4;
    }
    switch (g_ai_slots[g_ai_cur_slot].phase) {
    case 0:
        g_ai_run_flag = 0;
        if (arg == 0) {
            arg = 1;
        }
        if (arg > 0) {
            g_ai_slots[g_ai_cur_slot].timer1c = arg;
            g_ai_slots[g_ai_cur_slot].choice = 1;
        } else {
            g_ai_slots[g_ai_cur_slot].timer1c = -arg;
            g_ai_slots[g_ai_cur_slot].choice = 0;
        }
        if (fighter->state_id == PL_STATE_RUN) {
            g_ai_slots[g_ai_cur_slot].phase = 3;
            goto case3;
        }
        g_ai_slots[g_ai_cur_slot].phase++;
        break;
    case 1:
        g_ai_run_flag = 0;
        if (g_ai_slots[g_ai_cur_slot].choice) {
            fighter->held |= pad_dir_a;
        } else {
            fighter->held |= pad_dir_b;
        }
        g_ai_slots[g_ai_cur_slot].phase++;
        break;
    case 2:
        g_ai_run_flag = 0;
        g_ai_slots[g_ai_cur_slot].phase++;
        break;
    case 3:
    case3:
        g_ai_run_flag = 0;
        if (g_ai_slots[g_ai_cur_slot].choice) {
            fighter->held |= pad_dir_a;
        } else {
            fighter->held |= pad_dir_b;
        }
        if (--g_ai_slots[g_ai_cur_slot].timer1c == 0) {
            g_ai_slots[g_ai_cur_slot].phase++;
        }
        break;
    case 4:
    case4:
        g_ai_run_flag = 1;
        ai_clear_op_state();
        g_ai_slots[g_ai_cur_slot].pc = (unsigned short *)g_ai_pc;
        break;
    }
}

/* Op 68: waits until the angle to the opponent has passed straight ahead (0x2000), at most 10 frames. */
void ai_op68(register Fighter *fighter)
{
    switch (g_ai_slots[g_ai_cur_slot].phase) {
    case 0:
        g_ai_run_flag = 0;
        g_ai_slots[g_ai_cur_slot].timer1c = 10;
        g_ai_slots[g_ai_cur_slot].phase++;
        break;
    case 1:
        g_ai_run_flag = 0;
        if (--g_ai_slots[g_ai_cur_slot].timer1c == 0 ||
            ai_calc_angle_to_target(fighter) >= ANGLE_45) {
            g_ai_slots[g_ai_cur_slot].phase++;
        }
        break;
    case 2:
        g_ai_run_flag = 1;
        ai_clear_op_state();
        g_ai_slots[g_ai_cur_slot].pc = (unsigned short *)g_ai_pc;
        break;
    }
}

/* Op 69: one frame toward the goal point, along a path that bends around the goal object when it stands in the
   way. */
void ai_op69(Fighter *fighter)
{
    int goal_angle, point_angle;
    unsigned short dir;

    goal_angle = ai_calc_goal_angle(fighter);
    point_angle = ai_calc_angle_to_goal_point(fighter);
    if (goal_angle - point_angle > 0) {
        if (goal_angle - point_angle <= ANGLE_90) {
            dir = ai_angle_to_pad_dir(point_angle + 0x5555);
            goto done;
        }
        goto use_a;
    } else {
        int try_angle;
        if (point_angle - goal_angle > ANGLE_90) {
        use_a:
            try_angle = goal_angle;
        } else {
            try_angle = point_angle - 0x5555;
        }
        if (0U) { /* no effect: steers SHC's registers */
        }
        dir = ai_angle_to_pad_dir(try_angle);
        if (0U) /* no effect: steers SHC's registers */
            goto use_a;
    }
done:
    fighter->held |= dir;
    g_ai_run_flag = 1;
    ai_clear_op_state();
    g_ai_slots[g_ai_cur_slot].pc = (unsigned short *)g_ai_pc;
}
