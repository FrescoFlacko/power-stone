/* @unit 0c0cf408-0c0cfe04 -macsave=1 -extra=a=400 */
/* Debug motion viewer: both fighters play any motion under pad control. */

#define OWN_g_cam_records
#define OWN_g_pad_state
#define OWN_g_players
#include "game/globals.h"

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

void dbgmotion_select_text_color(int a, int b)
{
    if ((char)a == (char)b)
        dbg_set_text_color(0xffff7f00);
    else
        dbg_set_text_color(-1);
}

void dbgmotion_draw_info(DbgMotion *m, char id)
{
    Fighter *p = &g_players[id];

    if (!m->hidden) {
        dbgmotion_select_text_color(m->cursor, 0);
        dbg_set_cursor_cell(id * 30 + 10, 1);
        dbg_printf(k_fmt_player_no_02x, m->pl_no);
        dbgmotion_select_text_color(m->cursor, 1);
        dbg_set_cursor_cell(id * 30 + 10, 2);
        dbg_printf(k_fmt_metamor_no_02x, m->metamor);
        dbgmotion_select_text_color(m->cursor, 2);
        dbg_set_cursor_cell(id * 30 + 10, 3);
        dbg_printf(k_fmt_motion_kind_02x, m->kind);
        dbgmotion_select_text_color(m->cursor, 3);
        dbg_set_cursor_cell(id * 30 + 10, 4);
        dbg_printf(k_fmt_motion_no_02x, m->motion_no);
        dbgmotion_select_text_color(m->cursor, 4);
        dbg_set_cursor_cell(id * 30 + 10, 5);
        dbg_printf(k_fmt_position_f, p->pos.x);
        dbgmotion_select_text_color(m->cursor, 5);
        dbg_set_cursor_cell(id * 30 + 10, 6);
        dbg_printf(k_fmt_head_d, p->effect_flag_a);
        dbgmotion_select_text_color(m->cursor, 6);
        dbg_set_cursor_cell(id * 30 + 10, 7);
        dbg_printf(k_fmt_r_hand_d, p->effect_flag_b);
        dbgmotion_select_text_color(m->cursor, 7);
        dbg_set_cursor_cell(id * 30 + 10, 8);
        dbg_printf(k_fmt_l_hand_d, p->effect_flag_c);
        dbg_set_text_color(-1);
        dbg_set_cursor_cell(id * 30 + 10, 9);
        dbg_printf(k_fmt_key_frame_no_d, ((unsigned char)p->key_index));
        dbg_set_cursor_cell(id * 30 + 10, 13);
        dbg_printf(k_fmt_hokan_no_d, ((unsigned char)p->key_frames_left));
        dbg_set_cursor_cell(id * 30 + 10, 14);
        dbg_printf(k_fmt_total_frame_d, m->total);
        dbg_set_cursor_cell(id * 30 + 10, 15);
        dbg_printf(k_fmt_slow_speed_d, m->slow);
        dbg_set_cursor_cell(id * 30 + 10, 16);
        dbg_printf(k_fmt_angle_08x, p->rot.y);
    }
}

