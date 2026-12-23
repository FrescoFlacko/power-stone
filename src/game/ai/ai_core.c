/* @unit 0c04bfd0-0c04e94c -macsave=1 -extra=a=400 */
/* CPU opponent core: per-fighter AI slots, sensing helpers, the prioritised decision pass (ai_think) and the AI script runner. */
#define OWN_g_ai_slots
#include "game/globals.h"

typedef struct FighterView FighterView;
struct FighterView {
    signed char active; /* 0x0000 */
    char p0001;
    signed char cls; /* 0x0002 */
    signed char id; /* 0x0003 */
    signed char kind; /* 0x0004 */
    char p0005[0x18 - 5];
    FighterView *next; /* 0x0018 */
    FighterView *target; /* 0x001C */
    Vec3 pos; /* 0x0020 */
    int rot_x;
    int yaw; /* 0x0030 */
    char p0034[0x100 - 0x34];
    struct {
        signed char v;
    } f100; /* 0x0100 */
    char p0101[0x294 - 0x101];
    FighterView *hits[5]; /* 0x0294 */
    signed char hit_count; /* 0x02A8 */
    char p02a9[0x2B8 - 0x2A9];
    signed char geo_kind[8]; /* 0x02B8 */
    void *geo[6]; /* 0x02C0 */
    signed char geo_count; /* 0x02D8 */
    char p02d9[3];
    int buttons; /* 0x02DC */
    int prev_buttons; /* 0x02E0 */
    int pressed; /* 0x02E4 */
    int released; /* 0x02E8 */
    char p02ec[0x30D - 0x2EC];
    signed char state; /* 0x030D */
    char p030e[0x71BA - 0x30E];
    signed char move; /* 0x71BA */
    char p71bb[0x71C8 - 0x71BB];
    FighterView *linked; /* 0x71C8 */
    char p71cc[0x71F3 - 0x71CC];
    signed char f71f3; /* 0x71F3 */
    char p71f4[0x7236 - 0x71F4];
    signed char f7236; /* 0x7236 */
    char p7237[0x72D0 - 0x7237];
};
typedef struct {
    unsigned char phase; /* 0x000 */
    unsigned char f1, f2, f3;
    unsigned char mode; /* 0x004 */
    unsigned short level; /* 0x006 */
    unsigned short mask; /* 0x008 */
    unsigned short *pc; /* 0x00C */
    unsigned short f10;
    unsigned short f12;
    unsigned short timer; /* 0x014 */
    unsigned short f16;
    unsigned short f18;
    unsigned short f1a;
    char p1c[0x24 - 0x1C];
    signed char f24;
    signed char f25;
    short f26; /* 0x026 */
    unsigned short f28; /* 0x028 */
    short f2a;
    unsigned short f2c; /* 0x02C */
    char p2e[2];
    FighterView *f30; /* 0x030 */
    char p34[4];
    short f38; /* 0x038 */
    short f3a;
    short f3c;
    short f3e;
    short f40; /* 0x040 */
    unsigned short f42;
    unsigned short f44;
    unsigned short f46;
    unsigned short f48;
    unsigned short f4a;
    char p4c[0x50 - 0x4C];
    Vec3 saved_pos; /* 0x050 */
    unsigned short f5c; /* 0x05C */
    char p5e[2];
    Vec3 goal_pos; /* 0x060 */
    FighterView *goal_obj; /* 0x06C */
    unsigned short sp; /* 0x070 */
    Vec3 pos_stack[20]; /* 0x074 */
    FighterView *obj_stack[20]; /* 0x164 */
    unsigned short *pc_stack[20]; /* 0x1B4 */
    unsigned short level_stack[20]; /* 0x204 */
    unsigned short mask_stack[20]; /* 0x22C */
} AiSlotView;
extern AiSlotView g_ai_slots[2];
typedef union {
    unsigned char v[1];
    unsigned char c;
} AiCur;
extern signed char g8_c3f3[2];
extern struct {
    unsigned short v[8];
} k_ai_think_chance_a;
extern struct {
    unsigned short v[8];
} k_ai_think_chance_b;
extern void (*g_tab_ai_ops[])(FighterView *f);
extern float math_signed_sqrt(float x);
extern int math_atan_angle16(float x);
extern float math_rand_float(void);
extern signed char hit_find_contact_direction(Fighter *);
extern signed char pl_is_in_air_hit_reaction(FighterView *f);
extern float hit_get_volume_top(char, void *);
extern int sprintf(char *buf, const char *fmt, ...);
extern void dbg_print_at(char *text, float x, float y, int color, float sx, float sy);
int ai_calc_angle_to_target(FighterView *f);
unsigned short ai_calc_gap_to_target(FighterView *f);
unsigned short ai_calc_dist_to_saved_pos(FighterView *f);
void ai_draw_debug_info(FighterView *f);
void ai_run_script(FighterView *f);
FighterView *ai_get_linked_obj_if_kind2(FighterView *f);
FighterView *ai_get_linked_obj_if_kind6(FighterView *f);
FighterView *ai_find_contact_obj_kind7(FighterView *f);
FighterView *ai_find_contact_obj_kind8_16(FighterView *f);
FighterView *ai_find_contact_obj_kind12(FighterView *f);
FighterView *ai_find_incoming_threat(FighterView *f);
int ai_get_blocking_contact_side(FighterView *p);
void ai_push_state(void);
void ai_nop(void);
void ai_clear_op_state(void);
void ai_select_script(FighterView *f, unsigned char a, unsigned char b);
void ai_think(FighterView *f);
void ai_script_branch(void);
void ai_op_end_frame(FighterView *f);

