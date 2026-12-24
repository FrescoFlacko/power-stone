/* @unit 0c09f8e0-0c09fe58 -extra=a=400 -macsave=1 */
/* Start of the states hang hop, run and run stop. */
#include "game/globals.h"
#include "../include/ps1_constants.h"

typedef struct {
    char p00[6];
    unsigned char f6; /* 0x06 */
} Hit;
typedef struct {
    char p00[2];
    signed char script; /* 0x02 */
    signed char mode[5]; /* 0x03 */
    signed char count[5]; /* 0x08 */
} ScaleScript;
typedef struct {
    char p00[0x38];
    float dash_speed; /* 0x38 */
    float dash_max; /* 0x3C */
    char p40[0x4C - 0x40];
} CharParam;
typedef struct {
    char p0[4];
    signed char last; /* 0x04 */
    unsigned char frames; /* 0x05 */
    char p6[2];
} MotionKey;
typedef struct {
    char p000000[0xA1234];
    MotionKey *keys[4]; /* 0xA1234 */
    char p0a1244[0xB5EC8 - 0xA1244];
} MotionData;
extern CharParam g_pl_char_param_tbl[][2];
extern MotionData g_pl_motion_data[];
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);
extern void pl_start_motion(Fighter *pl, int bank, int motion);
extern signed char pl_get_held_item_class(Fighter *pl);
extern int pl_stick_dir_angle(Fighter *pl);
extern void pl_timer_disable(Fighter *pl);
extern void snd_play_high_jump_se(int id, int arg);
extern void snd_play_floor_step_se(int id, int arg);
extern float hit_get_body_top_or_bottom(Fighter *pl, int arg);
extern int game_is_battle_active(void);

/* Sets the run velocity from the character speed and the stick */
void pl_set_run_velocity(register Fighter *fighter)
{
    float *speed;
    float stick;
    float unused;

    fighter->move_speed = g_pl_char_param_tbl[fighter->chara][fighter->power_form].dash_speed;
    if (!(g_fighter_distance < 80.0f)) {
        if (fighter->stick_angle) {
            speed = &fighter->move_speed;
            stick = fighter->stick_tilt;
            *speed = stick = *speed * 0.39999998f + (stick = stick / 128.0f * *speed) * 0.59999996f;
        }
        if (fighter->move_speed >
            g_pl_char_param_tbl[fighter->chara][fighter->power_form].dash_max) {
            fighter->move_speed = g_pl_char_param_tbl[fighter->chara][fighter->power_form].dash_max;
        }
    }
    fighter->vel.x = math_cos_angle16(HEADING_BASE - fighter->rot.y) * fighter->move_speed;
    fighter->vel.z = math_sin_angle16(HEADING_BASE - fighter->rot.y) * fighter->move_speed;
    fighter->acc.x = fighter->acc.z = 0.0f;
}

/* Hops back from an edge, high and slow. */
void pl_enter_state_30(Fighter *fighter)
{
    fighter->state_id = PL_STATE_HANG_HOP;
    fighter->ground_mode = GROUND_AIR;
    fighter->vel.x = -(math_cos_angle16(HEADING_BASE - fighter->rot.y) * 8.0f);
    fighter->vel.z = -(math_sin_angle16(HEADING_BASE - fighter->rot.y) * 8.0f);
    fighter->acc.x = fighter->acc.z = 0.0f;
    fighter->vel.y = 40.0f;
    fighter->acc.y = -2.0f;
    snd_play_high_jump_se(fighter->slot, 0);
    pl_start_motion(fighter, MOT_BANK_COMMON, MOT_HANG_HOP);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->pos.y = hit_get_body_top_or_bottom(fighter, 0);
}

/* Starts the run motion for the held item */
void pl_start_run_motion(Fighter *fighter)
{
    signed char item;

    item = pl_get_held_item_class(fighter);
    if (item == ITEM_CLASS_SWING_A || item == ITEM_CLASS_SWING_B || item == ITEM_CLASS_SWING_C ||
        item == ITEM_CLASS_GROUND_STRIKE) {
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_SWING_RUN);
    } else if (item == ITEM_CLASS_GUARD) {
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_GUARD_RUN);
    } else if (item == ITEM_CLASS_STRETCH) {
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_STRETCH_RUN);
    } else {
        pl_start_motion(fighter, MOT_BANK_BASIC, MOT_RUN);
    }
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
}

