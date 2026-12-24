/* @unit 0c04fed8-0c051e2c -macsave=1 -extra=a=400 */
/* AI script goal helpers (angle, distance, pad direction) and the movement opcodes built on them. */
#define OWN_g_ai_slots
#define OWN_g_cam_yaw16
#define OWN_g_frame_counter
#include "game/globals.h"
#include "../include/ps1_constants.h"

typedef struct FighterView FighterView;
struct FighterView {
    signed char active; /* 0x0000 */
    signed char visible; /* 0x0001 */
    signed char cls; /* 0x0002 */
    signed char slot;
    signed char chara; /* 0x0004 */
    char p0005[0x1C - 5];
    FighterView *opponent; /* 0x001C */
    Vec3 pos; /* 0x0020 */
    int rot_x;
    int yaw; /* 0x0030 */
    int rot_z;
    Vec3 vel; /* 0x0038 */
    char p0044[0x270 - 0x44];
    Vec3 heading; /* 0x0270 */
    char p027c[0x2DC - 0x27C];
    int held; /* 0x02DC */
    int held_prev; /* 0x02E0 */
    char p02e4[0x30D - 0x2E4];
    signed char f30d; /* 0x030D */
    char p030e[0x71BA - 0x30E];
    signed char state_id; /* 0x71BA */
    char p71bb;
    signed char ground_mode; /* 0x71BC */
    char p71bd[0x7206 - 0x71BD];
    unsigned char state_ticks; /* 0x7206 */
    char p7207[0x7234 - 0x7207];
    signed char state_limit; /* 0x7234 */
    char p7235[0x72D0 - 0x7235];
};
extern AiSlot g_ai_slots[4];
extern int g_frame_counter;
extern float math_rand_float(void);
extern short g_cam_yaw16;
extern void ai_clear_op_state(void);
extern unsigned short ai_calc_gap_to_target(FighterView *f);
extern float math_signed_sqrt(float v);
extern int math_atan_angle16(float v);

#define SLOT g_ai_slots[g_ai_cur_slot]
#define SQ(v) ((v) * (v))

/* Heading to the goal object. Far from the opponent (over 300) it aims where the goal will be in 10 frames. */
int ai_calc_goal_angle(FighterView *fighter)
{
    float dx, dz;
    AiSlot *slot;
    int angle;

    if (((FighterView *)SLOT.goal_obj)->active) {
        if (math_signed_sqrt(SQ(fighter->pos.x - fighter->opponent->pos.x) +
                             SQ(fighter->pos.z - fighter->opponent->pos.z)) > 300.0f) {
            slot = &SLOT;
            slot->goal_pos.x = ((FighterView *)slot->goal_obj)->pos.x +
                               ((FighterView *)slot->goal_obj)->vel.x * 10.0f;
            SLOT.goal_pos.y = ((FighterView *)SLOT.goal_obj)->pos.y;
            SLOT.goal_pos.z = ((FighterView *)SLOT.goal_obj)->pos.z +
                              ((FighterView *)SLOT.goal_obj)->vel.z * 10.0f;
        } else {
            SLOT.goal_pos.x = ((FighterView *)SLOT.goal_obj)->pos.x;
            SLOT.goal_pos.y = ((FighterView *)SLOT.goal_obj)->pos.y;
            SLOT.goal_pos.z = ((FighterView *)SLOT.goal_obj)->pos.z;
        }
    }
    dx = SLOT.goal_pos.x - fighter->pos.x;
    dz = SLOT.goal_pos.z - fighter->pos.z;
    if (dx == 0.0f) {
        dx = 9.99999997e-07f;
    }
    angle = math_atan_angle16(-dz / dx);
    if (dx < 0.0f) {
        angle += ANGLE_180;
    }
    angle += ANGLE_90;
    return (unsigned short)angle;
}

/* Heading to the goal point, without looking at the goal object. */
int ai_calc_angle_to_goal_point(FighterView *fighter)
{
    float x, z;
    int angle;

    x = SLOT.goal_pos.x - fighter->pos.x;
    z = SLOT.goal_pos.z - fighter->pos.z;
    if (x == 0.0f) {
        x = 9.99999997e-07f;
    }
    angle = math_atan_angle16(-z / x);
    if (x < 0.0f) {
        angle += ANGLE_180;
    }
    angle += ANGLE_90;
    return (unsigned short)angle;
}

/* Distance on the ground to the goal object, less the body radius when it is a fighter. */
short ai_calc_dist_to_goal_obj(FighterView *fighter)
{
    FighterView *goal = (FighterView *)SLOT.goal_obj;
    float own_x, own_z, goal_x, goal_z, dx, dz;
    int dist;

    own_x = fighter->pos.x;
    own_z = fighter->pos.z;
    goal_x = goal->pos.x;
    goal_z = goal->pos.z;
    dx = own_x - goal_x;
    dz = own_z - goal_z;
    dist = (int)math_signed_sqrt(dx * dx + dz * dz);
    if (goal->cls == OBJ_CLASS_FIGHTER) {
        dist -= g_tab_char_radius[goal->chara];
    }
    return dist;
}

