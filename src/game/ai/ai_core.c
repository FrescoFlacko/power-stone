/* @unit 0c04bfd0-0c04e94c -macsave=1 -extra=a=400 */
/* CPU opponent core: per-fighter AI slots, sensing helpers, the prioritised decision pass (ai_think) and the AI script runner. */
#define OWN_g_ai_slots
#include "game/globals.h"
#include "../include/ps1_constants.h"

/* Why ai_think starts a script: the first index of the script tables (ai_select_script). */
#define AI_SITUATION_DEFAULT 1
#define AI_SITUATION_ITEM 3 /* variant 0 a stage object, 1 an item, 2 an object of kind 7 */
#define AI_SITUATION_NEAR 4 /* variant 0 the opponent is ahead, 1 only near */
#define AI_SITUATION_ATTACKED 5 /* variant by the attack record */
#define AI_SITUATION_STUCK 6
#define AI_SITUATION_TARGET_CLIMBS 7
#define AI_SITUATION_BLOCKED 8 /* by a wall */
#define AI_SITUATION_THREAT 9
#define AI_SITUATION_OBSTACLE 10 /* variant 1 an object of kind 12 */
#define AI_SITUATION_HIT 11 /* or thrown */
#define AI_SITUATION_DOWN 12 /* variant 1 stunned */
#define AI_SITUATION_CLIMB 13
#define AI_SITUATION_TARGET_DOWN 14