#define SLOT g_ai_slots[g_ai_cur_slot]
#define ABS g_ai_slots[g_ai_cur_slot]
/* ai_think only: cur is its local pointer to the slot index */
#define CUR g_ai_slots[cur->c]
#define DBG(y) dbg_print_at(g_dbg_text_buf, 144.0f + g_ai_cur_slot * 240.0f, y, 7, 8.0f, 8.0f)
#define SHOW(fmt, v, y)              \
    sprintf(g_dbg_text_buf, fmt, v); \
    DBG(y)

int ai_calc_angle_to_target(FighterView *f)
{
    float dx, dz;
    int angle;

    dx = f->target->pos.x - f->pos.x;
    dz = f->target->pos.z - f->pos.z;
    if (dx == 0.0f) {
        dx = 0.000001f;
    }
    angle = math_atan_angle16(-dz / dx);
    if (dx < 0.0f) {
        angle += 0x8000;
    }
    angle += 0x5000;
    angle -= f->yaw;
    angle += 0x1000;
    return (unsigned short)angle;
}

unsigned short ai_calc_gap_to_target(FighterView *f)
{
    FighterView *t = f->target;
    float dx, dz, x, z, tx, tz;
    int dist;

    x = f->pos.x;
    z = f->pos.z;
    tx = t->pos.x;
    tz = t->pos.z;
    dx = x - tx;
    dz = z - tz;
    dist = (int)math_signed_sqrt(dx * dx + dz * dz);
    if (t->cls == 0) {
        dist -= g_tab_char_radius[t->kind];
    }
    return dist;
}

unsigned short ai_calc_dist_to_saved_pos(FighterView *f)
{
    float dx, dz, x, z, tx, tz;
    int dist;

    x = f->pos.x;
    z = f->pos.z;
    tx = SLOT.saved_pos.x;
    tz = SLOT.saved_pos.z;
    dx = x - tx;
    dz = z - tz;
    dist = (int)math_signed_sqrt(dx * dx + dz * dz);
    return dist;
}

void ai_set_command_pair(signed char v)
{
    g8_c3f1[0] = v;
    g8_c3f1[1] = v;
}

int ai_get_matched_command(void)
{
    if (g8_c3f3[0] == g8_c3f3[1]) {
        return g8_c3f3[0];
    }
    return 0;
}

void ai_init_slots(void)
{
    for (g_ai_cur_slot = 0; g_ai_cur_slot < 2; g_ai_cur_slot++) {
        g_ai_slots[g_ai_cur_slot].pc = 0;
        g_ai_slots[g_ai_cur_slot].f10 = 0;
        g_ai_slots[g_ai_cur_slot].timer = 600;
        g_ai_slots[g_ai_cur_slot].sp = 0;
        g_ai_slots[g_ai_cur_slot].f16 = 0;
        g_ai_slots[g_ai_cur_slot].phase = 0;
        g_ai_slots[g_ai_cur_slot].f1 = 0;
        g_ai_slots[g_ai_cur_slot].f2 = 0;
        g_ai_slots[g_ai_cur_slot].f3 = 0;
        g_ai_slots[g_ai_cur_slot].f24 = 0;
        g_ai_slots[g_ai_cur_slot].f25 = 0;
        g_ai_slots[g_ai_cur_slot].mode = 0;
        g_ai_slots[g_ai_cur_slot].f38 = 0;
        g_ai_slots[g_ai_cur_slot].level = 1;
        g_ai_slots[g_ai_cur_slot].mask = 1;
    }
    g_ai_slots[0].goal_obj = (FighterView *)&g_players[1];
    g_ai_slots[1].goal_obj = (FighterView *)&g_players[0];
}