/* Distance on the ground to the goal point. */
short ai_calc_dist_to_goal_point(FighterView *fighter)
{
    float own_x, own_z, goal_x, goal_z, dx, dz;
    int dist;

    own_x = fighter->pos.x;
    own_z = fighter->pos.z;
    goal_x = SLOT.goal_pos.x;
    goal_z = SLOT.goal_pos.z;
    dx = own_x - goal_x;
    dz = own_z - goal_z;
    dist = (int)math_signed_sqrt(dx * dx + dz * dz);
    return dist;
}

/* Turns a world heading into one of the eight directions of the stick, as the camera shows it. */
unsigned short ai_angle_to_pad_dir(int angle)
{
    unsigned char dir;

    angle = (unsigned short)(angle - g_cam_yaw16 + 0xD000);
    dir = angle / ANGLE_45 & 7;
    return g_tab_pad_dir_bits[dir];
}

/* Op 1: walks until the goal object is `arg` away (within 20 units), toward it or back. Like the other movement
   ops it keeps the last heading while the new one differs by less than 22.5 degrees, so that the stick does not
   flicker, and it gives up when the goal disappears. */
void ai_op1(FighterView *fighter)
{
    int angle;
    short arg;
    unsigned short back;
    unsigned short pad_dir;
    short dist;

    angle = ai_calc_goal_angle(fighter);
    if ((unsigned short)(angle - (short)SLOT.goal_angle + 0x1000) < ANGLE_45) {
        angle = SLOT.goal_angle;
    } else {
        SLOT.goal_angle = angle;
    }
    pad_dir = ai_angle_to_pad_dir(angle);
    back = ai_angle_to_pad_dir(angle + ANGLE_180);
    arg = *(*(short **)&g_ai_pc)++;
    dist = ai_calc_dist_to_goal_obj(fighter);
    if (((FighterView *)SLOT.goal_obj)->visible == 0) {
        goto done;
    }
    switch (SLOT.phase) {
    case 0:
        g_ai_run_flag = 0;
        SLOT.phase++;
    case 1:
        g_ai_run_flag = 0;
        if (arg < dist - 20) {
            fighter->held |= pad_dir;
            return;
        }
        if (arg > dist + 20) {
            fighter->held |= back;
            return;
        }
        SLOT.phase++;
        return;
    case 2:
        break;
    default:
        return;
    }
done:
    g_ai_run_flag = 1;
    ai_clear_op_state();
    SLOT.pc = (unsigned short *)(*(short **)&g_ai_pc);
}

/* Op 76: climbs, holding the stick toward the goal until the height `arg` is reached. */
void ai_op76(FighterView *fighter)
{
    int angle;
    short arg;
    unsigned short back;
    unsigned short pad_dir;
    short dist;

    arg = *(*(short **)&g_ai_pc)++;
    angle = ai_calc_angle_to_goal_point(fighter);
    if ((unsigned short)(angle - (short)SLOT.goal_angle + 0x1000) < ANGLE_45) {
        angle = SLOT.goal_angle;
    } else {
        SLOT.goal_angle = angle;
    }
    pad_dir = ai_angle_to_pad_dir(angle);
    back = ai_angle_to_pad_dir(angle + ANGLE_180);
    dist = ai_calc_dist_to_goal_obj(fighter);
    if (((FighterView *)SLOT.goal_obj)->visible == 0) {
        goto done;
    }
    switch (SLOT.phase) {
    case 0:
        g_ai_run_flag = 0;
        SLOT.phase++;
    case 1:
        g_ai_run_flag = 0;
        if (dist - 10 > 0) {
            fighter->held |= pad_dir;
        }
        if (dist + 10 < 0) {
            fighter->held |= back;
        }
        if (fighter->pos.y >= (float)arg) {
            SLOT.phase++;
        }
        return;
    case 2:
    done:
        g_ai_run_flag = 1;
        ai_clear_op_state();
        SLOT.pc = (unsigned short *)(*(short **)&g_ai_pc);
        break;
    }
}