typedef struct FighterView FighterView;
struct FighterView {
    signed char active; /* 0x0000 */
    char p0001;
    signed char cls; /* 0x0002 */
    signed char slot; /* 0x0003 */
    signed char kind; /* 0x0004 character of a fighter, kind of an object */
    char p0005[0x18 - 5];
    FighterView *next; /* 0x0018 */
    FighterView *opponent; /* 0x001C */
    Vec3 pos; /* 0x0020 */
    int rot_x;
    int yaw; /* 0x0030 */
    char p0034[0x100 - 0x34];
    struct {
        signed char v;
    } record_id; /* 0x0100 */
    char p0101[0x294 - 0x101];
    FighterView *contacts[5]; /* 0x0294 */
    signed char ncontacts; /* 0x02A8 */
    char p02a9[0x2B8 - 0x2A9];
    signed char wall_shape[8]; /* 0x02B8 */
    void *geo[6]; /* 0x02C0 */
    signed char nwalls; /* 0x02D8 */
    char p02d9[3];
    int held; /* 0x02DC */
    int held_prev; /* 0x02E0 */
    int pressed; /* 0x02E4 */
    int released; /* 0x02E8 */
    char p02ec[0x30D - 0x2EC];
    signed char state; /* 0x030D */
    char p030e[0x71BA - 0x30E];
    signed char state_id; /* 0x71BA */
    char p71bb[0x71C8 - 0x71BB];
    FighterView *near_obj; /* 0x71C8 */
    char p71cc[0x71F3 - 0x71CC];
    signed char power_active; /* 0x71F3 */
    char p71f4[0x7236 - 0x71F4];
    signed char held_kind; /* 0x7236 */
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
    unsigned short branch_index;
    unsigned short f18;
    unsigned short timer1a;
    char p1c[0x24 - 0x1C];
    signed char f24;
    signed char f25;
    short reg; /* 0x026 */
    unsigned short opponent_hit; /* 0x028 */
    short f2a;
    unsigned short script_id; /* 0x02C */
    char p2e[2];
    FighterView *last_item; /* 0x030 */
    char p34[4];
    short script_running; /* 0x038 */
    short hit_roll_done;
    short thrown_roll_done;
    short blocked_latch;
    short near_latch; /* 0x040 */
    unsigned short last_opponent_attack;
    unsigned short own_form;
    unsigned short target_form;
    unsigned short own_state;
    unsigned short last_move_ok;
    char p4c[0x50 - 0x4C];
    Vec3 saved_pos; /* 0x050 */
    unsigned short idle_frames; /* 0x05C */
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
void ai_select_script(FighterView *f, unsigned char situation, unsigned char variant);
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

/* Angle of the opponent as the fighter sees it, plus 45 degrees: 0x2000 is straight ahead, 0 to 0x4000 the quarter in
   front. */
int ai_calc_angle_to_target(FighterView *fighter)
{
    float dx, dz;
    int angle;

    dx = fighter->opponent->pos.x - fighter->pos.x;
    dz = fighter->opponent->pos.z - fighter->pos.z;
    if (dx == 0.0f) {
        dx = 0.000001f;
    }
    angle = math_atan_angle16(-dz / dx);
    if (dx < 0.0f) {
        angle += ANGLE_180;
    }
    angle += 0x5000;
    angle -= fighter->yaw;
    angle += 0x1000;
    return (unsigned short)angle;
}

/* Distance on the ground to the opponent, less its body radius. */
unsigned short ai_calc_gap_to_target(FighterView *fighter)
{
    FighterView *target = fighter->opponent;
    float dx, dz, x, z, target_x, target_z;
    int dist;

    x = fighter->pos.x;
    z = fighter->pos.z;
    target_x = target->pos.x;
    target_z = target->pos.z;
    dx = x - target_x;
    dz = z - target_z;
    dist = (int)math_signed_sqrt(dx * dx + dz * dz);
    if (target->cls == OBJ_CLASS_FIGHTER) {
        dist -= g_tab_char_radius[target->kind];
    }
    return dist;
}

/* Distance on the ground to the saved position; ai_think uses it to see that the fighter is stuck. */
unsigned short ai_calc_dist_to_saved_pos(FighterView *fighter)
{
    float dx, dz, x, z, saved_x, saved_z;
    int dist;

    x = fighter->pos.x;
    z = fighter->pos.z;
    saved_x = SLOT.saved_pos.x;
    saved_z = SLOT.saved_pos.z;
    dx = x - saved_x;
    dz = z - saved_z;
    dist = (int)math_signed_sqrt(dx * dx + dz * dz);
    return dist;
}

/* Offers a command to both sides of a scripted pair (read back by ai_op65). */
void ai_set_command_pair(signed char value)
{
    g8_c3f1[0] = value;
    g8_c3f1[1] = value;
}

/* Returns the command both sides agreed on, 0 when they differ. */
int ai_get_matched_command(void)
{
    if (g8_c3f3[0] == g8_c3f3[1]) {
        return g8_c3f3[0];
    }
    return 0;
}

/* Resets both AI slots and their goals */
void ai_init_slots(void)
{
    for (g_ai_cur_slot = 0; g_ai_cur_slot < 2; g_ai_cur_slot++) {
        g_ai_slots[g_ai_cur_slot].pc = 0;
        g_ai_slots[g_ai_cur_slot].f10 = 0;
        g_ai_slots[g_ai_cur_slot].timer = AI_TIMER_START;
        g_ai_slots[g_ai_cur_slot].sp = 0;
        g_ai_slots[g_ai_cur_slot].branch_index = 0;
        g_ai_slots[g_ai_cur_slot].phase = 0;
        g_ai_slots[g_ai_cur_slot].f1 = 0;
        g_ai_slots[g_ai_cur_slot].f2 = 0;
        g_ai_slots[g_ai_cur_slot].f3 = 0;
        g_ai_slots[g_ai_cur_slot].f24 = 0;
        g_ai_slots[g_ai_cur_slot].f25 = 0;
        g_ai_slots[g_ai_cur_slot].mode = 0;
        g_ai_slots[g_ai_cur_slot].script_running = 0;
        g_ai_slots[g_ai_cur_slot].level = AI_INT_NONE;
        g_ai_slots[g_ai_cur_slot].mask = AI_INT_NONE;
    }
    g_ai_slots[0].goal_obj = (FighterView *)&g_players[1];
    g_ai_slots[1].goal_obj = (FighterView *)&g_players[0];
}

/* One AI frame of a fighter, in spite of the name: picks and runs a script with an empty pad, then derives the
   pressed and released buttons from what the script holds down. The rest prints the slot when the debug display is
   on (kyori = distance, nando = difficulty). */
void ai_draw_debug_info(FighterView *fighter)
{
    fighter->held_prev = fighter->held;
    fighter->held = 0;
    g_ai_cur_slot = fighter->slot;
    g_ai_script_group = fighter->kind;
    ai_think(fighter);
    ai_run_script(fighter);
    fighter->pressed = ~fighter->held_prev & fighter->held;
    fighter->released = ~fighter->held & fighter->held_prev;
    if (g_ai_debug_info_on[0]) {
        SLOT.opponent_hit = fighter->opponent->record_id.v;
        SHOW(k_fmt_kyori_d, ai_calc_gap_to_target(fighter), 64.0f);
        SHOW(k_fmt_timer_d, SLOT.timer, 72.0f);
        SHOW(k_fmt_lever_x, fighter->held, 80.0f);
        SHOW(k_fmt_mode_x, SLOT.mode, 88.0f);
        SHOW(k_fmt_hitdt_x, SLOT.opponent_hit, 96.0f);
        SHOW(k_fmt_mask_x, SLOT.mask, 112.0f);
        SHOW(k_fmt_intlv_x, SLOT.level, 120.0f);
        SHOW(k_fmt_table_x, SLOT.script_id, 128.0f);
        SHOW(k_fmt_targetx, SLOT.goal_obj, 136.0f);
        SHOW(k_fmt_pos_x_d_a, (short)fighter->pos.x, 152.0f);
        SHOW(k_fmt_pos_y_d_a, (short)fighter->pos.y, 160.0f);
        SHOW(k_fmt_pos_z_d_a, (short)fighter->pos.z, 168.0f);
        SHOW(k_fmt_tbl_d, SLOT.script_id, 184.0f);
        SHOW(k_fmt_ret_d, SLOT.sp, 200.0f);
        SHOW(k_fmt_pos_x_d_b, (short)SLOT.goal_pos.x, 216.0f);
        SHOW(k_fmt_pos_y_d_b, (short)SLOT.goal_pos.y, 224.0f);
        SHOW(k_fmt_pos_z_d_b, (short)SLOT.goal_pos.z, 232.0f);
        SHOW(k_fmt_tar_x_d, (short)SLOT.goal_obj->pos.x, 248.0f);
        SHOW(k_fmt_tar_y_d, (short)SLOT.goal_obj->pos.y, 256.0f);
        SHOW(k_fmt_tar_z_d, (short)SLOT.goal_obj->pos.z, 264.0f);
        SLOT.mode;
        SHOW(k_fmt_set_w_x, fighter->near_obj, 280.0f);
        SHOW(k_fmt_nando_d, g_game_state.cpu[0], 288.0f);
        SHOW(k_fmt_nando_d, g_game_state.cpu[1], 296.0f);
        SHOW(k_fmt_enp_x_d, (short)fighter->opponent->pos.x, 312.0f);
        SHOW(k_fmt_enp_y_d, (short)fighter->opponent->pos.y, 320.0f);
        SHOW(k_fmt_enp_z_d, (short)fighter->opponent->pos.z, 328.0f);
        SHOW(k_fmt_mv_ok_d, g_game_state.move_ok, 344.0f);
    }
}

/* Runs script ops until one of them ends the frame. An op that must go on next frame leaves pc alone, so it starts
   again with its phase counter where it was. 0xFFFF pauses the script. */
void ai_run_script(FighterView *fighter)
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
        g_tab_ai_ops[*g_ai_pc++](fighter);
    }
}

