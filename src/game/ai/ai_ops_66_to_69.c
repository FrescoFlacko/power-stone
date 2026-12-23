/* @unit 0c052150-0c052630 -macsave=1 -extra=a=400 */

#define OWN_g_ai_slots
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    unsigned char f00;
    unsigned char active; /* 0x01 */
} AiTarget;

extern AiSlot g_ai_slots[4];
extern int ai_calc_goal_angle(Fighter *);
extern int ai_calc_angle_to_goal_point(Fighter *);
extern int ai_calc_angle_to_target(Fighter *);

void ai_op66(Fighter *f)
{
    int ang;
    unsigned short d1, d0;

    ang = ai_calc_goal_angle(f);
    (void)&d0;
    d0 = ai_angle_to_pad_dir(ang + 0x4000);
    d1 = ai_angle_to_pad_dir(ang - 0x4000);
    if (0U)
        f++;
    switch (g_ai_slots[g_ai_cur_slot].phase) {
    case 0:
        g_ai_run_flag = 0;
        g_ai_slots[g_ai_cur_slot].f2a = (unsigned int)(math_rand_float() * 255.0f) % 2;
        g_ai_slots[g_ai_cur_slot].phase++;
    case 1:
        g_ai_run_flag = 0;
        if (g_ai_slots[g_ai_cur_slot].f2a) {
            f->held |= d0;
        } else {
            f->held |= d1;
        }
        g_ai_slots[g_ai_cur_slot].phase++;
        break;
    case 2:
        g_ai_run_flag = 0;
        g_ai_slots[g_ai_cur_slot].phase++;
        break;
    case 3:
        g_ai_run_flag = 0;
        if (g_ai_slots[g_ai_cur_slot].f2a) {
            f->held |= d0;
        } else {
            f->held |= d1;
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

void ai_op67(Fighter *f)
{
    short arg;
    int ang;
    unsigned short d1, d0;

    arg = *g_ai_pc++;
    ang = ai_calc_goal_angle(f);
    if ((unsigned short)(ang - g_ai_slots[g_ai_cur_slot].goal_angle + 0x1000) < 0x2000) {
        ang = g_ai_slots[g_ai_cur_slot].goal_angle;
    } else {
        g_ai_slots[g_ai_cur_slot].goal_angle = ang;
    }
    d0 = ai_angle_to_pad_dir(ang);
    d1 = ai_angle_to_pad_dir(ang + 0x8000);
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
            g_ai_slots[g_ai_cur_slot].f2a = 1;
        } else {
            g_ai_slots[g_ai_cur_slot].timer1c = -arg;
            g_ai_slots[g_ai_cur_slot].f2a = 0;
        }
        if (f->state_id == 31) {
            g_ai_slots[g_ai_cur_slot].phase = 3;
            goto case3;
        }
        g_ai_slots[g_ai_cur_slot].phase++;
        break;
    case 1:
        g_ai_run_flag = 0;
        if (g_ai_slots[g_ai_cur_slot].f2a) {
            f->held |= d0;
        } else {
            f->held |= d1;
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
        if (g_ai_slots[g_ai_cur_slot].f2a) {
            f->held |= d0;
        } else {
            f->held |= d1;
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

void ai_op68(register Fighter *f)
{
    switch (g_ai_slots[g_ai_cur_slot].phase) {
    case 0:
        g_ai_run_flag = 0;
        g_ai_slots[g_ai_cur_slot].timer1c = 10;
        g_ai_slots[g_ai_cur_slot].phase++;
        break;
    case 1:
        g_ai_run_flag = 0;
        if (--g_ai_slots[g_ai_cur_slot].timer1c == 0 || ai_calc_angle_to_target(f) >= 0x2000) {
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

void ai_op69(Fighter *f)
{
    int a, b;
    unsigned short dir;

    a = ai_calc_goal_angle(f);
    b = ai_calc_angle_to_goal_point(f);
    if (a - b > 0) {
        if (a - b <= 0x4000) {
            dir = ai_angle_to_pad_dir(b + 0x5555);
            goto done;
        }
        goto use_a;
    } else {
        int d;
        if (b - a > 0x4000) {
        use_a:
            d = a;
        } else {
            d = b - 0x5555;
        }
        if (0U) {
        }
        dir = ai_angle_to_pad_dir(d);
        if (0U)
            goto use_a;
    }
done:
    f->held |= dir;
    g_ai_run_flag = 1;
    ai_clear_op_state();
    g_ai_slots[g_ai_cur_slot].pc = (unsigned short *)g_ai_pc;
}