/* Op 51: walks toward the goal for `arg` frames, or away from it when `arg` is negative. */
void ai_op51(FighterView *fighter)
{
    short arg;
    int angle;
    unsigned short back;
    unsigned short pad_dir;

    arg = *(*(short **)&g_ai_pc)++;
    angle = ai_calc_goal_angle(fighter);
    if ((unsigned short)(angle - (short)SLOT.goal_angle + 0x1000) < ANGLE_45) {
        angle = SLOT.goal_angle;
    } else {
        SLOT.goal_angle = angle;
    }
    pad_dir = ai_angle_to_pad_dir(angle);
    back = ai_angle_to_pad_dir(angle + ANGLE_180);
    if (((FighterView *)SLOT.goal_obj)->visible == 0) {
        goto done;
    }
    switch (SLOT.phase) {
    case 0:
        g_ai_run_flag = 0;
        if (arg == 0) {
            arg = 1;
        }
        if (arg > 0) {
            SLOT.timer1c = arg;
            SLOT.choice = 1;
        } else {
            SLOT.timer1c = -arg;
            SLOT.choice = 0;
        }
        SLOT.phase++;
    case 1:
        g_ai_run_flag = 0;
        if (SLOT.choice) {
            fighter->held |= pad_dir;
        } else {
            fighter->held |= back;
        }
        if (--SLOT.timer1c == 0) {
            SLOT.phase++;
        }
        break;
    case 2:
    done:
        g_ai_run_flag = 1;
        ai_clear_op_state();
        SLOT.pc = (unsigned short *)(*(short **)&g_ai_pc);
        break;
    }
}

/* Op 5: taps the stick twice in the direction `arg` degrees from the goal, which starts a run. */
void ai_op5(FighterView *fighter)
{
    int angle;
    unsigned short dir;

    angle = ai_calc_goal_angle(fighter);
    if ((unsigned short)(angle - (short)SLOT.goal_angle + 0x1000) < ANGLE_45) {
        angle = SLOT.goal_angle;
    } else {
        SLOT.goal_angle = angle;
    }
    dir = ai_angle_to_pad_dir(angle +
                              (int)((float)*(*(short **)&g_ai_pc)++ * ANGLE_TURN / DEGREES_TURN));
    switch (SLOT.phase) {
    case 0:
        g_ai_run_flag = 0;
        SLOT.timer1c = 1;
        SLOT.phase++;
        break;
    case 1:
        g_ai_run_flag = 0;
        if (--SLOT.timer1c == 0) {
            SLOT.phase++;
        }
        break;
    case 2:
        g_ai_run_flag = 0;
        fighter->held |= dir;
        SLOT.phase++;
        break;
    case 3:
        g_ai_run_flag = 0;
        SLOT.phase++;
        break;
    case 4:
        g_ai_run_flag = 0;
        fighter->held |= dir;
        SLOT.phase++;
    case 5:
        g_ai_run_flag = 1;
        ai_clear_op_state();
        SLOT.pc = (unsigned short *)(*(short **)&g_ai_pc);
        break;
    }
}

/* Op 4: runs until the goal object is `arg` away. Phases 0 to 3 tap the stick (a double tap starts a run), phase 4
   holds it. Someone who runs already, or is over 300 away, goes straight to phase 4. A hidden goal ends the op,
   but not when it is Garuda in the middle of a move. */
void ai_op4(FighterView *fighter)
{
    int angle;
    short arg;
    unsigned short back;
    unsigned short pad_dir;
    short dist;

    angle = ai_calc_goal_angle(fighter);
    if ((unsigned short)(angle - (short)SLOT.goal_angle + 0x1000) < ANGLE_45) {
        angle = SLOT.goal_angle;
    } else {
        SLOT.goal_angle = angle;
    }
    pad_dir = ai_angle_to_pad_dir(angle);
    back = ai_angle_to_pad_dir(angle + ANGLE_180);
    arg = *(*(short **)&g_ai_pc)++;
    dist = ai_calc_dist_to_goal_obj(fighter);
    if (((FighterView *)SLOT.goal_obj)->visible == 0) {
        FighterView *target = (FighterView *)SLOT.goal_obj;

        if (target->active == 0 || target->chara != CHARA_GARUDA || target->f30d != 0) {
            goto done;
        }
    }
    switch (SLOT.phase) {
    case 0:
        g_ai_run_flag = 0;
        if (fighter->state_id == PL_STATE_RUN || (float)ai_calc_gap_to_target(fighter) > 300.0f) {
            SLOT.phase = 4;
            goto approach;
        }
        SLOT.timer1c = 1;
        SLOT.phase++;
    case 1:
        g_ai_run_flag = 0;
        if (--SLOT.timer1c) {
            return;
        }
        SLOT.phase++;
        break;
    case 2:
        g_ai_run_flag = 0;
        if (arg < dist - 20) {
            fighter->held |= pad_dir;
        }
        if (arg > dist + 20) {
            fighter->held |= back;
        }
        SLOT.phase++;
        break;
    case 3:
        g_ai_run_flag = 0;
        SLOT.phase++;
        break;
    case 4:
    approach:
        g_ai_run_flag = 0;
        if (arg < dist - 20) {
            fighter->held |= pad_dir;
            return;
        }
        if (arg > dist + 20) {
            if (0U) { /* no effect: steers SHC's registers */
                fighter->held = dist;
            }
            fighter->held |= back;
            return;
        }
        if (arg < dist - 10) {
            fighter->held |= pad_dir;
        }
        if (arg > dist + 10) {
            fighter->held |= back;
        }
        SLOT.phase++;
        return;
    case 5:
    done:
        g_ai_run_flag = 1;
        ai_clear_op_state();
        SLOT.pc = (unsigned short *)(*(short **)&g_ai_pc);
        break;
    }
}

