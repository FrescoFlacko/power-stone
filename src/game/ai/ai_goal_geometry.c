/* @unit 0c04fed8-0c051e2c -macsave=1 -extra=a=400 */
/* AI script goal helpers (angle, distance, pad direction) and the movement opcodes built on them. */
#define OWN_g_ai_slots
#define OWN_g_cam_yaw16
#define OWN_g_frame_counter
#include "game/globals.h"

typedef struct FighterView FighterView;
struct FighterView {
    signed char active; /* 0x0000 */
    signed char visible; /* 0x0001 */
    signed char cls; /* 0x0002 */
    signed char id;
    signed char kind; /* 0x0004 */
    char p0005[0x1C - 5];
    FighterView *target; /* 0x001C */
    Vec3 pos; /* 0x0020 */
    int rot_x;
    int yaw; /* 0x0030 */
    int rot_z;
    Vec3 vel; /* 0x0038 */
    char p0044[0x270 - 0x44];
    Vec3 heading; /* 0x0270 */
    char p027c[0x2DC - 0x27C];
    int buttons; /* 0x02DC */
    int locked; /* 0x02E0 */
    char p02e4[0x30D - 0x2E4];
    signed char f30d; /* 0x030D */
    char p030e[0x71BA - 0x30E];
    signed char state_id; /* 0x71BA */
    char p71bb;
    signed char f71bc; /* 0x71BC */
    char p71bd[0x7206 - 0x71BD];
    unsigned char f7206; /* 0x7206 */
    char p7207[0x7234 - 0x7207];
    signed char f7234; /* 0x7234 */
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

int ai_calc_goal_angle(FighterView *f)
{
    float x, z;
    AiSlot *s;
    int a;

    if (((FighterView *)SLOT.goal_obj)->active) {
        if (math_signed_sqrt(SQ(f->pos.x - f->target->pos.x) + SQ(f->pos.z - f->target->pos.z)) >
            300.0f) {
            s = &SLOT;
            s->goal_pos.x =
                ((FighterView *)s->goal_obj)->pos.x + ((FighterView *)s->goal_obj)->vel.x * 10.0f;
            SLOT.goal_pos.y = ((FighterView *)SLOT.goal_obj)->pos.y;
            SLOT.goal_pos.z = ((FighterView *)SLOT.goal_obj)->pos.z +
                              ((FighterView *)SLOT.goal_obj)->vel.z * 10.0f;
        } else {
            SLOT.goal_pos.x = ((FighterView *)SLOT.goal_obj)->pos.x;
            SLOT.goal_pos.y = ((FighterView *)SLOT.goal_obj)->pos.y;
            SLOT.goal_pos.z = ((FighterView *)SLOT.goal_obj)->pos.z;
        }
    }
    x = SLOT.goal_pos.x - f->pos.x;
    z = SLOT.goal_pos.z - f->pos.z;
    if (x == 0.0f) {
        x = 9.99999997e-07f;
    }
    a = math_atan_angle16(-z / x);
    if (x < 0.0f) {
        a += 0x8000;
    }
    a += 0x4000;
    return (unsigned short)a;
}

int ai_calc_angle_to_goal_point(FighterView *f)
{
    float x, z;
    int a;

    x = SLOT.goal_pos.x - f->pos.x;
    z = SLOT.goal_pos.z - f->pos.z;
    if (x == 0.0f) {
        x = 9.99999997e-07f;
    }
    a = math_atan_angle16(-z / x);
    if (x < 0.0f) {
        a += 0x8000;
    }
    a += 0x4000;
    return (unsigned short)a;
}

short ai_calc_dist_to_goal_obj(FighterView *f)
{
    FighterView *t = (FighterView *)SLOT.goal_obj;
    float x0, z0, x1, z1, dx, dz;
    int d;

    x0 = f->pos.x;
    z0 = f->pos.z;
    x1 = t->pos.x;
    z1 = t->pos.z;
    dx = x0 - x1;
    dz = z0 - z1;
    d = (int)math_signed_sqrt(dx * dx + dz * dz);
    if (t->cls == 0) {
        d -= g_tab_char_radius[t->kind];
    }
    return d;
}

short ai_calc_dist_to_goal_point(FighterView *f)
{
    float x0, z0, x1, z1, dx, dz;
    int d;

    x0 = f->pos.x;
    z0 = f->pos.z;
    x1 = SLOT.goal_pos.x;
    z1 = SLOT.goal_pos.z;
    dx = x0 - x1;
    dz = z0 - z1;
    d = (int)math_signed_sqrt(dx * dx + dz * dz);
    return d;
}

unsigned short ai_angle_to_pad_dir(int angle)
{
    unsigned char dir;

    angle = (unsigned short)(angle - g_cam_yaw16 + 0xD000);
    dir = angle / 0x2000 & 7;
    return g_tab_pad_dir_bits[dir];
}

void ai_op1(FighterView *f)
{
    int angle;
    short arg;
    unsigned short back;
    unsigned short fwd;
    short dist;

    angle = ai_calc_goal_angle(f);
    if ((unsigned short)(angle - (short)SLOT.goal_angle + 0x1000) < 0x2000) {
        angle = SLOT.goal_angle;
    } else {
        SLOT.goal_angle = angle;
    }
    fwd = ai_angle_to_pad_dir(angle);
    back = ai_angle_to_pad_dir(angle + 0x8000);
    arg = *(*(short **)&g_ai_pc)++;
    dist = ai_calc_dist_to_goal_obj(f);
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
            f->buttons |= fwd;
            return;
        }
        if (arg > dist + 20) {
            f->buttons |= back;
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

void ai_op76(FighterView *f)
{
    int angle;
    short arg;
    unsigned short back;
    unsigned short fwd;
    short dist;

    arg = *(*(short **)&g_ai_pc)++;
    angle = ai_calc_angle_to_goal_point(f);
    if ((unsigned short)(angle - (short)SLOT.goal_angle + 0x1000) < 0x2000) {
        angle = SLOT.goal_angle;
    } else {
        SLOT.goal_angle = angle;
    }
    fwd = ai_angle_to_pad_dir(angle);
    back = ai_angle_to_pad_dir(angle + 0x8000);
    dist = ai_calc_dist_to_goal_obj(f);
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
            f->buttons |= fwd;
        }
        if (dist + 10 < 0) {
            f->buttons |= back;
        }
        if (f->pos.y >= (float)arg) {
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

void ai_op51(FighterView *f)
{
    short arg;
    int angle;
    unsigned short back;
    unsigned short fwd;

    arg = *(*(short **)&g_ai_pc)++;
    angle = ai_calc_goal_angle(f);
    if ((unsigned short)(angle - (short)SLOT.goal_angle + 0x1000) < 0x2000) {
        angle = SLOT.goal_angle;
    } else {
        SLOT.goal_angle = angle;
    }
    fwd = ai_angle_to_pad_dir(angle);
    back = ai_angle_to_pad_dir(angle + 0x8000);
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
            SLOT.f2a = 1;
        } else {
            SLOT.timer1c = -arg;
            SLOT.f2a = 0;
        }
        SLOT.phase++;
    case 1:
        g_ai_run_flag = 0;
        if (SLOT.f2a) {
            f->buttons |= fwd;
        } else {
            f->buttons |= back;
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

void ai_op5(FighterView *f)
{
    int angle;
    unsigned short dir;

    angle = ai_calc_goal_angle(f);
    if ((unsigned short)(angle - (short)SLOT.goal_angle + 0x1000) < 0x2000) {
        angle = SLOT.goal_angle;
    } else {
        SLOT.goal_angle = angle;
    }
    dir = ai_angle_to_pad_dir(angle + (int)((float)*(*(short **)&g_ai_pc)++ * 65536.0f / 360.0f));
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
        f->buttons |= dir;
        SLOT.phase++;
        break;
    case 3:
        g_ai_run_flag = 0;
        SLOT.phase++;
        break;
    case 4:
        g_ai_run_flag = 0;
        f->buttons |= dir;
        SLOT.phase++;
    case 5:
        g_ai_run_flag = 1;
        ai_clear_op_state();
        SLOT.pc = (unsigned short *)(*(short **)&g_ai_pc);
        break;
    }
}

void ai_op4(FighterView *f)
{
    int angle;
    short arg;
    unsigned short back;
    unsigned short fwd;
    short dist;

    angle = ai_calc_goal_angle(f);
    if ((unsigned short)(angle - (short)SLOT.goal_angle + 0x1000) < 0x2000) {
        angle = SLOT.goal_angle;
    } else {
        SLOT.goal_angle = angle;
    }
    fwd = ai_angle_to_pad_dir(angle);
    back = ai_angle_to_pad_dir(angle + 0x8000);
    arg = *(*(short **)&g_ai_pc)++;
    dist = ai_calc_dist_to_goal_obj(f);
    if (((FighterView *)SLOT.goal_obj)->visible == 0) {
        FighterView *t = (FighterView *)SLOT.goal_obj;

        if (t->active == 0 || t->kind != 5 || t->f30d != 0) {
            goto done;
        }
    }
    switch (SLOT.phase) {
    case 0:
        g_ai_run_flag = 0;
        if (f->state_id == 31 || (float)ai_calc_gap_to_target(f) > 300.0f) {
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
            f->buttons |= fwd;
        }
        if (arg > dist + 20) {
            f->buttons |= back;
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
            f->buttons |= fwd;
            return;
        }
        if (arg > dist + 20) {
            if (0U) {
                f->buttons = dist;
            }
            f->buttons |= back;
            return;
        }
        if (arg < dist - 10) {
            f->buttons |= fwd;
        }
        if (arg > dist + 10) {
            f->buttons |= back;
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

int ai_calc_reverse_heading_angle(FighterView *f)
{
    float x, z;
    int a;

    x = -f->heading.x;
    z = -f->heading.z;
    if (x == 0.0f) {
        x = 9.99999997e-07f;
    }
    a = math_atan_angle16(-z / x);
    if (x < 0.0f) {
        a += 0x8000;
    }
    a += 0x4000;
    return (unsigned short)a;
}

void ai_op86(FighterView *f)
{
    unsigned short dir;

    dir = ai_angle_to_pad_dir(ai_calc_reverse_heading_angle(f));
    switch (SLOT.phase) {
    case 0:
        g_ai_run_flag = 0;
        SLOT.timer1c = 2;
        SLOT.phase++;
    case 1:
        g_ai_run_flag = 0;
        f->buttons |= dir;
        if (--SLOT.timer1c == 0) {
            f->buttons |= 0x600;
            SLOT.phase++;
        }
        break;
    case 2:
        g_ai_run_flag = 0;
        f->buttons |= 0x600;
        SLOT.phase++;
        break;
    case 3:
        g_ai_run_flag = 1;
        ai_clear_op_state();
        SLOT.pc = (unsigned short *)(*(short **)&g_ai_pc);
        break;
    }
}

void ai_op3(FighterView *f)
{
    short arg;
    int angle;
    unsigned short fwd;
    unsigned short back;

    arg = *(*(short **)&g_ai_pc)++;
    angle = ai_calc_angle_to_goal_point(f);
    fwd = ai_angle_to_pad_dir(angle);
    back = ai_angle_to_pad_dir(angle + 0x8000);
    switch (SLOT.phase) {
    case 0:
        g_ai_run_flag = 0;
        if (arg == 0) {
            arg = 1;
        }
        if (arg > 0) {
            SLOT.timer1c = arg;
            SLOT.f2a = 1;
        } else {
            SLOT.timer1c = -arg;
            SLOT.f2a = 0;
        }
        SLOT.phase++;
    case 1:
        g_ai_run_flag = 0;
        f->buttons |= 4;
        if (SLOT.f2a) {
            f->buttons |= fwd;
        } else {
            f->buttons |= back;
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

void ai_op2(FighterView *f)
{
    unsigned short arg;

    arg = *(*(short **)&g_ai_pc)++;
    switch (SLOT.phase) {
    case 0:
        g_ai_run_flag = 0;
        if (f->locked) {
            break;
        }
        SLOT.phase++;
    case 1:
        g_ai_run_flag = 0;
        f->buttons |= (unsigned short)arg;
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

void ai_op83(FighterView *f)
{
    unsigned short dir;
    short arg;

    dir = ai_angle_to_pad_dir(ai_calc_goal_angle(f));
    arg = *(*(short **)&g_ai_pc)++;
    switch (SLOT.phase) {
    case 0:
        g_ai_run_flag = 0;
        if (f->locked) {
            break;
        }
        SLOT.phase++;
    case 1:
        g_ai_run_flag = 0;
        f->buttons |= (unsigned int)(unsigned short)arg;
        SLOT.phase++;
        break;
    case 2:
        g_ai_run_flag = 0;
        f->buttons |= (unsigned short)dir | (unsigned short)arg;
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

void ai_op42_wait_until_idle(FighterView *f)
{
    if (f->state_id == 0) {
        SLOT.pc = (unsigned short *)(*(short **)&g_ai_pc);
        ai_clear_op_state();
        g_ai_run_flag = 1;
    } else {
        g_ai_run_flag = 0;
    }
}

void ai_op80_wait_until_actionable(FighterView *f)
{
    if (f->state_id == 0 || f->state_id == 2 || f->state_id == 31) {
        g_ai_slots[g_ai_cur_slot].pc = (unsigned short *)(*(short **)&g_ai_pc);
        ai_clear_op_state();
        g_ai_run_flag = 1;
    } else {
        g_ai_run_flag = 0;
    }
}

void ai_op46_wait_until_free(FighterView *f)
{
    if (f->state_id == 0 || f->state_id == 2 || f->state_id == 31 || f->state_id == 5) {
        g_ai_slots[g_ai_cur_slot].pc = (unsigned short *)(*(short **)&g_ai_pc);
        ai_clear_op_state();
        g_ai_run_flag = 1;
    } else {
        g_ai_run_flag = 0;
    }
}

void ai_op82(FighterView *f)
{
    if (f->f7206 > f->f7234) {
        g_ai_slots[g_ai_cur_slot].pc = (unsigned short *)(*(short **)&g_ai_pc);
        ai_clear_op_state();
        g_ai_run_flag = 1;
    } else {
        g_ai_run_flag = 0;
    }
}

void ai_op81_wait_while_target_busy(FighterView *f)
{
    if (f->target->state_id != 27 && f->target->state_id != 24 && f->target->state_id != 15 &&
        f->target->state_id != 16) {
        g_ai_slots[g_ai_cur_slot].pc = (unsigned short *)(*(short **)&g_ai_pc);
        ai_clear_op_state();
        g_ai_run_flag = 1;
    } else {
        g_ai_run_flag = 0;
    }
}

void ai_op43(FighterView *f)
{
    AiSlot *slot = &g_ai_slots[g_ai_cur_slot];
    if ((short)(f->pos.y - ((FighterView *)slot->goal_obj)->pos.y) > 0 || f->vel.y < 1.0f) {
        slot->pc = (unsigned short *)(*(short **)&g_ai_pc);
        ai_clear_op_state();
        g_ai_run_flag = 1;
    } else {
        g_ai_run_flag = 0;
    }
}

void ai_op87(FighterView *f)
{
    if (f->target->f71bc != 2) {
        g_ai_slots[g_ai_cur_slot].pc = (unsigned short *)(*(short **)&g_ai_pc);
        ai_clear_op_state();
        g_ai_run_flag = 1;
    } else {
        g_ai_run_flag = 0;
    }
}

void ai_op60(void)
{
    short cnt;

    cnt = *(*(short **)&g_ai_pc)++;
    switch (g_ai_slots[g_ai_cur_slot].phase) {
    case 0:
        g_ai_run_flag = 0;
        g_ai_slots[g_ai_cur_slot].timer1a = cnt;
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

void ai_op47(FighterView *f)
{
    short target_dist;
    short dist;
    int ang;
    unsigned short pad_back;
    unsigned short pad_fwd;
    int n;

    target_dist = *(*(short **)&g_ai_pc)++;
    dist = ai_calc_dist_to_goal_obj(f);
    switch (g_ai_slots[g_ai_cur_slot].phase) {
    case 0:
        g_ai_run_flag = 0;
        g_ai_slots[g_ai_cur_slot].f2a = (unsigned int)(math_rand_float() * 255.0f) % 2;
        g_ai_slots[g_ai_cur_slot].phase++;
    case 1:
        g_ai_run_flag = 0;
        ang = ai_calc_goal_angle(f);
        if (g_ai_slots[g_ai_cur_slot].f2a) {
            n = ang + 0x4000;
            ai_angle_to_pad_dir(n);
            n = ang + 0x5555;
            pad_back = ai_angle_to_pad_dir(n);
            n = ang + 0x2aaa;
        } else {
            if (0U) {
            }
            n = ang + 0xc000;
            ai_angle_to_pad_dir(n);
            n = ang + 0xaaaa;
            pad_back = ai_angle_to_pad_dir(n);
            n = ang + 0xd555;
        }
        pad_fwd = ai_angle_to_pad_dir(n);
        if (target_dist < dist - 10) {
            f->buttons |= pad_fwd;
            return;
        }
        if (target_dist > dist + 10) {
            f->buttons |= pad_back;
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

void ai_op48(FighterView *f)
{
    short opcode;
    short dist;
    int angle;
    unsigned short dir1;
    unsigned short dir2;

    opcode = *(*(short **)&g_ai_pc)++;
    dist = ai_calc_dist_to_goal_obj(f);
    switch (g_ai_slots[g_ai_cur_slot].phase) {
    case 0:
        g_ai_run_flag = 0;
        g_ai_slots[g_ai_cur_slot].phase++;
    case 1:
        g_ai_run_flag = 0;
        angle = ai_calc_goal_angle(f);
        g_ai_slots[g_ai_cur_slot].f2a = (short)((unsigned int)g_frame_counter % 80) / 20;
        switch (g_ai_slots[g_ai_cur_slot].f2a) {
        case 0:
            dir1 = ai_angle_to_pad_dir(angle);
            dir2 = ai_angle_to_pad_dir(angle + 0x8000);
            break;
        case 1:
            dir1 = ai_angle_to_pad_dir(angle + 0x4000);
            dir2 = ai_angle_to_pad_dir(angle + 0xc000);
            break;
        case 2:
            dir1 = ai_angle_to_pad_dir(angle);
            dir2 = ai_angle_to_pad_dir(angle + 0x8000);
            break;
        case 3:
            dir1 = ai_angle_to_pad_dir(angle - 0x4000);
            dir2 = ai_angle_to_pad_dir(angle + 0x4000);
            break;
        }
        if (opcode < dist - 10) {
            f->buttons |= dir1;
            return;
        }
        if (opcode > dist + 10) {
            f->buttons |= dir2;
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

void ai_op49(FighterView *f)
{
    short opcode;
    short dist;
    int angle;
    unsigned short dir1;
    unsigned short dir2;

    opcode = *(*(short **)&g_ai_pc)++;
    dist = ai_calc_dist_to_goal_obj(f);
    switch (g_ai_slots[g_ai_cur_slot].phase) {
    case 0:
        g_ai_run_flag = 0;
        g_ai_slots[g_ai_cur_slot].f2a = (unsigned int)(math_rand_float() * 255.0f) % 2;
        g_ai_slots[g_ai_cur_slot].timer1c = 1;
        if (f->state_id == 31) {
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
        angle = ai_calc_goal_angle(f);
        if (g_ai_slots[g_ai_cur_slot].f2a) {
            dir1 = ai_angle_to_pad_dir(angle + 0x6000);
            dir2 = ai_angle_to_pad_dir(angle + 0x2000);
        } else {
            dir1 = ai_angle_to_pad_dir(angle + 0xa000);
            dir2 = ai_angle_to_pad_dir(angle + 0xe000);
        }
        if (opcode < dist - 10) {
            f->buttons |= dir2;
        }
        if (opcode > dist + 10) {
            f->buttons |= dir1;
        }
        g_ai_slots[g_ai_cur_slot].phase++;
        break;
    case 3:
        g_ai_run_flag = 0;
        g_ai_slots[g_ai_cur_slot].phase++;
        break;
    case 4:
        g_ai_run_flag = 0;
        angle = ai_calc_goal_angle(f);
        if (g_ai_slots[g_ai_cur_slot].f2a) {
            dir1 = ai_angle_to_pad_dir(angle + 0x6000);
            dir2 = ai_angle_to_pad_dir(angle + 0x2000);
        } else {
            dir1 = ai_angle_to_pad_dir(angle + 0xa000);
            dir2 = ai_angle_to_pad_dir(angle + 0xe000);
        }
        if (opcode < dist - 10) {
            f->buttons |= dir2;
            return;
        }
        if (opcode > dist + 10) {
            f->buttons |= dir1;
            return;
        }
        dir2 = ai_angle_to_pad_dir(angle);
        f->buttons |= dir2;
        g_ai_slots[g_ai_cur_slot].phase++;
        break;
    case 5:
        g_ai_run_flag = 1;
        ai_clear_op_state();
        g_ai_slots[g_ai_cur_slot].pc = (unsigned short *)(*(short **)&g_ai_pc);
        break;
    }
}

void ai_op50(FighterView *f)
{
    short opcode;
    short dist;
    int angle;
    unsigned short dir1;
    unsigned short dir2;

    opcode = *(*(short **)&g_ai_pc)++;
    dist = ai_calc_dist_to_goal_obj(f);
    switch (g_ai_slots[g_ai_cur_slot].phase) {
    case 0:
        g_ai_run_flag = 0;
        g_ai_slots[g_ai_cur_slot].timer1c = 1;
        if (f->state_id == 31) {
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
        angle = ai_calc_goal_angle(f);
        g_ai_slots[g_ai_cur_slot].f2a = (short)((unsigned int)g_frame_counter % 80) / 20;
        switch (g_ai_slots[g_ai_cur_slot].f2a) {
        case 0:
            dir1 = ai_angle_to_pad_dir(angle);
            dir2 = ai_angle_to_pad_dir(angle + 0x8000);
            break;
        case 1:
            dir1 = ai_angle_to_pad_dir(angle + 0x2000);
            dir2 = ai_angle_to_pad_dir(angle + 0xa000);
            break;
        case 2:
            dir1 = ai_angle_to_pad_dir(angle);
            dir2 = ai_angle_to_pad_dir(angle + 0x8000);
            break;
        case 3:
            dir1 = ai_angle_to_pad_dir(angle - 0x2000);
            dir2 = ai_angle_to_pad_dir(angle + 0x6000);
            break;
        }
        if (opcode < dist - 10) {
            f->buttons |= dir1;
        }
        if (opcode > dist + 10) {
            f->buttons |= dir2;
        }
        g_ai_slots[g_ai_cur_slot].phase++;
        break;
    case 3:
        g_ai_run_flag = 0;
        g_ai_slots[g_ai_cur_slot].phase++;
        break;
    case 4:
        g_ai_run_flag = 0;
        angle = ai_calc_goal_angle(f);
        g_ai_slots[g_ai_cur_slot].f2a = (short)((unsigned int)g_frame_counter % 80) / 20;
        switch (g_ai_slots[g_ai_cur_slot].f2a) {
        case 0:
            dir1 = ai_angle_to_pad_dir(angle);
            dir2 = ai_angle_to_pad_dir(angle + 0x8000);
            break;
        case 1:
            dir1 = ai_angle_to_pad_dir(angle + 0x2000);
            dir2 = ai_angle_to_pad_dir(angle + 0xa000);
            break;
        case 2:
            dir1 = ai_angle_to_pad_dir(angle);
            dir2 = ai_angle_to_pad_dir(angle + 0x8000);
            break;
        case 3:
            dir1 = ai_angle_to_pad_dir(angle - 0x2000);
            dir2 = ai_angle_to_pad_dir(angle + 0x6000);
            break;
        }
        if (opcode < dist - 10) {
            f->buttons |= dir1;
            return;
        }
        if (opcode > dist + 10) {
            f->buttons |= dir2;
            return;
        }
        dir2 = ai_angle_to_pad_dir(angle);
        f->buttons |= dir2;
        g_ai_slots[g_ai_cur_slot].phase++;
        break;
    case 5:
        g_ai_run_flag = 1;
        ai_clear_op_state();
        g_ai_slots[g_ai_cur_slot].pc = (unsigned short *)(*(short **)&g_ai_pc);
        break;
    }
}

void ai_op56(FighterView *f)
{
    short opcode;
    int angle;
    unsigned short dir1;
    unsigned short dir2;
    int n;

    opcode = *(*(short **)&g_ai_pc)++;
    switch (g_ai_slots[g_ai_cur_slot].phase) {
    case 0:
        g_ai_run_flag = 0;
        g_ai_slots[g_ai_cur_slot].f2a = (unsigned int)(math_rand_float() * 255.0f) % 2;
        g_ai_slots[g_ai_cur_slot].timer1c = 1;
        if (f->state_id == 31) {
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
        angle = ai_calc_goal_angle(f);
        n = angle + 0x4000;
        dir1 = ai_angle_to_pad_dir(n);
        n = angle + 0xc000;
        dir2 = ai_angle_to_pad_dir(n);
        if (g_ai_slots[g_ai_cur_slot].f2a) {
            f->buttons |= dir1;
        } else {
            f->buttons |= dir2;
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
        angle = ai_calc_goal_angle(f);
        n = angle + 0x4000;
        dir1 = ai_angle_to_pad_dir(n);
        n = angle + 0xc000;
        dir2 = ai_angle_to_pad_dir(n);
        if (--g_ai_slots[g_ai_cur_slot].timer1c == 0) {
            g_ai_slots[g_ai_cur_slot].phase++;
        }
        if (g_ai_slots[g_ai_cur_slot].f2a) {
            f->buttons |= dir1;
        } else {
            f->buttons |= dir2;
        }
        break;
    case 5:
        g_ai_run_flag = 1;
        ai_clear_op_state();
        g_ai_slots[g_ai_cur_slot].pc = (unsigned short *)(*(short **)&g_ai_pc);
        break;
    }
}

void ai_op54(FighterView *f)
{
    int ang;
    unsigned short pad_fwd;
    unsigned short pad_back;
    short target_dist;
    short dist;

    ang = ai_calc_angle_to_goal_point(f);
    if ((unsigned short)(ang - g_ai_slots[g_ai_cur_slot].goal_angle + 0x1000) < 0x2000) {
        ang = g_ai_slots[g_ai_cur_slot].goal_angle;
    } else {
        g_ai_slots[g_ai_cur_slot].goal_angle = ang;
    }
    (void)&pad_fwd;
    pad_fwd = ai_angle_to_pad_dir(ang);
    pad_back = ai_angle_to_pad_dir(ang + 0x8000);
    target_dist = *(*(short **)&g_ai_pc)++;
    dist = ai_calc_dist_to_goal_point(f);
    switch (g_ai_slots[g_ai_cur_slot].phase) {
    case 0:
        g_ai_run_flag = 0;
        g_ai_slots[g_ai_cur_slot].phase++;
    case 1:
        g_ai_run_flag = 0;
        if (target_dist < dist - 20) {
            f->buttons |= pad_fwd;
            return;
        }
        if (target_dist > dist + 20) {
            f->buttons |= pad_back;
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
