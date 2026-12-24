/* ps1_ai.h: the CPU opponent. Each AI slot runs a script of 16-bit ops (src/game/ai/). */
#ifndef PS1_AI_H
#define PS1_AI_H

#include "../include/ps1_fighter.h"

typedef struct AiSlot AiSlot;
struct AiSlot {
    unsigned char phase; /* 0x000 step counters of the running op, cleared by ai_clear_op_state */
    unsigned char f1; /* 0x001 */
    unsigned char f2; /* 0x002 */
    unsigned char f3; /* 0x003 */
    unsigned char mode; /* 0x004 debug "Mode" */
    char _pad005[0x6 - 0x5];
    unsigned short level; /* 0x006 interrupt level, debug "IntLv" */
    unsigned short mask; /* 0x008 command mask, debug "Mask" */
    char _pad00A[0xC - 0xA];
    unsigned short *pc; /* 0x00C script position; every op stores it back */
    unsigned short f10; /* 0x010 */
    char _pad012[0x14 - 0x12];
    unsigned short timer; /* 0x014 starts at 600 */
    unsigned short f16; /* 0x016 */
    unsigned short script_var; /* 0x018 variable of the script (ops 77 to 79) */
    unsigned short timer1a; /* 0x01A */
    unsigned short timer1c; /* 0x01C */
    char _pad01E[0x24 - 0x1E];
    signed char f24; /* 0x024 */
    signed char f25; /* 0x025 */
    short reg; /* 0x026 scratch register of the get and jump_if ops */
    unsigned short f28; /* 0x028 */
    short choice; /* 0x02A direction or variant the running op chose */
    unsigned short script_id; /* 0x02C */
    char _pad02E[0x30 - 0x2E];
    Fighter *f30; /* 0x030 */
    char _pad034[0x38 - 0x34];
    short f38; /* 0x038 */
    short f3a; /* 0x03A */
    short f3c; /* 0x03C */
    short f3e; /* 0x03E */
    short f40; /* 0x040 */
    unsigned short f42; /* 0x042 */
    unsigned short own_form; /* 0x044 as last seen */
    unsigned short target_form; /* 0x046 */
    unsigned short own_state; /* 0x048 */
    unsigned short last_move_ok; /* 0x04A GameState.move_ok (phase of the round) as last seen */
    int goal_angle; /* 0x04C */
    Vec3 saved_pos; /* 0x050 */
    unsigned short idle_frames; /* 0x05C */
    char _pad05E[0x60 - 0x5E];
    Vec3 goal_pos; /* 0x060 */
    Fighter *goal_obj; /* 0x06C */
    unsigned short sp; /* 0x070 depth of the four stacks below */
    char _pad072[0x74 - 0x72];
    Vec3 pos_stack[20]; /* 0x074 */
    Fighter *obj_stack[20]; /* 0x164 */
    unsigned short *pc_stack[20]; /* 0x1B4 */
    unsigned short level_stack[20]; /* 0x204 */
    unsigned short mask_stack[20]; /* 0x22C */
};

GAME_CHECK(check_aislot_size, sizeof(AiSlot) == 0x254);

#endif