void ai_draw_debug_info(FighterView *f)
{
    f->prev_buttons = f->buttons;
    f->buttons = 0;
    g_ai_cur_slot = f->id;
    g_ai_script_group = f->kind;
    ai_think(f);
    ai_run_script(f);
    f->pressed = ~f->prev_buttons & f->buttons;
    f->released = ~f->buttons & f->prev_buttons;
    if (g_ai_debug_info_on[0]) {
        SLOT.f28 = f->target->f100.v;
        SHOW(k_fmt_kyori_d, ai_calc_gap_to_target(f), 64.0f);
        SHOW(k_fmt_timer_d, SLOT.timer, 72.0f);
        SHOW(k_fmt_lever_x, f->buttons, 80.0f);
        SHOW(k_fmt_mode_x, SLOT.mode, 88.0f);
        SHOW(k_fmt_hitdt_x, SLOT.f28, 96.0f);
        SHOW(k_fmt_mask_x, SLOT.mask, 112.0f);
        SHOW(k_fmt_intlv_x, SLOT.level, 120.0f);
        SHOW(k_fmt_table_x, SLOT.f2c, 128.0f);
        SHOW(k_fmt_targetx, SLOT.goal_obj, 136.0f);
        SHOW(k_fmt_pos_x_d_a, (short)f->pos.x, 152.0f);
        SHOW(k_fmt_pos_y_d_a, (short)f->pos.y, 160.0f);
        SHOW(k_fmt_pos_z_d_a, (short)f->pos.z, 168.0f);
        SHOW(k_fmt_tbl_d, SLOT.f2c, 184.0f);
        SHOW(k_fmt_ret_d, SLOT.sp, 200.0f);
        SHOW(k_fmt_pos_x_d_b, (short)SLOT.goal_pos.x, 216.0f);
        SHOW(k_fmt_pos_y_d_b, (short)SLOT.goal_pos.y, 224.0f);
        SHOW(k_fmt_pos_z_d_b, (short)SLOT.goal_pos.z, 232.0f);
        SHOW(k_fmt_tar_x_d, (short)SLOT.goal_obj->pos.x, 248.0f);
        SHOW(k_fmt_tar_y_d, (short)SLOT.goal_obj->pos.y, 256.0f);
        SHOW(k_fmt_tar_z_d, (short)SLOT.goal_obj->pos.z, 264.0f);
        SLOT.mode;
        SHOW(k_fmt_set_w_x, f->linked, 280.0f);
        SHOW(k_fmt_nando_d, g_game_state.cpu[0], 288.0f);
        SHOW(k_fmt_nando_d, g_game_state.cpu[1], 296.0f);
        SHOW(k_fmt_enp_x_d, (short)f->target->pos.x, 312.0f);
        SHOW(k_fmt_enp_y_d, (short)f->target->pos.y, 320.0f);
        SHOW(k_fmt_enp_z_d, (short)f->target->pos.z, 328.0f);
        SHOW(k_fmt_mv_ok_d, g_game_state.f24, 344.0f);
    }
}

void ai_run_script(FighterView *f)
{
    g_ai_pc = SLOT.pc;
    g_ai_run_flag = 1;
    while (g_ai_run_flag) {
        if (*g_ai_pc != 0xFFFF) {
        } else {
            break;
        }
        g_ai_pc = SLOT.pc;
        if (*g_ai_pc == 0xFFFF) {
            break;
        }
        g_tab_ai_ops[*g_ai_pc++](f);
    }
}

FighterView *ai_get_linked_obj_if_kind2(FighterView *f)
{
    if (f->linked) {
        if (f->linked->cls == 2) {
            return f->linked;
        }
    }
    return 0;
}