/* Returns the angle opposite to the heading vector */
int ai_calc_reverse_heading_angle(FighterView *fighter)
{
    float x, z;
    int angle;

    x = -fighter->heading.x;
    z = -fighter->heading.z;
    if (x == 0.0f) {
        x = 9.99999997e-07f;
    }
    angle = math_atan_angle16(-z / x);
    if (x < 0.0f) {
        angle += ANGLE_180;
    }
    angle += ANGLE_90;
    return (unsigned short)angle;
}

/* Op 86: turns away from the own heading for two frames, then presses X and Y together. */
void ai_op86(FighterView *fighter)
{
    unsigned short dir;

    dir = ai_angle_to_pad_dir(ai_calc_reverse_heading_angle(fighter));
    switch (SLOT.phase) {
    case 0:
        g_ai_run_flag = 0;
        SLOT.timer1c = 2;
        SLOT.phase++;
    case 1:
        g_ai_run_flag = 0;
        fighter->held |= dir;
        if (--SLOT.timer1c == 0) {
            fighter->held |= BTN_XY;
            SLOT.phase++;
        }
        break;
    case 2:
        g_ai_run_flag = 0;
        fighter->held |= BTN_XY;
        SLOT.phase++;
        break;
    case 3:
        g_ai_run_flag = 1;
        ai_clear_op_state();
        SLOT.pc = (unsigned short *)(*(short **)&g_ai_pc);
        break;
    }
}

/* Op 3: jumps, holding A for `arg` frames with the stick toward the goal point, or away when `arg` is negative. */
void ai_op3(FighterView *fighter)
{
    short arg;
    int angle;
    unsigned short pad_dir;
    unsigned short back;

    arg = *(*(short **)&g_ai_pc)++;
    angle = ai_calc_angle_to_goal_point(fighter);
    pad_dir = ai_angle_to_pad_dir(angle);
    back = ai_angle_to_pad_dir(angle + ANGLE_180);
    switch (SLOT.phase) {
    case 0:
        g_ai_run_flag = 0;
        if (arg == 0) {
            arg = 1;
        }
        if (arg > 0) {
            SLOT.timer1c = arg;
            SLOT.choice = 1;
        } else {
            SLOT.timer1c = -arg;
            SLOT.choice = 0;
        }
        SLOT.phase++;
    case 1:
        g_ai_run_flag = 0;
        fighter->held |= BTN_A;
        if (SLOT.choice) {
            fighter->held |= pad_dir;
        } else {
            fighter->held |= back;
        }
        if (--SLOT.timer1c == 0) {
            SLOT.phase++;
        }
        break;
    case 2:
        g_ai_run_flag = 0;
        ai_clear_op_state();
        SLOT.pc = (unsigned short *)(*(short **)&g_ai_pc);
        break;
    }
}

/* Op 2: presses the buttons `arg` once, after all buttons were released. */
void ai_op2(FighterView *fighter)
{
    unsigned short arg;

    arg = *(*(short **)&g_ai_pc)++;
    switch (SLOT.phase) {
    case 0:
        g_ai_run_flag = 0;
        if (fighter->held_prev) {
            break;
        }
        SLOT.phase++;
    case 1:
        g_ai_run_flag = 0;
        fighter->held |= (unsigned short)arg;
        SLOT.phase++;
        break;
    case 2:
        g_ai_run_flag |= arg;
        SLOT.phase++;
        break;
    case 3:
        g_ai_run_flag = 1;
        ai_clear_op_state();
        SLOT.pc = (unsigned short *)(*(short **)&g_ai_pc);
        break;
    }
}

/* Op 83: presses the buttons `arg` with the stick toward the goal, after all buttons were released. */
void ai_op83(FighterView *fighter)
{
    unsigned short dir;
    short arg;

    dir = ai_angle_to_pad_dir(ai_calc_goal_angle(fighter));
    arg = *(*(short **)&g_ai_pc)++;
    switch (SLOT.phase) {
    case 0:
        g_ai_run_flag = 0;
        if (fighter->held_prev) {
            break;
        }
        SLOT.phase++;
    case 1:
        g_ai_run_flag = 0;
        fighter->held |= (unsigned int)(unsigned short)arg;
        SLOT.phase++;
        break;
    case 2:
        g_ai_run_flag = 0;
        fighter->held |= (unsigned short)dir | (unsigned short)arg;
        SLOT.phase++;
        break;
    case 3:
        g_ai_run_flag = 0;
        SLOT.phase++;
        break;
    case 4:
        g_ai_run_flag = 1;
        ai_clear_op_state();
        SLOT.pc = (unsigned short *)(*(short **)&g_ai_pc);
        break;
    }
}