/* Returns the object in reach when it is a stage object (class 2). */
FighterView *ai_get_linked_obj_if_kind2(FighterView *fighter)
{
    if (fighter->near_obj) {
        if (fighter->near_obj->cls == OBJ_CLASS_STAGE) {
            return fighter->near_obj;
        }
    }
    return 0;
}

/* Returns the linked class 3 object if its kind is 6 */
FighterView *ai_get_linked_obj_if_kind6(FighterView *fighter)
{
    if (fighter->near_obj) {
        if (fighter->near_obj->cls == OBJ_CLASS_SHOT) {
            if (fighter->near_obj->kind == OBJ_KIND_ITEM) {
                return fighter->near_obj;
            }
        }
    }
    return 0;
}

/* Finds a touched class 2 object of kind 7 */
FighterView *ai_find_contact_obj_kind7(FighterView *fighter)
{
    signed char i;

    for (i = 0; i < fighter->ncontacts; i++) {
        if (fighter->contacts[i]) {
            if (fighter->contacts[i]->cls == OBJ_CLASS_STAGE) {
                if (fighter->contacts[i]->kind == 7) {
                    return fighter->contacts[i];
                }
            }
        }
    }
    return 0;
}

/* Finds a touched class 2 object of kind 8 or 16 */
FighterView *ai_find_contact_obj_kind8_16(FighterView *fighter)
{
    signed char i;
    signed char k;

    for (i = 0; i < fighter->ncontacts; i++) {
        if (fighter->contacts[i]) {
            if (fighter->contacts[i]->cls == OBJ_CLASS_STAGE) {
                if ((k = fighter->contacts[i]->kind) == 8 || k == 16) {
                    return fighter->contacts[i];
                }
            }
        }
    }
    return 0;
}

/* Finds a touched class 2 object of kind 12 */
FighterView *ai_find_contact_obj_kind12(FighterView *fighter)
{
    signed char i;

    for (i = 0; i < fighter->ncontacts; i++) {
        if (fighter->contacts[i]) {
            if (fighter->contacts[i]->cls == OBJ_CLASS_STAGE) {
                if (fighter->contacts[i]->kind == 12) {
                    return fighter->contacts[i];
                }
            }
        }
    }
    return 0;
}

/* Looks for an object that was thrown by the other side: a carried object in one of its flight modes, or an item
   that is in use or exploding. */