FighterView *ai_get_linked_obj_if_kind6(FighterView *f)
{
    if (f->linked) {
        if (f->linked->cls == 3) {
            if (f->linked->kind == 6) {
                return f->linked;
            }
        }
    }
    return 0;
}

FighterView *ai_find_contact_obj_kind7(FighterView *f)
{
    signed char i;

    for (i = 0; i < f->hit_count; i++) {
        if (f->hits[i]) {
            if (f->hits[i]->cls == 2) {
                if (f->hits[i]->kind == 7) {
                    return f->hits[i];
                }
            }
        }
    }
    return 0;
}

FighterView *ai_find_contact_obj_kind8_16(FighterView *f)
{
    signed char i;
    signed char k;

    for (i = 0; i < f->hit_count; i++) {
        if (f->hits[i]) {
            if (f->hits[i]->cls == 2) {
                if ((k = f->hits[i]->kind) == 8 || k == 16) {
                    return f->hits[i];
                }
            }
        }
    }
    return 0;
}

FighterView *ai_find_contact_obj_kind12(FighterView *f)
{
    signed char i;

    for (i = 0; i < f->hit_count; i++) {
        if (f->hits[i]) {
            if (f->hits[i]->cls == 2) {
                if (f->hits[i]->kind == 12) {
                    return f->hits[i];
                }
            }
        }
    }
    return 0;
}

FighterView *ai_find_incoming_threat(FighterView *f)
{
    FighterView *o, *next;
    int id;
    int k;

    o = (FighterView *)g_obj_class_head[2];
    id = g_ai_cur_slot;
    for (; o; o = next) {
        next = o->next;
        if (o->active && o->id != id) {
            k = o->kind;
            if (k == 1 || k == 18) {
                k = o->state;
                if (k == 6 || k == 7 || k == 8 || k == 9 || k == 10 || k == 11 || k == 12) {
                    return o;
                }
            }
        }
    }
    for (o = (FighterView *)g_obj_class_head[3]; o; o = next) {
        next = o->next;
        if (o->active && o->id != id && o->kind == 6) {
            k = o->state;
            if (k == 13 || k == 14 || k == 15) {
                return o;
            }
        }
    }
    return 0;
}

int ai_get_blocking_contact_side(FighterView *p)
{
    int d;

    d = hit_find_contact_direction((Fighter *)p);
    if (d == 2) {
        return 0;
    }
    if (d == 3) {
        return 0;
    }
    if (d == 4 && p->pos.z < p->target->pos.z) {
        return 0;
    }
    if (d == 6 && p->pos.z > p->target->pos.z) {
        return 0;
    }
    if (d == 5 && p->pos.x < p->target->pos.x) {
        return 0;
    }
    if (d == 7 && p->pos.x > p->target->pos.x) {
        return 0;
    }
    return d;
}

void ai_push_state(void)
{
    ABS.pc_stack[ABS.sp] = ABS.pc;
    ABS.obj_stack[ABS.sp] = ABS.goal_obj;
    ABS.pos_stack[ABS.sp].x = ABS.goal_pos.x;
    ABS.pos_stack[ABS.sp].y = ABS.goal_pos.y;
    ABS.pos_stack[ABS.sp].z = ABS.goal_pos.z;
    ABS.mask_stack[ABS.sp] = ABS.mask;
    ABS.level_stack[ABS.sp] = ABS.level;
    ABS.sp++;
}

void ai_nop(void)
{
}

void ai_clear_op_state(void)
{
    ABS.phase = 0;
    ABS.f1 = 0;
    ABS.f2 = 0;
    ABS.f3 = 0;
}

void ai_select_script(FighterView *f, unsigned char a, unsigned char b)
{
    unsigned char ***t;
    unsigned short ***u;
    unsigned short **q;
    unsigned char *s;
    unsigned char **r;
    unsigned char n, i, j, k;

    if (!f->f71f3) {
        if (!f->target->f71f3) {
            t = k_ai_script_picks_normal[g_ai_script_group];
        } else {
            t = k_ai_script_picks_vs_powered[g_ai_script_group];
        }
    } else {
        t = k_ai_script_picks_when_powered[g_ai_script_group];
    }
    r = t[a];
    s = r[b];
    n = *s++;
    for (i = 0; i < n; i++) {
        if (s[i] > g_game_state.cpu[0]) {
            s += n;
            break;
        }
    }
    for (j = 0; j < i; j++) {
        k = *s++;
        s += k;
    }
    n = *s++;
    k = s[(short)((unsigned int)(math_rand_float() * 255.0f) % n)];
    SLOT.f2c = k;
    if (!f->f71f3) {
        if (!f->target->f71f3) {
            u = k_ai_scripts_normal[g_ai_script_group];
        } else {
            u = k_ai_scripts_vs_powered[g_ai_script_group];
        }
    } else {
        u = k_ai_scripts_when_powered[g_ai_script_group];
    }
    q = u[a];
    SLOT.pc = q[k];
}