void dbgmotion_update_camera(void)
{
    Vec3 eye, look;

    if (g_pad_state[0].trig & 1) {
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

void dbgmotion_set_start_positions(Fighter *p)
{
    *(Vec3 *)&p->pos.x = g_dbgmotion_pos[p->slot];
    *(Rot3 *)&p->rot.x = g_dbgmotion_rot[p->slot];
}

void dbgmotion_update(void)
{
    char i;

    gfx_set_background_color(0xFF404040, 0xFF404040, 0xFF404040);
    dbgmotion_update_camera();
    fxslot_setup_scene_lights(0, 0);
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

void dbgmotion_update_pad_repeat(DbgMotion *m, char side)
{
    if (g_pad_state[side].held == g_pad_state[side].prev)
        m->hold = m->hold + 1;
    else
        m->hold = 0;
    if (m->hold > 30) {
        m->hold = 30;
        g_pad_state[side].trig = g_pad_state[side].held;
    }
}

void dbgmotion_step_motion(Fighter *p, DbgMotion *m)
{
    if (!m->ended) {
        if (pl_step_motion(p) == 64)
            m->ended = 1;
        m->total++;
        pl_apply_motion_translation(p);
    }
}

void dbgmotion_update_player(char side)
{
    Fighter *p = &g_players[side];
    DbgMotion *m = &g_dbgmotion_work[side];
    int dir;

    dbgmotion_update_pad_repeat(m, side);
    switch (m->step[0]) {
    case 0:
        m->step[0]++;
        m->pl_no = 0;
        m->metamor = 0;
        m->kind = 0;
        m->motion_no = 0;
        m->total = 0;
        m->cursor = 0;
        m->slow = 0;
        m->pause = 0;
        m->ended = 0;
        m->wait = 0;
        m->_0D = 0;
        m->hidden = 0;
        m->pl_no = p->chara;
        g_select_player_mode = 3;
        p->pad_no = (char)(side + 1);
        thunk_res_pl_textures_release_all();
        res_load_players_for_debug();
        pl_init_player_record(side);
        dbgmotion_set_start_positions(p);
        pl_start_motion(p, m->kind, m->motion_no);
        p->aim_timer_on = 1;
        p->key_data_older = p->key_data;
        p->key_data_prev = p->key_data;
    case 1:
        if (g_pad_state[side].trig & 0xC0) {
            if (g_pad_state[side].trig & 0x40)
                dir = -1;
            else
                dir = 1;
            switch (m->cursor) {
            case 0:
                m->total = 0;
                m->ended = 0;
                m->pl_no += dir;
                if (m->pl_no < 0)
                    m->pl_no = 10;
                if (m->pl_no > 10)
                    m->pl_no = 0;
                p->chara = m->pl_no;
                g_select_player_mode = 3;
                p->pad_no = (char)(side + 1);
                thunk_res_pl_textures_release_all();
                res_load_players_for_debug();
                pl_init_player_record(side);
                m->metamor = 0;
                dbgmotion_set_start_positions(p);
                pl_start_motion(p, m->kind, m->motion_no);
                p->aim_timer_on = 1;
                break;
            case 1:
                m->total = 0;
                m->ended = 0;
                m->metamor += dir;
                m->metamor &= 1;
                p->power_form = m->metamor;
                pl_reset_model_parts(p);
                break;
            case 2:
                m->total = 0;
                m->ended = 0;
                m->kind += dir;
                if (m->kind < 0)
                    m->kind = 4;
                if (m->kind > 4)
                    m->kind = 0;
                pl_start_motion(p, m->kind, m->motion_no);
                p->aim_timer_on = 1;
                p->motion_dirty_b = 1;
                p->motion_dirty_a = 1;
                dbgmotion_set_start_positions(p);
                break;
            case 3:
                m->total = 0;
                m->ended = 0;
                m->motion_no += dir;
                m->motion_no &= 255;
                pl_start_motion(p, m->kind, m->motion_no);
                p->aim_timer_on = 1;
                p->motion_dirty_b = 1;
                p->motion_dirty_a = 1;
                dbgmotion_set_start_positions(p);
                break;
            case 4:
                p->pos.x += (float)dir;
                g_dbgmotion_pos[p->slot].x += (float)dir;
                break;
            case 5:
                p->effect_flag_a += dir;
                if (p->effect_flag_a < 0)
                    p->effect_flag_a = 1;
                if (p->effect_flag_a > 1)
                    p->effect_flag_a = 0;
                break;
            case 6:
                p->effect_flag_b += dir;
                if (p->effect_flag_b < 0)
                    p->effect_flag_b = 3;
                if (p->effect_flag_b > 3)
                    p->effect_flag_b = 0;
                break;
            case 7:
                p->effect_flag_c += dir;
                if (p->effect_flag_c < 0)
                    p->effect_flag_c = 3;
                if (p->effect_flag_c > 3)
                    p->effect_flag_c = 0;
                break;
            }
        } else {
            if (g_pad_state[side].trig == 16 && !(g_pad_state[side].held & 0xC0)) {
                if (--m->cursor < 0)
                    m->cursor = 7;
            }
            if (g_pad_state[side].trig == 32 && !(g_pad_state[side].held & 0xC0)) {
                if (++m->cursor > 7)
                    m->cursor = 0;
            }
        }
        if (g_pad_state[side].trig & 4) {
            m->total = 0;
            m->ended = 0;
            pl_start_motion(p, m->kind, m->motion_no);
            p->aim_timer_on = 1;
            p->motion_dirty_b = 1;
            p->motion_dirty_a = 1;
            dbgmotion_set_start_positions(p);
        }
        if (g_pad_state[side].trig & 0x400) {
            m->pause++;
            m->pause &= 1;
        }
        if (g_pad_state[side].trig & 0) {
            m->slow++;
            m->slow &= 3;
        }
        if (g_pad_state[side].trig & 2) {
            g_dbgmotion_rot[p->slot].y = (unsigned short)(g_dbgmotion_rot[p->slot].y + 0x2000);
            p->rot.y = g_dbgmotion_rot[p->slot].y;
        }
        if (g_pad_state[side].trig & 8) {
            if (++m->hidden > 2)
                m->hidden = 0;
            if (m->hidden == 2)
                p->visible = 0;
            else
                p->visible = 1;
        }
        dbgmotion_draw_info(m, side);
        if (m->pause) {
            if (g_pad_state[side].trig & 0x200)
                dbgmotion_step_motion(p, m);
        } else {
            if (++m->wait > m->slow) {
                m->wait = 0;
                dbgmotion_step_motion(p, m);
            }
        }
        break;
    }
    testmode_check_exit_combo();
}