void ai_op42_wait_until_idle(FighterView *fighter)
{
    if (fighter->state_id == PL_STATE_IDLE) {
        SLOT.pc = (unsigned short *)(*(short **)&g_ai_pc);
        ai_clear_op_state();
        g_ai_run_flag = 1;
    } else {
        g_ai_run_flag = 0;
    }
}

void ai_op80_wait_until_actionable(FighterView *fighter)
{
    if (fighter->state_id == PL_STATE_IDLE || fighter->state_id == PL_STATE_WALK ||
        fighter->state_id == PL_STATE_RUN) {
        g_ai_slots[g_ai_cur_slot].pc = (unsigned short *)(*(short **)&g_ai_pc);
        ai_clear_op_state();
        g_ai_run_flag = 1;
    } else {
        g_ai_run_flag = 0;
    }
}

void ai_op46_wait_until_free(FighterView *fighter)
{
    if (fighter->state_id == PL_STATE_IDLE || fighter->state_id == PL_STATE_WALK ||
        fighter->state_id == PL_STATE_RUN || fighter->state_id == PL_STATE_JUMP) {
        g_ai_slots[g_ai_cur_slot].pc = (unsigned short *)(*(short **)&g_ai_pc);
        ai_clear_op_state();
        g_ai_run_flag = 1;
    } else {
        g_ai_run_flag = 0;
    }
}

/* Op 82: waits until the attack has reached the frame from which it can be continued. */
void ai_op82(FighterView *fighter)
{
    if (fighter->state_ticks > fighter->state_limit) {
        g_ai_slots[g_ai_cur_slot].pc = (unsigned short *)(*(short **)&g_ai_pc);
        ai_clear_op_state();
        g_ai_run_flag = 1;
    } else {
        g_ai_run_flag = 0;
    }
}

void ai_op81_wait_while_target_busy(FighterView *fighter)
{
    if (fighter->opponent->state_id != PL_STATE_HIT &&
        fighter->opponent->state_id != PL_STATE_RECOVER &&
        fighter->opponent->state_id != PL_STATE_DOWN &&
        fighter->opponent->state_id != PL_STATE_GET_UP) {
        g_ai_slots[g_ai_cur_slot].pc = (unsigned short *)(*(short **)&g_ai_pc);
        ai_clear_op_state();
        g_ai_run_flag = 1;
    } else {
        g_ai_run_flag = 0;
    }
}

/* Op 43: waits until the jump is above the goal or no longer rises. */
void ai_op43(FighterView *fighter)
{
    AiSlot *slot = &g_ai_slots[g_ai_cur_slot];
    if ((short)(fighter->pos.y - ((FighterView *)slot->goal_obj)->pos.y) > 0 ||
        fighter->vel.y < 1.0f) {
        slot->pc = (unsigned short *)(*(short **)&g_ai_pc);
        ai_clear_op_state();
        g_ai_run_flag = 1;
    } else {
        g_ai_run_flag = 0;
    }
}

/* Op 87: waits until the opponent is on the ground. */
void ai_op87(FighterView *fighter)
{
    if (fighter->opponent->ground_mode != GROUND_AIR) {
        g_ai_slots[g_ai_cur_slot].pc = (unsigned short *)(*(short **)&g_ai_pc);
        ai_clear_op_state();
        g_ai_run_flag = 1;
    } else {
        g_ai_run_flag = 0;
    }
}

/* Op 60: waits `arg` frames. */
void ai_op60(void)
{
    short count;

    count = *(*(short **)&g_ai_pc)++;
    switch (g_ai_slots[g_ai_cur_slot].phase) {
    case 0:
        g_ai_run_flag = 0;
        g_ai_slots[g_ai_cur_slot].timer1a = count;
        g_ai_slots[g_ai_cur_slot].phase++;
    case 1:
        g_ai_run_flag = 0;
        if (--g_ai_slots[g_ai_cur_slot].timer1a == 0) {
            g_ai_slots[g_ai_cur_slot].phase++;
        }
        break;
    case 2:
        g_ai_run_flag = 1;
        ai_clear_op_state();
        g_ai_slots[g_ai_cur_slot].pc = (unsigned short *)(*(short **)&g_ai_pc);
        break;
    }
}

