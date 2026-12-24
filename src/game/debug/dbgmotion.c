/* @unit 0c0cf408-0c0cfe04 -macsave=1 -extra=a=400 */
/* Debug motion viewer: both fighters play any motion under pad control. */

#define OWN_g_cam_records
#define OWN_g_pad_state
#define OWN_g_players
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

/* Rows of the motion viewer */
#define MOTION_ROW_CHARA 0
#define MOTION_ROW_FORM 1
#define MOTION_ROW_BANK 2
#define MOTION_ROW_MOTION 3
#define MOTION_ROW_POS_X 4
#define MOTION_ROW_EFFECT_A 5
#define MOTION_ROW_EFFECT_B 6
#define MOTION_ROW_EFFECT_C 7

typedef struct {
    signed char step[4]; /* 0x00 */
    signed char pl_no; /* 0x04 */
    signed char metamor; /* 0x05 */
    signed char kind; /* 0x06 */
    signed char cursor; /* 0x07 */
    signed char hold; /* 0x08 frames the same buttons were held */
    signed char slow; /* 0x09 */
    signed char pause; /* 0x0A */
    signed char ended; /* 0x0B */
    signed char wait; /* 0x0C */
    signed char _0D;
    signed char hidden; /* 0x0E */
    char _0F;
    int total; /* 0x10 */
    int motion_no; /* 0x14 */
} DbgMotion;

extern Fighter g_players[2];
extern PadState g_pad_state[4];
extern CamRecord g_cam_records[1];
extern DbgMotion g_dbgmotion_work[2];

extern void nlSelectMatrixStack(int no);
extern void nlUnitMatrix(void);
extern void nlLookAt(Vec3 *eye, Vec3 *look, int roll);
extern void gfx_set_background_color(int a, int b, int c);
extern void fxslot_setup_scene_lights(int a, int b);
extern void fxslot_update_all(void);
extern void res_pl_textures_release_all(void);
extern void pl_blend_motion_pose(Fighter *p);
extern void pl_build_model_matrix(Fighter *p);
extern void pl_sway_update(Fighter *p);
extern void draw_fighter(Fighter *p);
extern signed char pl_step_motion(Fighter *p);
extern void pl_apply_motion_translation(Fighter *p);
extern void thunk_res_pl_textures_release_all(void);
extern void res_load_players_for_debug(void);
extern void pl_init_player_record(char side);
extern void pl_start_motion(Fighter *p, int layer, int motion);
extern void pl_reset_model_parts(Fighter *p);
extern void testmode_check_exit_combo(void);
void dbgmotion_update_player(char side);
extern void dbg_set_text_color(int color);
extern void dbg_set_cursor_cell(int x, int y);
extern void dbg_printf(char *, ...);

void dbgmotion_select_text_color(int row, int cursor)
{
    if ((char)row == (char)cursor)
        dbg_set_text_color(0xffff7f00);
    else
        dbg_set_text_color(-1);
}