void ai_think(FighterView *f)
{
    float k;
    register AiCur *cur = (AiCur *)&g_ai_cur_slot;

    {
        signed char v;
        v = g_game_state.f24;
        if (CUR.f4a != v) {
            CUR.f4a = v;
            CUR.timer = 600;
            CUR.f38 = 0;
            CUR.mask = 1;
        }
    }
    if (CUR.f44 != f->f71f3) {
        CUR.f44 = f->f71f3;
        CUR.timer = 600;
        CUR.f38 = 0;
        CUR.mask = 1;
    }
    if (CUR.f46 != f->target->f71f3) {
        CUR.f46 = f->target->f71f3;
        CUR.timer = 600;
        CUR.f38 = 0;
        CUR.mask = 1;
    }
    if (CUR.f48 != f->move) {
        CUR.f48 = f->move;
        if (f->move == 27) {
            CUR.timer = 600;
            CUR.f38 = 0;
            CUR.mask = 1;
        }
    }
    if (--CUR.timer == 0) {
        CUR.timer = 600;
        CUR.f38 = 0;
        CUR.mask = 1;
    }
    if (ai_calc_dist_to_saved_pos(f) < 5) {
        int m;

        m = f->move;
        if (m == 2 || m == 31) {
            CUR.f5c++;
        } else {
            CUR.f5c = 0;
        }
    } else {
        CUR.f5c = 0;
    }
    CUR.saved_pos.x = f->pos.x;
    CUR.saved_pos.z = f->pos.z;
    if ((CUR.mask & 4096) && CUR.level < 4096) {
        if (f->move == 34 || f->move == 26 || f->move == 36 || f->move == 39) {
            ai_push_state();
            CUR.f38 = 1;
            CUR.level = 4096;
            CUR.mode = 48;
            ai_nop();
            ai_clear_op_state();
            ai_select_script(f, 13, 0);
            return;
        }
        if (ai_get_blocking_contact_side(f)) {
            if (!CUR.f3e) {
                CUR.f3e = 1;
                ai_push_state();
                CUR.f38 = 1;
                CUR.level = 4096;
                CUR.mode = 128;
                ai_nop();
                ai_clear_op_state();
                ai_select_script(f, 8, 0);
                return;
            }
        } else {
            CUR.f3e = 0;
        }
    }
    k = 255.0f;
    if ((CUR.mask & 2048) && CUR.level < 2048) {
        if (pl_is_in_air_hit_reaction(f)) {
            if (!CUR.f3a) {
                if ((unsigned int)(math_rand_float() * k) % 100 <
                    k_ai_think_chance_a.v[g_ai_difficulty_level[0]]) {
                    ai_push_state();
                    CUR.f38 = 1;
                    CUR.level = 2048;
                    CUR.mode = 16;
                    ai_nop();
                    ai_clear_op_state();
                    ai_select_script(f, 11, 0);
                    return;
                }
            }
            CUR.f3a = 1;
        } else {
            CUR.f3a = 0;
        }
        if (f->move == 29) {
            if (!CUR.f3c) {
                if ((unsigned int)(math_rand_float() * k) % 100 <
                    k_ai_think_chance_b.v[g_ai_difficulty_level[0]]) {
                    ai_push_state();
                    CUR.f38 = 1;
                    CUR.level = 2048;
                    CUR.mode = 16;
                    ai_nop();
                    ai_clear_op_state();
                    ai_select_script(f, 11, 0);
                    return;
                }
            }
            CUR.f3c = 1;
        } else {
            CUR.f3c = 0;
        }
    }
    if ((CUR.mask & 1024) && CUR.level < 1024) {
        if (f->move == 0 || f->move == 2 || f->move == 31 || f->move == 5) {
            unsigned short i;
            FighterView *t;
            FighterView *o;

            for (i = 0; i < f->geo_count; i++) {
                if (hit_get_volume_top(f->geo_kind[i], f->geo[i]) > f->pos.y + 60.0f &&
                    hit_get_volume_top(f->geo_kind[i], f->geo[i]) < f->pos.y + 440.0f) {
                    ai_push_state();
                    CUR.f38 = 1;
                    CUR.level = 1024;
                    CUR.mode = 0;
                    ai_nop();
                    ai_clear_op_state();
                    ai_select_script(f, 10, 0);
                    return;
                }
            }
            if ((t = ai_find_contact_obj_kind8_16(f)) != 0 && f->pos.y <= t->pos.y) {
                ai_push_state();
                CUR.f38 = 1;
                CUR.level = 1024;
                CUR.mode = 0;
                ai_nop();
                ai_clear_op_state();
                ai_select_script(f, 10, 0);
                return;
            }
            if ((o = ai_find_contact_obj_kind12(f)) != 0 && f->pos.y <= o->pos.y &&
                (ai_calc_gap_to_target(f) > 300 ||
                 f->target->pos.y - f->pos.y + 100.0f >= 200.0f)) {
                ai_push_state();
                CUR.f38 = 1;
                CUR.level = 1024;
                CUR.mode = 1;
                CUR.goal_obj = o;
                CUR.goal_pos.x = o->pos.x;
                CUR.goal_pos.y = o->pos.y;
                CUR.goal_pos.z = o->pos.z;
                ai_clear_op_state();
                ai_select_script(f, 10, 1);
                return;
            }
        }
    }
    if ((CUR.mask & 512) && CUR.level < 512) {
        if (f->move == 15 || f->move == 16) {
            ai_push_state();
            CUR.f38 = 1;
            CUR.level = 512;
            CUR.mode = 144;
            ai_nop();
            ai_clear_op_state();
            ai_select_script(f, 12, 0);
            return;
        }
        if (f->move == 13) {
            ai_push_state();
            CUR.f38 = 1;
            CUR.level = 512;
            CUR.mode = 145;
            ai_nop();
            ai_clear_op_state();
            ai_select_script(f, 12, 1);
            return;
        }
    }
    if ((CUR.mask & 256) && CUR.level < 256) {
        if (ai_find_incoming_threat(f)) {
            ai_push_state();
            CUR.f38 = 1;
            CUR.level = 256;
            CUR.mode = 144;
            ai_nop();
            ai_clear_op_state();
            ai_select_script(f, 9, 0);
            return;
        }
    }
    if ((CUR.mask & 128) && CUR.level < 128) {
        if (f->target->move == 36 || f->target->move == 34) {
            ai_push_state();
            CUR.f38 = 1;
            CUR.level = 128;
            CUR.mode = 112;
            ai_nop();
            ai_clear_op_state();
            ai_select_script(f, 7, 0);
            return;
        }
    }
    if ((CUR.mask & 64) && CUR.level < 64) {
        if (CUR.f5c > 60 && (f->move == 2 || f->move == 31)) {
            ai_push_state();
            CUR.f5c = 0;
            CUR.f38 = 1;
            CUR.level = 64;
            CUR.mode = 96;
            ai_nop();
            ai_clear_op_state();
            ai_select_script(f, 6, 0);
            return;
        }
    }
    if ((CUR.mask & 32) && CUR.level < 32) {
        if (f->target->move == 15) {
            ai_push_state();
            CUR.f38 = 1;
            CUR.level = 32;
            CUR.mode = 64;
            ai_nop();
            ai_clear_op_state();
            ai_select_script(f, 14, 0);
            return;
        }
    }
    if ((CUR.mask & 16) && CUR.level < 16) {
        if (CUR.f42 != f->target->f100.v) {
            CUR.f42 = f->target->f100.v;
            if (f->target->f100.v) {
                if ((unsigned int)(math_rand_float() * k) % 100 < 100) {
                    ai_push_state();
                    CUR.f38 = 1;
                    CUR.level = 16;
                    CUR.mode = 80;
                    ai_nop();
                    ai_clear_op_state();
                    {
                        FighterView *t;
                        signed char *tab;

                        tab = k_ai_scripts_by_target_kind[(t = f->target)->kind];
                        cur->c;
                        if (0U) {
                            t = 0;
                        }
                        ai_select_script(f, 5, tab[(unsigned char)t->f100.v]);
                    }
                    return;
                }
            }
        }
    }
    if ((CUR.mask & 8) && CUR.level < 8) {
        if (ai_calc_gap_to_target(f) < 300 &&
            (unsigned short)(f->target->pos.y - f->pos.y + 100.0f) < 200 &&
            ai_calc_angle_to_target(f) < 0x2000 && f->target->move != 15) {
            ai_push_state();
            CUR.f38 = 1;
            CUR.level = 8;
            CUR.mode = 64;
            ai_nop();
            ai_clear_op_state();
            ai_select_script(f, 4, 0);
            return;
        }
    }
    if ((CUR.mask & 4) && CUR.level < 4) {
        if (ai_calc_gap_to_target(f) < 300 &&
            (unsigned short)(f->target->pos.y - f->pos.y + 100.0f) < 200) {
            if (f->target->move != 15) {
                if (!CUR.f40) {
                    CUR.f40 = 1;
                    ai_push_state();
                    CUR.f38 = 1;
                    CUR.level = 4;
                    CUR.mode = 65;
                    ai_nop();
                    ai_clear_op_state();
                    ai_select_script(f, 4, 1);
                    return;
                }
            } else {
                CUR.f40 = 0;
            }
        } else {
            CUR.f40 = 0;
        }
    }
    if ((CUR.mask & 2) && CUR.level < 2) {
        FighterView *o;

        o = ai_get_linked_obj_if_kind6(f);
        if (CUR.f30 != o) {
            CUR.f30 = o;
            if (o) {
                ai_push_state();
                CUR.f38 = 1;
                CUR.level = 2;
                CUR.mode = 49;
                CUR.f26 = o->kind;
                ai_nop();
                ai_clear_op_state();
                ai_select_script(f, 3, 1);
                return;
            }
        }
    }
    if ((CUR.mask & 2) && CUR.level < 2) {
        FighterView *o;

        o = ai_get_linked_obj_if_kind2(f);
        if (o) {
            ai_push_state();
            CUR.f38 = 1;
            CUR.level = 2;
            CUR.mode = 48;
            CUR.f26 = o->kind;
            ai_nop();
            ai_clear_op_state();
            ai_select_script(f, 3, 0);
            return;
        }
    }
    if ((CUR.mask & 2) && CUR.level < 2) {
        FighterView *o;

        o = ai_find_contact_obj_kind7(f);
        if (o) {
            ai_push_state();
            CUR.f38 = 1;
            CUR.level = 2;
            CUR.mode = 50;
            CUR.f26 = o->kind;
            CUR.goal_obj = o;
            CUR.goal_pos.x = o->pos.x;
            CUR.goal_pos.y = o->pos.y;
            CUR.goal_pos.z = o->pos.z;
            ai_clear_op_state();
            ai_select_script(f, 3, 2);
            return;
        }
    }
    if (!CUR.f38) {
        CUR.f38 = 1;
        CUR.level = 1;
        CUR.mask = 0xFFFE;
        CUR.mode = 16;
        CUR.timer = 600;
        CUR.sp = 0;
        ai_clear_op_state();
        ai_select_script(f, 1, 0);
        if (f->f7236 == 0) {
            CUR.mask |= 2;
        } else {
            CUR.mask &= 0xFFFD;
        }
        CUR.f18 = 0;
    }
}