/* Op 47: circles the goal while walking to the distance `arg`; the side is chosen by chance. */
void ai_op47(FighterView *fighter)
{
    short target_dist;
    short dist;
    int angle;
    unsigned short pad_back;
    unsigned short pad_fwd;
    int try_angle;

    target_dist = *(*(short **)&g_ai_pc)++;
    dist = ai_calc_dist_to_goal_obj(fighter);
    switch (g_ai_slots[g_ai_cur_slot].phase) {
    case 0:
        g_ai_run_flag = 0;
        g_ai_slots[g_ai_cur_slot].choice = (unsigned int)(math_rand_float() * RAND_SPAN) % 2;
        g_ai_slots[g_ai_cur_slot].phase++;
    case 1:
        g_ai_run_flag = 0;
        angle = ai_calc_goal_angle(fighter);
        if (g_ai_slots[g_ai_cur_slot].choice) {
            try_angle = angle + ANGLE_90;
            ai_angle_to_pad_dir(try_angle);
            try_angle = angle + 0x5555;
            pad_back = ai_angle_to_pad_dir(try_angle);
            try_angle = angle + 0x2aaa;
        } else {
            if (0U) { /* no effect: steers SHC's registers */
            }
            try_angle = angle + ANGLE_270;
            ai_angle_to_pad_dir(try_angle);
            try_angle = angle + 0xaaaa;
            pad_back = ai_angle_to_pad_dir(try_angle);
            try_angle = angle + 0xd555;
        }
        pad_fwd = ai_angle_to_pad_dir(try_angle);
        if (target_dist < dist - 10) {
            fighter->held |= pad_fwd;
            return;
        }
        if (target_dist > dist + 10) {
            fighter->held |= pad_back;
            return;
        }
        g_ai_slots[g_ai_cur_slot].phase++;
        break;
    case 2:
        g_ai_run_flag = 1;
        ai_clear_op_state();
        g_ai_slots[g_ai_cur_slot].pc = (unsigned short *)(*(short **)&g_ai_pc);
        break;
    }
}

/* Op 48: like op 47 in a zigzag: ahead, right, ahead, left, 20 frames each. */
void ai_op48(FighterView *fighter)
{
    short opcode;
    short dist;
    int angle;
    unsigned short dir1;
    unsigned short dir2;

    opcode = *(*(short **)&g_ai_pc)++;
    dist = ai_calc_dist_to_goal_obj(fighter);
    switch (g_ai_slots[g_ai_cur_slot].phase) {
    case 0:
        g_ai_run_flag = 0;
        g_ai_slots[g_ai_cur_slot].phase++;
    case 1:
        g_ai_run_flag = 0;
        angle = ai_calc_goal_angle(fighter);
        g_ai_slots[g_ai_cur_slot].choice = (short)((unsigned int)g_frame_counter % 80) / 20;
        switch (g_ai_slots[g_ai_cur_slot].choice) {
        case 0:
            dir1 = ai_angle_to_pad_dir(angle);
            dir2 = ai_angle_to_pad_dir(angle + ANGLE_180);
            break;
        case 1:
            dir1 = ai_angle_to_pad_dir(angle + ANGLE_90);
            dir2 = ai_angle_to_pad_dir(angle + ANGLE_270);
            break;
        case 2:
            dir1 = ai_angle_to_pad_dir(angle);
            dir2 = ai_angle_to_pad_dir(angle + ANGLE_180);
            break;
        case 3:
            dir1 = ai_angle_to_pad_dir(angle - ANGLE_90);
            dir2 = ai_angle_to_pad_dir(angle + ANGLE_90);
            break;
        }
        if (opcode < dist - 10) {
            fighter->held |= dir1;
            return;
        }
        if (opcode > dist + 10) {
            fighter->held |= dir2;
            return;
        }
        g_ai_slots[g_ai_cur_slot].phase++;
        break;
    case 2:
        g_ai_run_flag = 1;
        ai_clear_op_state();
        g_ai_slots[g_ai_cur_slot].pc = (unsigned short *)(*(short **)&g_ai_pc);
        break;
    }
}

/* Op 49: op 47 at a run. Phases 0 to 3 double tap the stick, phase 4 runs at 45 degrees past the goal until the
   distance `arg` is reached. */