void dbgmotion_draw_info(DbgMotion *motion, char slot)
{
    Fighter *fighter = &g_players[slot];

    if (!motion->hidden) {
        dbgmotion_select_text_color(motion->cursor, 0);
        dbg_set_cursor_cell(slot * DBG_PANEL_COLS + 10, 1);
        dbg_printf(k_fmt_player_no_02x, motion->pl_no);
        dbgmotion_select_text_color(motion->cursor, 1);
        dbg_set_cursor_cell(slot * DBG_PANEL_COLS + 10, 2);
        dbg_printf(k_fmt_metamor_no_02x, motion->metamor);
        dbgmotion_select_text_color(motion->cursor, 2);
        dbg_set_cursor_cell(slot * DBG_PANEL_COLS + 10, 3);
        dbg_printf(k_fmt_motion_kind_02x, motion->kind);
        dbgmotion_select_text_color(motion->cursor, 3);
        dbg_set_cursor_cell(slot * DBG_PANEL_COLS + 10, 4);
        dbg_printf(k_fmt_motion_no_02x, motion->motion_no);
        dbgmotion_select_text_color(motion->cursor, 4);
        dbg_set_cursor_cell(slot * DBG_PANEL_COLS + 10, 5);
        dbg_printf(k_fmt_position_f, fighter->pos.x);
        dbgmotion_select_text_color(motion->cursor, 5);
        dbg_set_cursor_cell(slot * DBG_PANEL_COLS + 10, 6);
        dbg_printf(k_fmt_head_d, fighter->effect_flag_a);
        dbgmotion_select_text_color(motion->cursor, 6);
        dbg_set_cursor_cell(slot * DBG_PANEL_COLS + 10, 7);
        dbg_printf(k_fmt_r_hand_d, fighter->effect_flag_b);
        dbgmotion_select_text_color(motion->cursor, 7);
        dbg_set_cursor_cell(slot * DBG_PANEL_COLS + 10, 8);
        dbg_printf(k_fmt_l_hand_d, fighter->effect_flag_c);
        dbg_set_text_color(-1);
        dbg_set_cursor_cell(slot * DBG_PANEL_COLS + 10, 9);
        dbg_printf(k_fmt_key_frame_no_d, ((unsigned char)fighter->key_index));
        dbg_set_cursor_cell(slot * DBG_PANEL_COLS + 10, 13);
        dbg_printf(k_fmt_hokan_no_d, ((unsigned char)fighter->key_frames_left));
        dbg_set_cursor_cell(slot * DBG_PANEL_COLS + 10, 14);
        dbg_printf(k_fmt_total_frame_d, motion->total);
        dbg_set_cursor_cell(slot * DBG_PANEL_COLS + 10, 15);
        dbg_printf(k_fmt_slow_speed_d, motion->slow);
        dbg_set_cursor_cell(slot * DBG_PANEL_COLS + 10, 16);
        dbg_printf(k_fmt_angle_08x, fighter->rot.y);
    }
}

void dbgmotion_update_camera(void)
{
    Vec3 eye, look;

    if (g_pad_state[0].trig & BTN_C) {
        if (++g_dbgmotion_blink_count > 4)
            g_dbgmotion_blink_count = 0;
    }
    switch (g_dbgmotion_blink_count) {
    case 0:
        look.x = 0.0f;
        look.y = 100.0f;
        look.z = 0.0f;
        eye.x = look.x;
        eye.y = look.y;
        eye.z = look.z + 400.0f;
        break;
    case 1:
        look.x = 0.0f;
        look.y = 100.0f;
        look.z = 0.0f;
        eye.x = look.x;
        eye.y = look.y;
        eye.z = look.z + 1600.0f;
        break;
    case 2:
        look.x = 0.0f;
        look.y = 0.0f;
        look.z = 0.0f;
        eye.x = look.x;
        eye.y = look.y + 500.0f;
        eye.z = look.z + 1.0f;
        break;
    case 3:
        look.x = 0.0f;
        look.y = 100.0f;
        look.z = 0.0f;
        eye.x = look.x;
        eye.y = look.y + 200.0f;
        eye.z = look.z + 400.0f;
        break;
    case 4:
        look.x = 0.0f;
        look.y = 100.0f;
        look.z = 0.0f;
        eye.x = look.x;
        eye.y = look.y + -200.0f;
        eye.z = look.z + 400.0f;
        break;
    }
    nlSelectMatrixStack(2);
    nlUnitMatrix();
    nlLookAt(&eye, &look, 0);
    nlSelectMatrixStack(1);
    g_cam_records[0].eye[1] = eye;
    g_cam_records[0].look[1] = look;
}

void dbgmotion_set_start_positions(Fighter *fighter)
{
    *(Vec3 *)&fighter->pos.x = g_dbgmotion_pos[fighter->slot];
    *(Rot3 *)&fighter->rot.x = g_dbgmotion_rot[fighter->slot];
}