FighterView *ai_find_incoming_threat(FighterView *fighter)
{
    FighterView *obj, *next;
    int id;
    int k;

    obj = (FighterView *)g_obj_class_head[OBJ_CLASS_STAGE];
    id = g_ai_cur_slot;
    for (; obj; obj = next) {
        next = obj->next;
        if (obj->active && obj->slot != id) {
            k = obj->kind;
            if (k == 1 || k == 18) {
                k = obj->state;
                if (k == 6 || k == 7 || k == 8 || k == 9 || k == 10 || k == 11 || k == 12) {
                    return obj;
                }
            }
        }
    }
    for (obj = (FighterView *)g_obj_class_head[OBJ_CLASS_SHOT]; obj; obj = next) {
        next = obj->next;
        if (obj->active && obj->slot != id && obj->kind == OBJ_KIND_ITEM) {
            k = obj->state;
            if (k == 13 || k == 14 || k == 15) {
                return obj;
            }
        }
    }
    return 0;
}

/* Returns the contact side that blocks the way to the opponent */
int ai_get_blocking_contact_side(FighterView *fighter)
{
    int side;

    side = hit_find_contact_direction((Fighter *)fighter);
    if (side == 2) {
        return 0;
    }
    if (side == 3) {
        return 0;
    }
    if (side == 4 && fighter->pos.z < fighter->opponent->pos.z) {
        return 0;
    }
    if (side == 6 && fighter->pos.z > fighter->opponent->pos.z) {
        return 0;
    }
    if (side == 5 && fighter->pos.x < fighter->opponent->pos.x) {
        return 0;
    }
    if (side == 7 && fighter->pos.x > fighter->opponent->pos.x) {
        return 0;
    }
    return side;
}

/* Saves script position, goal, mask and level before an interrupt; ai_op11_return takes them back. */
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

/* Left empty; ai_think calls it before some interrupts. */
void ai_nop(void)
{
}

/* Resets the step counters for the next op. */
void ai_clear_op_state(void)
{
    ABS.phase = 0;
    ABS.f1 = 0;
    ABS.f2 = 0;
    ABS.f3 = 0;
}

/* Picks a random script for a situation. The tables depend on which of the two fighters is in the power form.
   A row holds the CPU level limits, then one list of script numbers per limit. */
void ai_select_script(FighterView *fighter, unsigned char situation, unsigned char variant)
{
    unsigned char ***pick_tables;
    unsigned short ***script_tables;
    unsigned short **scripts;
    unsigned char *row;
    unsigned char **variants;
    unsigned char count, i, j, k;

    if (!fighter->power_active) {
        if (!fighter->opponent->power_active) {
            pick_tables = k_ai_script_picks_normal[g_ai_script_group];
        } else {
            pick_tables = k_ai_script_picks_vs_powered[g_ai_script_group];
        }
    } else {
        pick_tables = k_ai_script_picks_when_powered[g_ai_script_group];
    }
    variants = pick_tables[situation];
    row = variants[variant];
    count = *row++;
    for (i = 0; i < count; i++) {
        if (row[i] > g_game_state.cpu[0]) {
            row += count;
            break;
        }
    }
    for (j = 0; j < i; j++) {
        k = *row++;
        row += k;
    }
    count = *row++;
    k = row[(short)((unsigned int)(math_rand_float() * RAND_SPAN) % count)];
    SLOT.script_id = k;
    if (!fighter->power_active) {
        if (!fighter->opponent->power_active) {
            script_tables = k_ai_scripts_normal[g_ai_script_group];
        } else {
            script_tables = k_ai_scripts_vs_powered[g_ai_script_group];
        }
    } else {
        script_tables = k_ai_scripts_when_powered[g_ai_script_group];
    }
    scripts = script_tables[situation];
    SLOT.pc = scripts[k];
}

/* Looks for a reason to interrupt the running AI script, the most urgent first (AI_INT_*).
   An interrupt needs its bit in CUR.mask and a higher level than the running one. It saves the current
   script, notes the new level and mode, and picks a script for the situation. When nothing runs
   (script_running is 0), the default script starts. A change of the round phase (move_ok) or form, a hit, or
   AI_TIMER_START frames clear script_running and so restart the choice. */