/* Run: with `arg` 0 it starts with 8 frames of turning, otherwise at once. The item in the hands chooses the
   motion. */
void pl_enter_state_31(Fighter *fighter, char arg)
{
    signed char item;

    fighter->state_id = PL_STATE_RUN;
    fighter->ground_mode = GROUND_STAND;
    pl_timer_disable(fighter);
    fighter->step_up_timer = 4;
    fighter->count_a = 5;
    fighter->vel.y = 0.0f;
    fighter->acc.y = fighter->gravity;
    fighter->target_yaw = (unsigned short)(pl_stick_dir_angle(fighter) + g_cam_yaw16);
    if (arg == 0) {
        fighter->count_b = 8;
        fighter->count_c = 16;
        item = pl_get_held_item_class(fighter);
        if (item == ITEM_CLASS_SWING_A || item == ITEM_CLASS_SWING_B ||
            item == ITEM_CLASS_SWING_C) {
            pl_start_motion(fighter, MOT_BANK_COMMON, MOT_SWING_RUN_START);
        } else if (item == ITEM_CLASS_GROUND_STRIKE) {
            pl_start_motion(fighter, MOT_BANK_COMMON, MOT_STRIKE_RUN_START);
        } else if (item == ITEM_CLASS_GUARD) {
            pl_start_motion(fighter, MOT_BANK_COMMON, MOT_GUARD_RUN_START);
        } else if (item == ITEM_CLASS_STRETCH) {
            pl_start_motion(fighter, MOT_BANK_COMMON, MOT_STRETCH_RUN_START);
        } else {
            fighter->held_kind = 0;
            pl_start_motion(fighter, MOT_BANK_BASIC, MOT_RUN_START);
        }
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    } else {
        item = pl_get_held_item_class(fighter);
        if (item != 5 && item != 6 && item != 7 && item != 8 && item != ITEM_CLASS_GUARD &&
            item != 14) {
            fighter->held_kind = 0;
        }
        fighter->count_b = 0;
        fighter->count_c = 8;
        pl_start_run_motion(fighter);
        fighter->rot.y = fighter->target_yaw;
    }
    pl_set_run_velocity(fighter);
}

/* Run stop: the slide lasts as long as the motion. */
void pl_enter_state_32(Fighter *fighter)
{
    signed char item;
    signed char i;
    MotionKey *k;

    fighter->state_id = PL_STATE_RUN_STOP;
    fighter->ground_mode = GROUND_STAND;
    item = pl_get_held_item_class(fighter);
    if (item == ITEM_CLASS_SWING_A || item == ITEM_CLASS_SWING_B || item == ITEM_CLASS_SWING_C ||
        item == ITEM_CLASS_GROUND_STRIKE) {
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_SWING_RUN_STOP);
    } else if (item == ITEM_CLASS_GUARD) {
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_GUARD_RUN_STOP);
    } else if (item == ITEM_CLASS_STRETCH) {
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_STRETCH_RUN_STOP);
    } else {
        pl_start_motion(fighter, MOT_BANK_BASIC, MOT_RUN_STOP);
        if (fighter->chara == CHARA_WANGTANG || fighter->chara == CHARA_AYAME ||
            fighter->chara == CHARA_ROUGE) {
            snd_play_floor_step_se(fighter->slot, fighter->surface_type);
        }
    }
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    i = fighter->key_index;
    k = &g_pl_motion_data[fighter->slot].keys[fighter->motion_bank][fighter->motion_base + i];
    fighter->timer = k->frames;
    while (k->last == 0) {
        i++;
        fighter->timer += k->frames;
        k = &g_pl_motion_data[fighter->slot].keys[fighter->motion_bank][fighter->motion_base + i];
    }
    fighter->timer /= 4;
    if (!fighter->timer) {
        fighter->timer = 1;
    }
    fighter->acc.x = -(fighter->vel.x / fighter->timer);
    fighter->acc.z = -(fighter->vel.z / fighter->timer);
    fighter->vel.y = fighter->acc.y = 0.0f;
}

/* Tests if state 33 can start from the input command */
int pl_can_start_state33(Fighter *fighter)
{
    if (!fighter->cpu_controlled && fighter->held_kind == 0 && game_is_battle_active() &&
        fighter->shoulder_mode == 2) {
        return 1;
    }
    return 0;
}