void dbgmotion_update(void)
{
    char i;

    gfx_set_background_color(0xFF404040, 0xFF404040, 0xFF404040);
    dbgmotion_update_camera();
    fxslot_setup_scene_lights(SCENE_LIGHTS_DEBUG, 0);
    switch (g_debug_scene_step[0]) {
    case 0:
        res_pl_textures_release_all();
        g_players[0].state = 0;
        g_players[1].state = 0;
        g_dbgmotion_work[0].step[0] = 0;
        g_dbgmotion_work[1].step[0] = 0;
        g_dbgmotion_pos[0] = k_dbgmotion_default_pos[0];
        g_dbgmotion_pos[1] = k_dbgmotion_default_pos[1];
        g_dbgmotion_rot[0] = k_dbgmotion_default_rot[0];
        g_dbgmotion_rot[1] = k_dbgmotion_default_rot[1];
        g_debug_scene_step[0]++;
    case 1:
        for (i = 0; i < 2; i++) {
            dbgmotion_update_player(i);
            pl_blend_motion_pose(&g_players[i]);
            pl_build_model_matrix(&g_players[i]);
            pl_sway_update(&g_players[i]);
            draw_fighter(&g_players[i]);
        }
        break;
    }
    fxslot_update_all();
}

/* Motion viewer: repeats a held button after 30 frames */
void dbgmotion_update_pad_repeat(DbgMotion *motion, char side)
{
    if (g_pad_state[side].held == g_pad_state[side].prev)
        motion->hold = motion->hold + 1;
    else
        motion->hold = 0;
    if (motion->hold > 30) {
        motion->hold = 30;
        g_pad_state[side].trig = g_pad_state[side].held;
    }
}

/* Motion viewer: steps the motion and counts its frames */
void dbgmotion_step_motion(Fighter *fighter, DbgMotion *motion)
{
    if (!motion->ended) {
        if (pl_step_motion(fighter) == 64)
            motion->ended = 1;
        motion->total++;
        pl_apply_motion_translation(fighter);
    }
}

/* Runs the motion viewer for one player. On the first frame it loads the character and starts its
   motion. After that up/down picks one of eight rows and left/right changes it: character, power
   form, motion bank, motion number, X position and the three effect flags. A restarts the motion,
   X pauses, Y steps one frame while paused, B turns the fighter an eighth of a turn and START
   cycles the display. */