void ai_op49(FighterView *fighter)
{
    short opcode;
    short dist;
    int angle;
    unsigned short dir1;
    unsigned short dir2;

    opcode = *(*(short **)&g_ai_pc)++;
    dist = ai_calc_dist_to_goal_obj(fighter);
    switch (g_ai_slots[g_ai_cur_slot].phase) {
    case 0:
        g_ai_run_flag = 0;
        g_ai_slots[g_ai_cur_slot].choice = (unsigned int)(math_rand_float() * RAND_SPAN) % 2;
        g_ai_slots[g_ai_cur_slot].timer1c = 1;
        if (fighter->state_id == PL_STATE_RUN) {
            g_ai_slots[g_ai_cur_slot].phase = 4;
        } else {
            g_ai_slots[g_ai_cur_slot].phase++;
        }
        break;
    case 1:
        g_ai_run_flag = 0;
        if (--g_ai_slots[g_ai_cur_slot].timer1c != 0) {
            return;
        }
        g_ai_slots[g_ai_cur_slot].phase++;
        break;
    case 2:
        g_ai_run_flag = 0;
        angle = ai_calc_goal_angle(fighter);
        if (g_ai_slots[g_ai_cur_slot].choice) {
            dir1 = ai_angle_to_pad_dir(angle + ANGLE_135);
            dir2 = ai_angle_to_pad_dir(angle + ANGLE_45);
        } else {
            dir1 = ai_angle_to_pad_dir(angle + 0xa000);
            dir2 = ai_angle_to_pad_dir(angle + 0xe000);
        }
        if (opcode < dist - 10) {
            fighter->held |= dir2;
        }
        if (opcode > dist + 10) {
            fighter->held |= dir1;
        }
        g_ai_slots[g_ai_cur_slot].phase++;
        break;
    case 3:
        g_ai_run_flag = 0;
        g_ai_slots[g_ai_cur_slot].phase++;
        break;
    case 4:
        g_ai_run_flag = 0;
        angle = ai_calc_goal_angle(fighter);
        if (g_ai_slots[g_ai_cur_slot].choice) {
            dir1 = ai_angle_to_pad_dir(angle + ANGLE_135);
            dir2 = ai_angle_to_pad_dir(angle + ANGLE_45);
        } else {
            dir1 = ai_angle_to_pad_dir(angle + 0xa000);
            dir2 = ai_angle_to_pad_dir(angle + 0xe000);
        }
        if (opcode < dist - 10) {
            fighter->held |= dir2;
            return;
        }
        if (opcode > dist + 10) {
            fighter->held |= dir1;
            return;
        }
        dir2 = ai_angle_to_pad_dir(angle);
        fighter->held |= dir2;
        g_ai_slots[g_ai_cur_slot].phase++;
        break;
    case 5:
        g_ai_run_flag = 1;
        ai_clear_op_state();
        g_ai_slots[g_ai_cur_slot].pc = (unsigned short *)(*(short **)&g_ai_pc);
        break;
    }
}

/* Op 50: op 48 at a run, with turns of 45 degrees. */
void ai_op50(FighterView *fighter)
{
    short opcode;
    short dist;
    int angle;
    unsigned short dir1;
    unsigned short dir2;

    opcode = *(*(short **)&g_ai_pc)++;
    dist = ai_calc_dist_to_goal_obj(fighter);
    switch (g_ai_slots[g_ai_cur_slot].phase) {
    case 0:
        g_ai_run_flag = 0;
        g_ai_slots[g_ai_cur_slot].timer1c = 1;
        if (fighter->state_id == PL_STATE_RUN) {
            g_ai_slots[g_ai_cur_slot].phase = 4;
        } else {
            g_ai_slots[g_ai_cur_slot].phase++;
        }
        break;
    case 1:
        g_ai_run_flag = 0;
        if (--g_ai_slots[g_ai_cur_slot].timer1c != 0) {
            return;
        }
        g_ai_slots[g_ai_cur_slot].phase++;
        break;
    case 2:
        g_ai_run_flag = 0;
        angle = ai_calc_goal_angle(fighter);
        g_ai_slots[g_ai_cur_slot].choice = (short)((unsigned int)g_frame_counter % 80) / 20;
        switch (g_ai_slots[g_ai_cur_slot].choice) {
        case 0:
            dir1 = ai_angle_to_pad_dir(angle);
            dir2 = ai_angle_to_pad_dir(angle + ANGLE_180);
            break;
        case 1:
            dir1 = ai_angle_to_pad_dir(angle + ANGLE_45);
            dir2 = ai_angle_to_pad_dir(angle + 0xa000);
            break;
        case 2:
            dir1 = ai_angle_to_pad_dir(angle);
            dir2 = ai_angle_to_pad_dir(angle + ANGLE_180);
            break;
        case 3:
            dir1 = ai_angle_to_pad_dir(angle - ANGLE_45);
            dir2 = ai_angle_to_pad_dir(angle + ANGLE_135);
            break;
        }
        if (opcode < dist - 10) {
            fighter->held |= dir1;
        }
        if (opcode > dist + 10) {
            fighter->held |= dir2;
        }
        g_ai_slots[g_ai_cur_slot].phase++;
        break;
    case 3:
        g_ai_run_flag = 0;
        g_ai_slots[g_ai_cur_slot].phase++;
        break;
    case 4:
        g_ai_run_flag = 0;
        angle = ai_calc_goal_angle(fighter);
        g_ai_slots[g_ai_cur_slot].choice = (short)((unsigned int)g_frame_counter % 80) / 20;
        switch (g_ai_slots[g_ai_cur_slot].choice) {
        case 0:
            dir1 = ai_angle_to_pad_dir(angle);
            dir2 = ai_angle_to_pad_dir(angle + ANGLE_180);
            break;
        case 1:
            dir1 = ai_angle_to_pad_dir(angle + ANGLE_45);
            dir2 = ai_angle_to_pad_dir(angle + 0xa000);
            break;
        case 2:
            dir1 = ai_angle_to_pad_dir(angle);
            dir2 = ai_angle_to_pad_dir(angle + ANGLE_180);
            break;
        case 3:
            dir1 = ai_angle_to_pad_dir(angle - ANGLE_45);
            dir2 = ai_angle_to_pad_dir(angle + ANGLE_135);
            break;
        }
        if (opcode < dist - 10) {
            fighter->held |= dir1;
            return;
        }
        if (opcode > dist + 10) {
            fighter->held |= dir2;
            return;
        }
        dir2 = ai_angle_to_pad_dir(angle);
        fighter->held |= dir2;
        g_ai_slots[g_ai_cur_slot].phase++;
        break;
    case 5:
        g_ai_run_flag = 1;
        ai_clear_op_state();
        g_ai_slots[g_ai_cur_slot].pc = (unsigned short *)(*(short **)&g_ai_pc);
        break;
    }
}