void ai_think(FighterView *fighter)
{
    float rand_scale;
    register AiCur *cur = (AiCur *)&g_ai_cur_slot;

    {
        signed char move_ok;
        move_ok = g_game_state.move_ok;
        if (CUR.last_move_ok != move_ok) {
            CUR.last_move_ok = move_ok;
            CUR.timer = AI_TIMER_START;
            CUR.script_running = 0;
            CUR.mask = AI_INT_NONE;
        }
    }
    if (CUR.own_form != fighter->power_active) {
        CUR.own_form = fighter->power_active;
        CUR.timer = AI_TIMER_START;
        CUR.script_running = 0;
        CUR.mask = AI_INT_NONE;
    }
    if (CUR.target_form != fighter->opponent->power_active) {
        CUR.target_form = fighter->opponent->power_active;
        CUR.timer = AI_TIMER_START;
        CUR.script_running = 0;
        CUR.mask = AI_INT_NONE;
    }
    if (CUR.own_state != fighter->state_id) {
        CUR.own_state = fighter->state_id;
        if (fighter->state_id == PL_STATE_HIT) {
            CUR.timer = AI_TIMER_START;
            CUR.script_running = 0;
            CUR.mask = AI_INT_NONE;
        }
    }
    if (--CUR.timer == 0) {
        CUR.timer = AI_TIMER_START;
        CUR.script_running = 0;
        CUR.mask = AI_INT_NONE;
    }
    if (ai_calc_dist_to_saved_pos(fighter) < 5) {
        int state;

        state = fighter->state_id;
        if (state == PL_STATE_WALK || state == PL_STATE_RUN) {
            CUR.idle_frames++;
        } else {
            CUR.idle_frames = 0;
        }
    } else {
        CUR.idle_frames = 0;
    }
    CUR.saved_pos.x = fighter->pos.x;
    CUR.saved_pos.z = fighter->pos.z;
    if ((CUR.mask & AI_INT_CLIMB) && CUR.level < AI_INT_CLIMB) {
        if (fighter->state_id == PL_STATE_CLIMB || fighter->state_id == PL_STATE_CLIMB_FRONT ||
            fighter->state_id == PL_STATE_HANG || fighter->state_id == PL_STATE_HANG_BAR) {
            ai_push_state();
            CUR.script_running = 1;
            CUR.level = AI_INT_CLIMB;
            CUR.mode = 48;
            ai_nop();
            ai_clear_op_state();
            ai_select_script(fighter, AI_SITUATION_CLIMB, 0);
            return;
        }
        if (ai_get_blocking_contact_side(fighter)) {
            if (!CUR.blocked_latch) {
                CUR.blocked_latch = 1;
                ai_push_state();
                CUR.script_running = 1;
                CUR.level = AI_INT_CLIMB;
                CUR.mode = 128;
                ai_nop();
                ai_clear_op_state();
                ai_select_script(fighter, AI_SITUATION_BLOCKED, 0);
                return;
            }
        } else {
            CUR.blocked_latch = 0;
        }
    }
    rand_scale = 255.0f;
    if ((CUR.mask & AI_INT_HIT) && CUR.level < AI_INT_HIT) {
        if (pl_is_in_air_hit_reaction(fighter)) {
            if (!CUR.hit_roll_done) {
                if ((unsigned int)(math_rand_float() * rand_scale) % 100 <
                    k_ai_think_chance_a.v[g_ai_difficulty_level[0]]) {
                    ai_push_state();
                    CUR.script_running = 1;
                    CUR.level = AI_INT_HIT;
                    CUR.mode = 16;
                    ai_nop();
                    ai_clear_op_state();
                    ai_select_script(fighter, AI_SITUATION_HIT, 0);
                    return;
                }
            }
            CUR.hit_roll_done = 1;
        } else {
            CUR.hit_roll_done = 0;
        }
        if (fighter->state_id == PL_STATE_THROWN) {
            if (!CUR.thrown_roll_done) {
                if ((unsigned int)(math_rand_float() * rand_scale) % 100 <
                    k_ai_think_chance_b.v[g_ai_difficulty_level[0]]) {
                    ai_push_state();
                    CUR.script_running = 1;
                    CUR.level = AI_INT_HIT;
                    CUR.mode = 16;
                    ai_nop();
                    ai_clear_op_state();
                    ai_select_script(fighter, AI_SITUATION_HIT, 0);
                    return;
                }
            }
            CUR.thrown_roll_done = 1;
        } else {
            CUR.thrown_roll_done = 0;
        }
    }
    if ((CUR.mask & AI_INT_OBSTACLE) && CUR.level < AI_INT_OBSTACLE) {
        if (fighter->state_id == PL_STATE_IDLE || fighter->state_id == PL_STATE_WALK ||
            fighter->state_id == PL_STATE_RUN || fighter->state_id == PL_STATE_JUMP) {
            unsigned short i;
            FighterView *contact;
            FighterView *obj;

            for (i = 0; i < fighter->nwalls; i++) {
                if (hit_get_volume_top(fighter->wall_shape[i], fighter->geo[i]) >
                        fighter->pos.y + 60.0f &&
                    hit_get_volume_top(fighter->wall_shape[i], fighter->geo[i]) <
                        fighter->pos.y + 440.0f) {
                    ai_push_state();
                    CUR.script_running = 1;
                    CUR.level = AI_INT_OBSTACLE;
                    CUR.mode = 0;
                    ai_nop();
                    ai_clear_op_state();
                    ai_select_script(fighter, AI_SITUATION_OBSTACLE, 0);
                    return;
                }
            }
            if ((contact = ai_find_contact_obj_kind8_16(fighter)) != 0 &&
                fighter->pos.y <= contact->pos.y) {
                ai_push_state();
                CUR.script_running = 1;
                CUR.level = AI_INT_OBSTACLE;
                CUR.mode = 0;
                ai_nop();
                ai_clear_op_state();
                ai_select_script(fighter, AI_SITUATION_OBSTACLE, 0);
                return;
            }
            if ((obj = ai_find_contact_obj_kind12(fighter)) != 0 && fighter->pos.y <= obj->pos.y &&
                (ai_calc_gap_to_target(fighter) > 300 ||
                 fighter->opponent->pos.y - fighter->pos.y + 100.0f >= 200.0f)) {
                ai_push_state();
                CUR.script_running = 1;
                CUR.level = AI_INT_OBSTACLE;
                CUR.mode = 1;
                CUR.goal_obj = obj;
                CUR.goal_pos.x = obj->pos.x;
                CUR.goal_pos.y = obj->pos.y;
                CUR.goal_pos.z = obj->pos.z;
                ai_clear_op_state();
                ai_select_script(fighter, AI_SITUATION_OBSTACLE, 1);
                return;
            }
        }
    }
    if ((CUR.mask & AI_INT_DOWN) && CUR.level < AI_INT_DOWN) {
        if (fighter->state_id == PL_STATE_DOWN || fighter->state_id == PL_STATE_GET_UP) {
            ai_push_state();
            CUR.script_running = 1;
            CUR.level = AI_INT_DOWN;
            CUR.mode = 144;
            ai_nop();
            ai_clear_op_state();
            ai_select_script(fighter, AI_SITUATION_DOWN, 0);
            return;
        }
        if (fighter->state_id == PL_STATE_STUN) {
            ai_push_state();
            CUR.script_running = 1;
            CUR.level = AI_INT_DOWN;
            CUR.mode = 145;
            ai_nop();
            ai_clear_op_state();
            ai_select_script(fighter, AI_SITUATION_DOWN, 1);
            return;
        }
    }
    if ((CUR.mask & AI_INT_THREAT) && CUR.level < AI_INT_THREAT) {
        if (ai_find_incoming_threat(fighter)) {
            ai_push_state();
            CUR.script_running = 1;
            CUR.level = AI_INT_THREAT;
            CUR.mode = 144;
            ai_nop();
            ai_clear_op_state();
            ai_select_script(fighter, AI_SITUATION_THREAT, 0);
            return;
        }
    }
    if ((CUR.mask & AI_INT_TARGET_CLIMBS) && CUR.level < AI_INT_TARGET_CLIMBS) {
        if (fighter->opponent->state_id == PL_STATE_HANG ||
            fighter->opponent->state_id == PL_STATE_CLIMB) {
            ai_push_state();
            CUR.script_running = 1;
            CUR.level = AI_INT_TARGET_CLIMBS;
            CUR.mode = 112;
            ai_nop();
            ai_clear_op_state();
            ai_select_script(fighter, AI_SITUATION_TARGET_CLIMBS, 0);
            return;
        }
    }
    if ((CUR.mask & AI_INT_STUCK) && CUR.level < AI_INT_STUCK) {
        if (CUR.idle_frames > 60 &&
            (fighter->state_id == PL_STATE_WALK || fighter->state_id == PL_STATE_RUN)) {
            ai_push_state();
            CUR.idle_frames = 0;
            CUR.script_running = 1;
            CUR.level = AI_INT_STUCK;
            CUR.mode = 96;
            ai_nop();
            ai_clear_op_state();
            ai_select_script(fighter, AI_SITUATION_STUCK, 0);
            return;
        }
    }
    if ((CUR.mask & AI_INT_TARGET_DOWN) && CUR.level < AI_INT_TARGET_DOWN) {
        if (fighter->opponent->state_id == PL_STATE_DOWN) {
            ai_push_state();
            CUR.script_running = 1;
            CUR.level = AI_INT_TARGET_DOWN;
            CUR.mode = 64;
            ai_nop();
            ai_clear_op_state();
            ai_select_script(fighter, AI_SITUATION_TARGET_DOWN, 0);
            return;
        }
    }
    if ((CUR.mask & AI_INT_ATTACKED) && CUR.level < AI_INT_ATTACKED) {
        if (CUR.last_opponent_attack != fighter->opponent->record_id.v) {
            CUR.last_opponent_attack = fighter->opponent->record_id.v;
            if (fighter->opponent->record_id.v) {
                if ((unsigned int)(math_rand_float() * rand_scale) % 100 < 100) {
                    ai_push_state();
                    CUR.script_running = 1;
                    CUR.level = AI_INT_ATTACKED;
                    CUR.mode = 80;
                    ai_nop();
                    ai_clear_op_state();
                    {
                        FighterView *target;
                        signed char *tab;

                        tab = k_ai_scripts_by_target_kind[(target = fighter->opponent)->kind];
                        cur->c;
                        if (0U) { /* no effect: steers SHC's registers */
                            target = 0;
                        }
                        ai_select_script(fighter, AI_SITUATION_ATTACKED,
                                         tab[(unsigned char)target->record_id.v]);
                    }
                    return;
                }
            }
        }
    }
    if ((CUR.mask & AI_INT_NEAR_AHEAD) && CUR.level < AI_INT_NEAR_AHEAD) {
        if (ai_calc_gap_to_target(fighter) < 300 &&
            (unsigned short)(fighter->opponent->pos.y - fighter->pos.y + 100.0f) < 200 &&
            ai_calc_angle_to_target(fighter) < ANGLE_45 &&
            fighter->opponent->state_id != PL_STATE_DOWN) {
            ai_push_state();
            CUR.script_running = 1;
            CUR.level = AI_INT_NEAR_AHEAD;
            CUR.mode = 64;
            ai_nop();
            ai_clear_op_state();
            ai_select_script(fighter, AI_SITUATION_NEAR, 0);
            return;
        }
    }
    if ((CUR.mask & AI_INT_NEAR) && CUR.level < AI_INT_NEAR) {
        if (ai_calc_gap_to_target(fighter) < 300 &&
            (unsigned short)(fighter->opponent->pos.y - fighter->pos.y + 100.0f) < 200) {
            if (fighter->opponent->state_id != PL_STATE_DOWN) {
                if (!CUR.near_latch) {
                    CUR.near_latch = 1;
                    ai_push_state();
                    CUR.script_running = 1;
                    CUR.level = AI_INT_NEAR;
                    CUR.mode = 65;
                    ai_nop();
                    ai_clear_op_state();
                    ai_select_script(fighter, AI_SITUATION_NEAR, 1);
                    return;
                }
            } else {
                CUR.near_latch = 0;
            }
        } else {
            CUR.near_latch = 0;
        }
    }
    if ((CUR.mask & AI_INT_ITEM) && CUR.level < AI_INT_ITEM) {
        FighterView *obj;

        obj = ai_get_linked_obj_if_kind6(fighter);
        if (CUR.last_item != obj) {
            CUR.last_item = obj;
            if (obj) {
                ai_push_state();
                CUR.script_running = 1;
                CUR.level = AI_INT_ITEM;
                CUR.mode = 49;
                CUR.reg = obj->kind;
                ai_nop();
                ai_clear_op_state();
                ai_select_script(fighter, AI_SITUATION_ITEM, 1);
                return;
            }
        }
    }
    if ((CUR.mask & AI_INT_ITEM) && CUR.level < AI_INT_ITEM) {
        FighterView *obj;

        obj = ai_get_linked_obj_if_kind2(fighter);
        if (obj) {
            ai_push_state();
            CUR.script_running = 1;
            CUR.level = AI_INT_ITEM;
            CUR.mode = 48;
            CUR.reg = obj->kind;
            ai_nop();
            ai_clear_op_state();
            ai_select_script(fighter, AI_SITUATION_ITEM, 0);
            return;
        }
    }
    if ((CUR.mask & AI_INT_ITEM) && CUR.level < AI_INT_ITEM) {
        FighterView *obj;

        obj = ai_find_contact_obj_kind7(fighter);
        if (obj) {
            ai_push_state();
            CUR.script_running = 1;
            CUR.level = AI_INT_ITEM;
            CUR.mode = 50;
            CUR.reg = obj->kind;
            CUR.goal_obj = obj;
            CUR.goal_pos.x = obj->pos.x;
            CUR.goal_pos.y = obj->pos.y;
            CUR.goal_pos.z = obj->pos.z;
            ai_clear_op_state();
            ai_select_script(fighter, AI_SITUATION_ITEM, 2);
            return;
        }
    }
    if (!CUR.script_running) {
        CUR.script_running = 1;
        CUR.level = AI_INT_NONE;
        CUR.mask = 0xFFFE;
        CUR.mode = 16;
        CUR.timer = AI_TIMER_START;
        CUR.sp = 0;
        ai_clear_op_state();
        ai_select_script(fighter, AI_SITUATION_DEFAULT, 0);
        if (fighter->held_kind == 0) {
            CUR.mask |= AI_INT_ITEM;
        } else {
            CUR.mask &= 0xFFFD; /* clears AI_INT_ITEM */
        }
        CUR.f18 = 0;
    }
}