void ai_script_branch(void)
{
    unsigned short n, len;
    unsigned short op;

    n = SLOT.f16 + 1;
    while (n != SLOT.f16) {
        op = *g_ai_pc;
        if (op == 7) {
            n--;
        }
        if (op == 8) {
            n--;
            if (n != SLOT.f16) {
                n++;
            }
        }
        if (op == 32) {
            n++;
        }
        if (op == 33) {
            n++;
        }
        if (op == 29) {
            n++;
        }
        if (op == 30) {
            n++;
        }
        if (op == 31) {
            n++;
        }
        if (op == 59) {
            n++;
        }
        len = k_ai_branch_op_lengths[op];
        g_ai_pc += len;
    }
}

void ai_op_end_frame(FighterView *f)
{
    ABS.f38 = 0;
    ABS.level = 1;
    ABS.mask = 1;
    ai_clear_op_state();
    g_ai_run_flag = 0;
}

void ai_op9_goto_script(FighterView *f)
{
    unsigned short ***tbl;
    unsigned short **t;

    ABS.f2c = *g_ai_pc;
    if (!f->f71f3) {
        if (!f->target->f71f3) {
            tbl = k_ai_scripts_normal[g_ai_script_group];
        } else {
            tbl = k_ai_scripts_vs_powered[g_ai_script_group];
        }
    } else {
        tbl = k_ai_scripts_when_powered[g_ai_script_group];
    }
    t = *tbl;
    ABS.pc = t[*g_ai_pc++];
    g_ai_pc = ABS.pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op10_call_script(FighterView *f)
{
    unsigned short ***tbl;
    unsigned short **t;

    ABS.f2c = *g_ai_pc;
    if (!f->f71f3) {
        if (!f->target->f71f3) {
            tbl = k_ai_scripts_normal[g_ai_script_group];
        } else {
            tbl = k_ai_scripts_vs_powered[g_ai_script_group];
        }
    } else {
        tbl = k_ai_scripts_when_powered[g_ai_script_group];
    }
    t = *tbl;
    ABS.pc = t[*g_ai_pc++];
    ABS.pc_stack[ABS.sp] = g_ai_pc;
    ABS.obj_stack[ABS.sp] = ABS.goal_obj;
    ABS.pos_stack[ABS.sp].x = ABS.goal_pos.x;
    ABS.pos_stack[ABS.sp].y = ABS.goal_pos.y;
    ABS.pos_stack[ABS.sp].z = ABS.goal_pos.z;
    ABS.mask_stack[ABS.sp] = ABS.mask;
    ABS.level_stack[ABS.sp] = ABS.level;
    ABS.sp++;
    g_ai_pc = ABS.pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op11_return(void)
{
    if (SLOT.sp == 0) {
        return;
    }
    SLOT.sp--;
    SLOT.level = SLOT.level_stack[SLOT.sp];
    SLOT.mask = SLOT.mask_stack[SLOT.sp];
    SLOT.goal_pos.x = SLOT.pos_stack[SLOT.sp].x;
    SLOT.goal_pos.y = SLOT.pos_stack[SLOT.sp].y;
    SLOT.goal_pos.z = SLOT.pos_stack[SLOT.sp].z;
    SLOT.goal_obj = SLOT.obj_stack[SLOT.sp];
    g_ai_pc = SLOT.pc_stack[SLOT.sp];
    SLOT.pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op29_jump_if_reg_le(void)
{
    if (ABS.f26 <= *(short *)g_ai_pc++) {
        ai_script_branch();
    }
    ABS.pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op30_jump_if_reg_ge(void)
{
    if (ABS.f26 >= *(short *)g_ai_pc++) {
        ai_script_branch();
    }
    ABS.pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op31_jump_if_reg_ne(void)
{
    if (ABS.f26 != *(short *)g_ai_pc++) {
        ai_script_branch();
    }
    ABS.pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op59_jump_if_reg_eq(void)
{
    if (ABS.f26 == *(short *)g_ai_pc++) {
        ai_script_branch();
    }
    ABS.pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op32_jump_if_reg_zero(void)
{
    if (!ABS.f26) {
        ai_script_branch();
    }
    ABS.pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op33_jump_if_reg_nonzero(void)
{
    if (ABS.f26) {
        ai_script_branch();
    }
    ABS.pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op38_jump_if_flag24_clear(void)
{
    if (!ABS.f24) {
        ai_script_branch();
    }
    ABS.pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op39_jump_if_flag24_set(void)
{
    if (ABS.f24) {
        ai_script_branch();
    }
    ABS.pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op40_jump_if_flag25_clear(void)
{
    if (!ABS.f25) {
        ai_script_branch();
    }
    ABS.pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op41_jump_if_flag25_set(void)
{
    if (ABS.f25) {
        ai_script_branch();
    }
    ABS.pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op8_jump(void)
{
    if (0U) {
        g_ai_run_flag = 0;
    }
    ai_script_branch();
    ABS.pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op7_nop(void)
{
    ABS.pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op63_set_cmd_bits(void)
{
    ABS.mask |= *g_ai_pc++;
    ABS.pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op64_clear_cmd_bits(void)
{
    ABS.mask &= ~*g_ai_pc++;
    ABS.pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}