/* Op 56: runs sideways around the goal for `arg` frames, to the side chosen by chance. */
void ai_op56(FighterView *fighter)
{
    short opcode;
    int angle;
    unsigned short dir1;
    unsigned short dir2;
    int try_angle;

    opcode = *(*(short **)&g_ai_pc)++;
    switch (g_ai_slots[g_ai_cur_slot].phase) {
    case 0:
        g_ai_run_flag = 0;
        g_ai_slots[g_ai_cur_slot].choice = (unsigned int)(math_rand_float() * RAND_SPAN) % 2;
        g_ai_slots[g_ai_cur_slot].timer1c = 1;
        if (fighter->state_id == PL_STATE_RUN) {
            g_ai_slots[g_ai_cur_slot].phase = 4;
        } else {
            g_ai_slots[g_ai_cur_slot].phase++;
        }
        break;
    case 1:
        g_ai_run_flag = 0;
        if (--g_ai_slots[g_ai_cur_slot].timer1c == 0) {
            g_ai_slots[g_ai_cur_slot].phase++;
        }
        break;
    case 2:
        g_ai_run_flag = 0;
        angle = ai_calc_goal_angle(fighter);
        try_angle = angle + ANGLE_90;
        dir1 = ai_angle_to_pad_dir(try_angle);
        try_angle = angle + ANGLE_270;
        dir2 = ai_angle_to_pad_dir(try_angle);
        if (g_ai_slots[g_ai_cur_slot].choice) {
            fighter->held |= dir1;
        } else {
            fighter->held |= dir2;
        }
        g_ai_slots[g_ai_cur_slot].phase++;
        break;
    case 3:
        g_ai_run_flag = 0;
        g_ai_slots[g_ai_cur_slot].timer1c = opcode;
        g_ai_slots[g_ai_cur_slot].phase++;
        break;
    case 4:
        g_ai_run_flag = 0;
        angle = ai_calc_goal_angle(fighter);
        try_angle = angle + ANGLE_90;
        dir1 = ai_angle_to_pad_dir(try_angle);
        try_angle = angle + ANGLE_270;
        dir2 = ai_angle_to_pad_dir(try_angle);
        if (--g_ai_slots[g_ai_cur_slot].timer1c == 0) {
            g_ai_slots[g_ai_cur_slot].phase++;
        }
        if (g_ai_slots[g_ai_cur_slot].choice) {
            fighter->held |= dir1;
        } else {
            fighter->held |= dir2;
        }
        break;
    case 5:
        g_ai_run_flag = 1;
        ai_clear_op_state();
        g_ai_slots[g_ai_cur_slot].pc = (unsigned short *)(*(short **)&g_ai_pc);
        break;
    }
}

/* Op 54: op 1 with the goal point instead of the goal object. */
void ai_op54(FighterView *fighter)
{
    int angle;
    unsigned short pad_fwd;
    unsigned short pad_back;
    short target_dist;
    short dist;

    angle = ai_calc_angle_to_goal_point(fighter);
    if ((unsigned short)(angle - g_ai_slots[g_ai_cur_slot].goal_angle + 0x1000) < ANGLE_45) {
        angle = g_ai_slots[g_ai_cur_slot].goal_angle;
    } else {
        g_ai_slots[g_ai_cur_slot].goal_angle = angle;
    }
    (void)&pad_fwd;
    pad_fwd = ai_angle_to_pad_dir(angle);
    pad_back = ai_angle_to_pad_dir(angle + ANGLE_180);
    target_dist = *(*(short **)&g_ai_pc)++;
    dist = ai_calc_dist_to_goal_point(fighter);
    switch (g_ai_slots[g_ai_cur_slot].phase) {
    case 0:
        g_ai_run_flag = 0;
        g_ai_slots[g_ai_cur_slot].phase++;
    case 1:
        g_ai_run_flag = 0;
        if (target_dist < dist - 20) {
            fighter->held |= pad_fwd;
            return;
        }
        if (target_dist > dist + 20) {
            fighter->held |= pad_back;
            return;
        }
        g_ai_slots[g_ai_cur_slot].phase++;
        break;
    case 2:
        g_ai_run_flag = 1;
        ai_clear_op_state();
        g_ai_slots[g_ai_cur_slot].pc = (unsigned short *)(*(short **)&g_ai_pc);
        break;
    }
}