/* Skips forward to the matching jump target. Scripts have no addresses: op 7 is the target and op 8 the else, and
   the jumps in between are counted so that nested blocks are passed over. */
void ai_script_branch(void)
{
    unsigned short index, len;
    unsigned short opcode;

    index = SLOT.branch_index + 1;
    while (index != SLOT.branch_index) {
        opcode = *g_ai_pc;
        if (opcode == 7) {
            index--;
        }
        if (opcode == 8) {
            index--;
            if (index != SLOT.branch_index) {
                index++;
            }
        }
        if (opcode == 32) {
            index++;
        }
        if (opcode == 33) {
            index++;
        }
        if (opcode == 29) {
            index++;
        }
        if (opcode == 30) {
            index++;
        }
        if (opcode == 31) {
            index++;
        }
        if (opcode == 59) {
            index++;
        }
        len = k_ai_branch_op_lengths[opcode];
        g_ai_pc += len;
    }
}

/* Ends the script and accepts every interrupt again; the next frame picks a new one. */
void ai_op_end_frame(FighterView *fighter)
{
    ABS.script_running = 0;
    ABS.level = AI_INT_NONE;
    ABS.mask = AI_INT_NONE;
    ai_clear_op_state();
    g_ai_run_flag = 0;
}

/* Continues with another script of the default situation, from the tables for the current power forms. */
void ai_op9_goto_script(FighterView *fighter)
{
    unsigned short ***groups;
    unsigned short **scripts;

    ABS.script_id = *g_ai_pc;
    if (!fighter->power_active) {
        if (!fighter->opponent->power_active) {
            groups = k_ai_scripts_normal[g_ai_script_group];
        } else {
            groups = k_ai_scripts_vs_powered[g_ai_script_group];
        }
    } else {
        groups = k_ai_scripts_when_powered[g_ai_script_group];
    }
    scripts = *groups;
    ABS.pc = scripts[*g_ai_pc++];
    g_ai_pc = ABS.pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

/* Like op 9, but first saves the place to come back to (op 11). */
void ai_op10_call_script(FighterView *fighter)
{
    unsigned short ***groups;
    unsigned short **scripts;

    ABS.script_id = *g_ai_pc;
    if (!fighter->power_active) {
        if (!fighter->opponent->power_active) {
            groups = k_ai_scripts_normal[g_ai_script_group];
        } else {
            groups = k_ai_scripts_vs_powered[g_ai_script_group];
        }
    } else {
        groups = k_ai_scripts_when_powered[g_ai_script_group];
    }
    scripts = *groups;
    ABS.pc = scripts[*g_ai_pc++];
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

/* Goes back to the script, goal, mask and level that were saved last. */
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

/* Ops 29 to 33, 38 to 41 and 59 branch on the register or on a flag of the slot. */
void ai_op29_jump_if_reg_le(void)
{
    if (ABS.reg <= *(short *)g_ai_pc++) {
        ai_script_branch();
    }
    ABS.pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op30_jump_if_reg_ge(void)
{
    if (ABS.reg >= *(short *)g_ai_pc++) {
        ai_script_branch();
    }
    ABS.pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op31_jump_if_reg_ne(void)
{
    if (ABS.reg != *(short *)g_ai_pc++) {
        ai_script_branch();
    }
    ABS.pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op59_jump_if_reg_eq(void)
{
    if (ABS.reg == *(short *)g_ai_pc++) {
        ai_script_branch();
    }
    ABS.pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op32_jump_if_reg_zero(void)
{
    if (!ABS.reg) {
        ai_script_branch();
    }
    ABS.pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op33_jump_if_reg_nonzero(void)
{
    if (ABS.reg) {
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

/* Skips the else block. */
void ai_op8_jump(void)
{
    if (0U) { /* no effect: steers SHC's registers */
        g_ai_run_flag = 0;
    }
    ai_script_branch();
    ABS.pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

/* Target of a jump. */
void ai_op7_nop(void)
{
    ABS.pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

/* Allows interrupts: adds bits of AI_INT_* to the mask. */
void ai_op63_set_cmd_bits(void)
{
    ABS.mask |= *g_ai_pc++;
    ABS.pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

/* Forbids interrupts: removes bits from the mask. */
void ai_op64_clear_cmd_bits(void)
{
    ABS.mask &= ~*g_ai_pc++;
    ABS.pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}
