/* @unit 0c09f8e0-0c09fe58 -extra=a=400 -macsave=1 */
#include "game/globals.h"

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

void pl_set_run_velocity(register Fighter *pl)
{
    float *p;
    float t;
    float s;

    pl->move_speed = g_pl_char_param_tbl[pl->chara][pl->power_form].dash_speed;
    if (!(g_fighter_distance < 80.0f)) {
        if (pl->f2fc) {
            p = &pl->move_speed;
            t = pl->f2fe;
            *p = t = *p * 0.39999998f + (t = t / 128.0f * *p) * 0.59999996f;
        }
        if (pl->move_speed > g_pl_char_param_tbl[pl->chara][pl->power_form].dash_max) {
            pl->move_speed = g_pl_char_param_tbl[pl->chara][pl->power_form].dash_max;
        }
    }
    pl->vel.x = math_cos_angle16(0x14000 - pl->rot.y) * pl->move_speed;
    pl->vel.z = math_sin_angle16(0x14000 - pl->rot.y) * pl->move_speed;
    pl->acc.x = pl->acc.z = 0.0f;
}

void pl_enter_state_30(Fighter *pl)
{
    pl->state_id = 30;
    pl->ground_mode = 2;
    pl->vel.x = -(math_cos_angle16(0x14000 - pl->rot.y) * 8.0f);
    pl->vel.z = -(math_sin_angle16(0x14000 - pl->rot.y) * 8.0f);
    pl->acc.x = pl->acc.z = 0.0f;
    pl->vel.y = 40.0f;
    pl->acc.y = -2.0f;
    snd_play_high_jump_se(pl->slot, 0);
    pl_start_motion(pl, 2, 210);
    pl->motion_dirty_a = pl->motion_dirty_b = 1;
    pl->pos.y = hit_get_body_top_or_bottom(pl, 0);
}

void pl_start_run_motion(Fighter *pl)
{
    signed char item;

    item = pl_get_held_item_class(pl);
    if (item == 5 || item == 6 || item == 7 || item == 8) {
        pl_start_motion(pl, 2, 203);
    } else if (item == 13) {
        pl_start_motion(pl, 2, 58);
    } else if (item == 14) {
        pl_start_motion(pl, 2, 72);
    } else {
        pl_start_motion(pl, 0, 25);
    }
    pl->motion_dirty_a = pl->motion_dirty_b = 1;
}

void pl_enter_state_31(Fighter *pl, char arg)
{
    signed char item;

    pl->state_id = 31;
    pl->ground_mode = 0;
    pl_timer_disable(pl);
    pl->f7243 = 4;
    pl->count_a = 5;
    pl->vel.y = 0.0f;
    pl->acc.y = pl->gravity;
    pl->target_yaw = (unsigned short)(pl_stick_dir_angle(pl) + g_cam_yaw16);
    if (arg == 0) {
        pl->count_b = 8;
        pl->count_c = 16;
        item = pl_get_held_item_class(pl);
        if (item == 5 || item == 6 || item == 7) {
            pl_start_motion(pl, 2, 202);
        } else if (item == 8) {
            pl_start_motion(pl, 2, 78);
        } else if (item == 13) {
            pl_start_motion(pl, 2, 57);
        } else if (item == 14) {
            pl_start_motion(pl, 2, 68);
        } else {
            pl->held_kind = 0;
            pl_start_motion(pl, 0, 24);
        }
        pl->motion_dirty_a = pl->motion_dirty_b = 1;
    } else {
        item = pl_get_held_item_class(pl);
        if (item != 5 && item != 6 && item != 7 && item != 8 && item != 13 && item != 14) {
            pl->held_kind = 0;
        }
        pl->count_b = 0;
        pl->count_c = 8;
        pl_start_run_motion(pl);
        pl->rot.y = pl->target_yaw;
    }
    pl_set_run_velocity(pl);
}

void pl_enter_state_32(Fighter *pl)
{
    signed char item;
    signed char i;
    MotionKey *k;

    pl->state_id = 32;
    pl->ground_mode = 0;
    item = pl_get_held_item_class(pl);
    if (item == 5 || item == 6 || item == 7 || item == 8) {
        pl_start_motion(pl, 2, 204);
    } else if (item == 13) {
        pl_start_motion(pl, 2, 59);
    } else if (item == 14) {
        pl_start_motion(pl, 2, 73);
    } else {
        pl_start_motion(pl, 0, 26);
        if (pl->chara == 2 || pl->chara == 6 || pl->chara == 7) {
            snd_play_floor_step_se(pl->slot, pl->surface_type);
        }
    }
    pl->motion_dirty_a = pl->motion_dirty_b = 1;
    i = pl->key_index;
    k = &g_pl_motion_data[pl->slot].keys[pl->motion_bank][pl->motion_base + i];
    pl->timer = k->frames;
    while (k->last == 0) {
        i++;
        pl->timer += k->frames;
        k = &g_pl_motion_data[pl->slot].keys[pl->motion_bank][pl->motion_base + i];
    }
    pl->timer /= 4;
    if (!pl->timer) {
        pl->timer = 1;
    }
    pl->acc.x = -(pl->vel.x / pl->timer);
    pl->acc.z = -(pl->vel.z / pl->timer);
    pl->vel.y = pl->acc.y = 0.0f;
}

int pl_can_start_state33(Fighter *pl)
{
    if (!pl->cpu_controlled && pl->held_kind == 0 && game_is_battle_active() && pl->f7204 == 2) {
        return 1;
    }
    return 0;
}