void dbgmotion_update_player(char side)
{
    Fighter *fighter = &g_players[side];
    DbgMotion *motion = &g_dbgmotion_work[side];
    int dir;

    dbgmotion_update_pad_repeat(motion, side);
    switch (motion->step[0]) {
    case 0:
        motion->step[0]++;
        motion->pl_no = 0;
        motion->metamor = 0;
        motion->kind = 0;
        motion->motion_no = 0;
        motion->total = 0;
        motion->cursor = 0;
        motion->slow = 0;
        motion->pause = 0;
        motion->ended = 0;
        motion->wait = 0;
        motion->_0D = 0;
        motion->hidden = 0;
        motion->pl_no = fighter->chara;
        g_select_player_mode = 3;
        fighter->pad_no = (char)(side + 1);
        thunk_res_pl_textures_release_all();
        res_load_players_for_debug();
        pl_init_player_record(side);
        dbgmotion_set_start_positions(fighter);
        pl_start_motion(fighter, motion->kind, motion->motion_no);
        fighter->aim_timer_on = 1;
        fighter->key_data_older = fighter->key_data;
        fighter->key_data_prev = fighter->key_data;
    case 1:
        if (g_pad_state[side].trig & BTN_LEFT_RIGHT) {
            if (g_pad_state[side].trig & BTN_LEFT)
                dir = -1;
            else
                dir = 1;
            switch (motion->cursor) {
            case MOTION_ROW_CHARA:
                motion->total = 0;
                motion->ended = 0;
                motion->pl_no += dir;
                if (motion->pl_no < 0)
                    motion->pl_no = CHARA_VALGAS_BOSS;
                if (motion->pl_no > CHARA_VALGAS_BOSS)
                    motion->pl_no = 0;
                fighter->chara = motion->pl_no;
                g_select_player_mode = 3;
                fighter->pad_no = (char)(side + 1);
                thunk_res_pl_textures_release_all();
                res_load_players_for_debug();
                pl_init_player_record(side);
                motion->metamor = 0;
                dbgmotion_set_start_positions(fighter);
                pl_start_motion(fighter, motion->kind, motion->motion_no);
                fighter->aim_timer_on = 1;
                break;
            case MOTION_ROW_FORM:
                motion->total = 0;
                motion->ended = 0;
                motion->metamor += dir;
                motion->metamor &= 1;
                fighter->power_form = motion->metamor;
                pl_reset_model_parts(fighter);
                break;
            case MOTION_ROW_BANK:
                motion->total = 0;
                motion->ended = 0;
                motion->kind += dir;
                if (motion->kind < 0)
                    motion->kind = 4;
                if (motion->kind > 4)
                    motion->kind = 0;
                pl_start_motion(fighter, motion->kind, motion->motion_no);
                fighter->aim_timer_on = 1;
                fighter->motion_dirty_b = 1;
                fighter->motion_dirty_a = 1;
                dbgmotion_set_start_positions(fighter);
                break;
            case MOTION_ROW_MOTION:
                motion->total = 0;
                motion->ended = 0;
                motion->motion_no += dir;
                motion->motion_no &= 255;
                pl_start_motion(fighter, motion->kind, motion->motion_no);
                fighter->aim_timer_on = 1;
                fighter->motion_dirty_b = 1;
                fighter->motion_dirty_a = 1;
                dbgmotion_set_start_positions(fighter);
                break;
            case MOTION_ROW_POS_X:
                fighter->pos.x += (float)dir;
                g_dbgmotion_pos[fighter->slot].x += (float)dir;
                break;
            case MOTION_ROW_EFFECT_A:
                fighter->effect_flag_a += dir;
                if (fighter->effect_flag_a < 0)
                    fighter->effect_flag_a = 1;
                if (fighter->effect_flag_a > 1)
                    fighter->effect_flag_a = 0;
                break;
            case MOTION_ROW_EFFECT_B:
                fighter->effect_flag_b += dir;
                if (fighter->effect_flag_b < 0)
                    fighter->effect_flag_b = 3;
                if (fighter->effect_flag_b > 3)
                    fighter->effect_flag_b = 0;
                break;
            case MOTION_ROW_EFFECT_C:
                fighter->effect_flag_c += dir;
                if (fighter->effect_flag_c < 0)
                    fighter->effect_flag_c = 3;
                if (fighter->effect_flag_c > 3)
                    fighter->effect_flag_c = 0;
                break;
            }
        } else {
            if (g_pad_state[side].trig == BTN_UP && !(g_pad_state[side].held & BTN_LEFT_RIGHT)) {
                if (--motion->cursor < 0)
                    motion->cursor = 7;
            }
            if (g_pad_state[side].trig == BTN_DOWN && !(g_pad_state[side].held & BTN_LEFT_RIGHT)) {
                if (++motion->cursor > 7)
                    motion->cursor = 0;
            }
        }
        if (g_pad_state[side].trig & BTN_A) {
            motion->total = 0;
            motion->ended = 0;
            pl_start_motion(fighter, motion->kind, motion->motion_no);
            fighter->aim_timer_on = 1;
            fighter->motion_dirty_b = 1;
            fighter->motion_dirty_a = 1;
            dbgmotion_set_start_positions(fighter);
        }
        if (g_pad_state[side].trig & BTN_X) {
            motion->pause++;
            motion->pause &= 1;
        }
        if (g_pad_state[side].trig & 0) {
            motion->slow++;
            motion->slow &= 3;
        }
        if (g_pad_state[side].trig & BTN_B) {
            g_dbgmotion_rot[fighter->slot].y =
                (unsigned short)(g_dbgmotion_rot[fighter->slot].y + 0x2000);
            fighter->rot.y = g_dbgmotion_rot[fighter->slot].y;
        }
        if (g_pad_state[side].trig & BTN_START) {
            if (++motion->hidden > 2)
                motion->hidden = 0;
            if (motion->hidden == 2)
                fighter->visible = 0;
            else
                fighter->visible = 1;
        }
        dbgmotion_draw_info(motion, side);
        if (motion->pause) {
            if (g_pad_state[side].trig & BTN_Y)
                dbgmotion_step_motion(fighter, motion);
        } else {
            if (++motion->wait > motion->slow) {
                motion->wait = 0;
                dbgmotion_step_motion(fighter, motion);
            }
        }
        break;
    }
    testmode_check_exit_combo();
}
