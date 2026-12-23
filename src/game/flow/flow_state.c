/* @unit 0c054114-0c0559bc -macsave=1 -extra=a=400 */
/* Round, match and demo flow: result screens, continue, ending and unlock bookkeeping. */

#define OWN_g_boot_screen_step
#define OWN_g_frame_counter
#define OWN_g_game_state
#define OWN_g_game_work
#define OWN_g_player_win_records
#define OWN_g_players
#include "game/globals.h"

typedef struct {
    signed char m[2]; /* 0x0000 */
    signed char st[2]; /* 0x0002 */
    signed char f4; /* 0x0004 */
    char pad5[0xa - 0x5];
    short timer10; /* 0x000a */
    char padc[0xe - 0xc];
    short timer14; /* 0x000e */
    short timer16; /* 0x0010 */
    char pad12[0x1f - 0x12];
    signed char f31; /* 0x001f */
    char pad20[0x21 - 0x20];
    signed char f33[1]; /* 0x0021 */
    char pad22[0x23 - 0x22];
    signed char winner; /* 0x0023 */
    signed char f36; /* 0x0024 */
    signed char stage; /* 0x0025 */
    char pad26[0x27 - 0x26];
    signed char f39[1]; /* 0x0027 */
    signed char f40; /* 0x0028 */
    char pad29[0x40 - 0x29];
    signed char score[2]; /* 0x0040 */
    signed char f66; /* 0x0042 */
    signed char f67; /* 0x0043 */
    char pad44[0x45 - 0x44];
    signed char f69; /* 0x0045 */
    signed char f70; /* 0x0046 */
    unsigned char f71; /* 0x0047 */
    signed char f72; /* 0x0048 */
    signed char f73; /* 0x0049 */
    char pad4a[0x4c - 0x4a];
    signed char f76; /* 0x004c */
    char pad4d[0x54 - 0x4d];
    signed char f84; /* 0x0054 */
    signed char f85; /* 0x0055 */
    signed char f86; /* 0x0056 */
    char pad57[0x166 - 0x57];
    signed char f166; /* 0x0166 */
    char pad167[0x168 - 0x167];
    short f168; /* 0x0168 */
    signed char f16a; /* 0x016a */
    signed char f16b; /* 0x016b */
    char pad16c[0x16d - 0x16c];
    signed char f16d; /* 0x016d */
    char pad16e[0x16f - 0x16e];
    signed char f16f; /* 0x016f */
} GameStateView;

typedef struct {
    signed char f0;
    signed char f1;
    signed char f2;
    signed char f3;
    signed char f4;
    signed char f5;
    signed char f6;
    signed char f7;
    short f8;
    short mask;
} SaveOptionsView;

typedef struct {
    signed char f0;
    char p1[120 - 1];
} SlotRec;

extern GameStateView g_game_state;
extern GameWork g_game_work;
extern WinRecord g_player_win_records[2];
extern Fighter g_players[2];
extern int g_frame_counter;
extern unsigned char g_boot_screen_step[1];
extern signed char g_start_both_sides;
extern SaveOptionsView g_save_options;
extern SlotRec g_player_slot_records[2];
extern float math_rand_float(void);
extern void obj_release_class(int cls);
extern void pl_place_start_positions(void);
extern void pl_change_state(Fighter *p, int state, int arg);
extern void pl_add_gauge_by_percent(unsigned char);
extern void pl_add_gauge_by_value(unsigned char);
extern void pl_add_gauge_random(void);
extern void pl_set_power_form_off(Fighter *p);
extern int game_poll_start_button_pl(signed char);
extern int game_poll_start_button(void);
extern void bgm_stop_streams(void);
extern void bgm_stop_all(void);
extern void bgm_play_win(void);
extern void bgm_play_demo_01(void);
extern void bgm_play_continue(void);
extern void bgm_play_hen_00(void);
extern void bgm_play_hen_01(void);
extern void bgm_set_volume(int a, int b);
extern void snd_play_se_indexed(int id);
extern void snd_play_char_voice(Fighter *p, int id);
extern void cam_set_priority(int a, int b);
extern void cam_reset_shake(int a, int b, int c, int d);
extern void cam_force_mode(int a, int b, int c);
extern void cam_force_mode_10(int a, char b);
extern void cam_request_mode_04(int, signed char);
extern void cam_request_mode_06(char mode, char who);
extern void ui_disable_hud(void);
extern void ui_fade_start(int a, int b, int c, int d);
extern void fx_spawn_bgm_volume_fader(int channel, int mode, int time, int delay);
extern void fx_spawn_banner_draw(void);
extern void fx_spawn_banner_victory(void);
extern void fx_spawn_banner_perfect(void);
extern void fx_spawn_banner_continue(void);
extern void fx_spawn_banner_continue_count(void);
extern void eyecatch_reset(void);
extern void continue_menu_reset(void);
extern int continue_menu_update(void);
extern void fx_spawn_stage_corner_frame(int k);
extern void fxslot_stop_dim(void);
extern signed char game_get_power_form_side(void);
extern void snd_stop_port(int k);
extern void snd_play_boss_event_se(int k);
extern void menu_go_to_stage_select(void);
extern void item_director_init(void);
extern void game_play_request_omake_page(void);
extern void game_play_request_exit(int k);
extern void game_clear_step_counters(void);
void save_record_character_clear(signed char slot);

#define RAND(n) ((unsigned int)(math_rand_float() * 255.0f) % (n))

int game_is_all_stages_cleared(void)
{
    unsigned char id = g_game_state.f71;

    if (id == 1 || id == 2) {
        if (g_player_win_records[id - 1].level > 8) {
            return 1;
        }
    }
    return 0;
}

void game_clear_round_objects(void)
{
    obj_release_class(2);
    obj_release_class(3);
    obj_release_class(4);
    obj_release_class(5);
    item_director_init();
    fx_spawn_stage_corner_frame(0);
    fx_spawn_stage_corner_frame(1);
}

void game_mode5_select_result(void)
{
    switch (g_game_state.st[0]) {
    case 0:
        g_game_state.st[0]++;
        g_game_state.st[1] = 0;
        ui_disable_hud();
        snd_stop_port(2);
        snd_stop_port(3);
        snd_stop_port(1);
        g_game_state.f76 = 0;
        break;
    }
    g_game_state.m[1]++;
    switch (g_game_state.f39[0] & 0xF0) {
    case 0:
    case 0x20:
        switch (g_game_state.f39[0] & 0x0F) {
        case 1:
        case 2:
            if (g_players[g_game_state.winner].hp != 0xF0) {
                g_game_state.st[0] = 1;
            } else {
                g_game_state.st[0] = 2;
                if (0U) {
                    g_game_state.st[0] = 0;
                }
            }
            g_game_state.st[1] = 0;
            break;
        case 3:
            g_game_state.st[0] = 0;
            g_game_state.st[1] = 0;
            break;
        }
        break;
    case 0x10:
        if (g_game_state.f40 == 1 || g_game_state.f40 == 2) {
            g_game_state.st[0] = 1;
        } else {
            if (0U) {
            }
            g_game_state.st[0] = 99;
        }
        g_game_state.st[1] = 0;
        break;
    }
}

void game_mode5_draw_result(void)
{
    switch (g_game_state.st[1]) {
    case 0:
        g_game_state.st[1]++;
        g_game_state.timer10 = 240;
        fx_spawn_banner_draw();
        pl_change_state(&g_players[0], 21, 3);
        pl_change_state(&g_players[1], 21, 3);
    case 1:
        if (!g_301c) {
            if (0U) {
            }
            if (!game_is_all_stages_cleared() && g_game_state.timer10 <= 60 && g_select_player_mode) {
                g_game_state.f66 = 0;
            }
        }
        if (--g_game_state.timer10 <= 0) {
            g_game_state.st[1]++;
            return;
        }
        switch (g_game_state.f71) {
        case 1:
        case 2:
            game_poll_start_button_pl(g_game_state.f71 - 1);
            break;
        case 0:
        case 3:
        default:
            game_poll_start_button();
            break;
        }
        break;
    default:
        if (g_game_state.f40 == 1 || g_game_state.f40 == 2) {
            g_game_state.st[0] = 1;
        } else {
            if (0U) {
            }
            g_game_state.st[0] = 99;
        }
        g_game_state.st[1] = 0;
        break;
    }
}

void game_mode5_win_pose(void)
{
    int r;

    switch (g_game_state.st[1]) {
    case 0:
        g_game_state.st[1]++;
        g_game_state.timer10 = 240;
        game_clear_round_objects();
        if (g_game_state.f40) {
            bgm_stop_streams();
            bgm_play_win();
        }
        g_players[!g_game_state.winner].visible = 0;
        g_players[g_game_state.winner].pos = k_game_mode5_win_pose_pos[g_game_state.stage];
        g_players[g_game_state.winner].rot.y = k_game_mode5_win_pose_rot[g_game_state.stage];
        g_players[1 - g_game_state.winner].pos.x = g_players[g_game_state.winner].pos.x + -400.0f;
        g_players[1 - g_game_state.winner].pos.z = g_players[g_game_state.winner].pos.z + -400.0f;
        r = RAND(2);
        cam_request_mode_06(k_win_pose_cams[g_players[g_game_state.winner].chara][r][RAND(4)],
                            g_game_state.winner);
        pl_change_state(&g_players[g_game_state.winner], 21, r);
        pl_change_state(&g_players[(signed char)(1 - g_game_state.winner)], 8, 0);
        if (g_game_state.st[0] == 2) {
            snd_play_se_indexed(25);
            fx_spawn_banner_perfect();
        } else {
            snd_play_se_indexed(24);
            fx_spawn_banner_victory();
        }
    case 1:
        if (g_301c) {
        } else if (!game_is_all_stages_cleared() && g_game_state.timer10 <= 60 && g_select_player_mode) {
            g_game_state.f66 = 0;
        }
        if (--g_game_state.timer10 <= 0) {
            if (g_game_state.f40) {
                g_game_state.timer10 = 30;
                fx_spawn_bgm_volume_fader(0, 0, 30, 0);
                g_game_state.st[1]++;
            } else {
                g_game_state.st[1] = 99;
            }
            break;
        }
        switch (g_game_state.f71) {
        case 1:
        case 2:
            game_poll_start_button_pl(g_game_state.f71 - 1);
            break;
        case 0:
        case 3:
        default:
            game_poll_start_button();
            break;
        }
        break;
    case 2:
        if (--g_game_state.timer10 <= 0) {
            g_game_state.st[1]++;
        }
        break;
    default:
        g_game_state.st[0] = 99;
        break;
    }
}

void game_mode5_result_dispatch(void)
{
    switch (g_game_state.st[0]) {
    case 0:
        game_mode5_draw_result();
        break;
    case 1:
    case 2:
        game_mode5_win_pose();
        break;
    default:
        g_game_state.m[1]++;
        g_game_state.st[0] = 0;
        if (!g_301c && !game_is_all_stages_cleared() && g_select_player_mode) {
            g_game_state.f66 = 0;
        }
        break;
    }
}

void game_mode5_continue_menu_start(void)
{
    g_game_state.st[0]++;
    g_game_state.st[1] = 0;
    continue_menu_reset();
}

void game_mode5_continue_menu_step(void)
{
    switch (continue_menu_update()) {
    case 0:
        break;
    case 1:
        g_game_state.f66 = 0;
        g_game_state.f72 = 0;
        g_game_state.f70 = 0;
        g_game_state.f69 = 3;
        g_player_win_records[0].f4c = 1;
        g_player_win_records[1].f4c = 1;
        g_players[1].visible = 0;
        g_players[0].visible = 0;
        break;
    case 2:
    default:
        game_play_request_exit(1);
        break;
    }
}

void game_mode5_continue_menu_dispatch(void)
{
    switch (g_game_state.st[0]) {
    case 0:
        game_mode5_continue_menu_start();
        break;
    case 1:
        game_mode5_continue_menu_step();
        break;
    }
}

void game_flow_select_next(void)
{
    signed char *st;
    char t;

    g_player_win_records[0].f4e = 0;
    g_player_win_records[1].f4e = 0;
    st = &g_game_state.f40;
    if (*st & 15) {
        if (g_start_both_sides) {
            g_game_state.st[0] = 5;
            return;
        }
    }
    if (*st & 15)
        snd_stop_port(4);
    st = (signed char *)&g_game_state.st[0];
    t = g_301c;
    if (0U) {
        *st = 0;
    }
    switch (g_game_state.f40 & 15) {
    case 0:
        *st = 1;
        break;
    case 1:
    case 2:
        if (t == 0) {
            switch (g_game_state.f71) {
            case 0:
            case 3:
                *st = 2;
                break;
            case 1:
            case 2:
                if (g_game_state.f69) {
                    if (g_player_win_records[(unsigned char)(g_game_state.f71 - 1)].level > 8)
                        *st = 4;
                    else if (g_player_win_records[(unsigned char)(g_game_state.f71 - 1)].level == 8)
                        *st = 6;
                    else
                        *st = 3;
                } else {
                    *st = 5;
                }
                break;
            }
        } else {
            *st = 7;
        }
        break;
    case 3:
        if (t != 0) {
            *st = 7;
            break;
        }
        *st = 5;
        break;
    }
    g_game_state.st[1] = 0;
}

void game_flow_to_next_round(void)
{
    g_game_state.m[0] = 2;
    g_game_state.m[1] = 0;
    g_game_state.st[0] = 0;
    g_game_state.f31++;
}

void game_flow_to_vs_select(void)
{
    switch (g_game_state.st[1]) {
    case 0:
        g_game_state.st[1]++;
        bgm_stop_streams();
        g_game_state.timer16 = 31;
        g_game_state.f86 = 1;
        eyecatch_reset();
    case 1:
        if (--g_game_state.timer16 < 0) {
            g_game_state.st[1]++;
        }
        break;
    default:
        menu_go_to_stage_select();
        g_game_state.m[0] = 0;
        g_game_state.m[1] = 0;
        g_game_state.st[0] = 0;
        g_game_state.st[1] = 0;
        break;
    }
}

void game_flow_to_next_stage(void)
{
    switch (g_game_state.st[1]) {
    case 0:
        g_game_state.st[1]++;
        g_game_state.timer16 = 31;
        bgm_stop_streams();
        g_game_state.f86 = 1;
        eyecatch_reset();
    case 1:
        if (--g_game_state.timer16 < 0) {
            g_game_state.st[1]++;
        }
        break;
    default:
        menu_go_to_stage_select();
        g_game_state.m[0] = 0;
        g_game_state.m[1] = 0;
        g_game_state.st[0] = 0;
        g_game_state.st[1] = 0;
        pl_add_gauge_by_percent(g_game_state.f33[0]);
        pl_add_gauge_by_value(g_players[g_game_state.f71 - 1].hp);
        pl_add_gauge_random();
        break;
    }
}

void game_flow_start_ending(void)
{
    signed char *st;

    switch (g_game_state.st[1]) {
    case 0:
        bgm_stop_streams();
        g_game_state.st[1]++;
        g_game_state.timer16 = 31;
        g_game_state.f86 = 1;
        eyecatch_reset();
    case 1:
        if (--g_game_state.timer16 < 0) {
            g_game_state.st[1]++;
        }
        break;
    case 2:
        g_game_state.f85 = g_players[(unsigned char)g_game_state.f69 == 1 ? 0 : 1].chara;
        if (!g_301c && !g_save_clear_off) {
            save_record_character_clear(g_players[(unsigned char)g_game_state.f69 == 1 ? 0 : 1].slot);
        }
        g_game_state.f66 = 1;
        g_boot_screen_step[0] = 8;
        g_game_state.f84 = 1;
        st = &g_game_state.m[0];
        st[0] = st[1] = st[2] = st[3] = 0;
        g_game_state.f69 &= 0xFC;
        g_game_state.f73 = g_game_state.f72;
        g_game_state.f70 = g_game_state.f72 = g_game_state.f69;
        break;
    }
}

void game_flow_to_continue(void)
{
    bgm_stop_streams();
    g_game_state.m[0] = 7;
    g_game_state.m[1] = 0;
    g_game_state.st[0] = 0;
    g_game_state.st[1] = 0;
}

void game_flow_to_boss_event(void)
{
    g_game_state.m[1] = 3;
    g_game_state.st[0] = 0;
    pl_add_gauge_by_percent(g_game_state.f33[0]);
    pl_add_gauge_by_value(g_players[g_game_state.f71 - 1].hp);
    pl_add_gauge_random();
}

void game_flow_to_end_menu(void)
{
    g_game_state.m[1] = 4;
    g_game_state.st[0] = 0;
    g_game_state.st[1] = 0;
}

void game_flow_dispatch(void)
{
    switch (g_game_state.st[0]) {
    case 0:
        game_flow_select_next();
        break;
    case 1:
        game_flow_to_next_round();
        break;
    case 2:
        game_flow_to_vs_select();
        break;
    case 3:
        game_flow_to_next_stage();
        break;
    case 4:
        game_flow_start_ending();
        break;
    case 5:
        game_flow_to_continue();
        break;
    case 6:
        game_flow_to_boss_event();
        break;
    case 7:
        game_flow_to_end_menu();
        break;
    }
}

void game_mode5_boss_transform_scene(void)
{
    signed char who = 2 - g_game_state.f71;

    switch (g_game_state.st[0]) {
    case 0:
        g_game_state.st[0]++;
        g_game_state.st[1] = 0;
        g_game_state.timer14 = 0;
        bgm_play_demo_01();
        pl_change_state(&g_players[who], 42, 0);
        pl_change_state(&g_players[1 - who], 8, 0);
        g_players[who].visible = 1;
        g_players[1 - who].visible = 0;
        g_players[who].pos = k_game_mode5_win_pose_pos[g_game_state.stage];
        g_players[who].rot.y = k_game_mode5_win_pose_rot[g_game_state.stage];
        g_players[1 - who].pos.x = g_players[who].pos.x + -400.0f;
        g_players[1 - who].pos.z = g_players[who].pos.z + -400.0f;
        cam_set_priority(0, 64);
        cam_request_mode_04(3, who);
    case 1:
        g_players[who].visible = 1;
        g_players[1 - who].visible = 0;
        if (g_game_state.timer14 == 300) {
            cam_reset_shake(2, 120, 2, 2);
            snd_play_boss_event_se(4);
        }
        if (g_game_state.timer14 == 420) {
            snd_play_boss_event_se(3);
        }
        if (g_game_state.timer14 == 540) {
            cam_reset_shake(5, 300, 2, 5);
        }
        if (g_game_state.timer14 == 780) {
            snd_play_boss_event_se(6);
        }
        if (game_poll_start_button() == 0) {
            if (++g_game_state.timer14 <= 840) {
                break;
            }
        }
        {
            g_game_state.st[0]++;
            g_game_state.st[1] = 0;
        }
        break;
    case 2:
        switch (g_game_state.st[1]) {
        case 0:
            g_game_state.st[1]++;
            g_game_state.timer14 = 15;
            g_game_state.f66 = 1;
            ui_fade_start(-1, 0, 1, 15);
            fx_spawn_bgm_volume_fader(0, 0, 15, 0);
            break;
        }
        if (!--g_game_state.timer14) {
            g_game_state.st[0]++;
            g_game_state.st[1] = 0;
        }
        break;
    default:;
        if (!(1U)) {
            return;
        } else {
        }
        bgm_stop_all();
        cam_reset_shake(0, 0, 99, 0);
        g_game_state.m[0] = 0;
        g_game_state.m[1] = 0;
        g_game_state.st[0] = 0;
        g_game_state.st[1] = 0;
        return;
    }
}

void game_mode_handler_5(void)
{
    switch (g_game_state.m[1]) {
    case 0:
        game_mode5_select_result();
        break;
    case 1:
        game_mode5_result_dispatch();
        break;
    case 2:
        game_flow_dispatch();
        break;
    case 3:
        game_mode5_boss_transform_scene();
        break;
    case 4:
        game_mode5_continue_menu_dispatch();
        break;
    }
}

void game_mode6_advance_a(void)
{
    g_game_state.m[1]++;
    g_game_state.st[0] = 0;
}

void game_mode6_advance_b(void)
{
    g_game_state.m[1]++;
    g_game_state.st[0] = 0;
}

void game_mode6_return_to_select(void)
{
    switch (g_game_state.st[0]) {
    case 0:
        g_game_state.st[0]++;
        g_game_state.timer14 = 31;
        g_game_state.f86 = 1;
        eyecatch_reset();
    case 1:
        if (--g_game_state.timer14 < 0) {
            g_game_state.st[0]++;
        }
        break;
    default:
        menu_go_to_stage_select();
        g_game_state.m[0] = 0;
        g_game_state.m[1] = 0;
        g_game_state.st[0] = 0;
        g_game_state.st[1] = 0;
        break;
    }
}

void game_mode_handler_6(void)
{
    switch (g_game_state.m[1]) {
    case 0:
        game_mode6_advance_a();
        break;
    case 1:
        game_mode6_advance_b();
        break;
    default:
        game_mode6_return_to_select();
        break;
    }
}

void game_mode7_continue_start(void)
{
    g_game_state.m[1]++;
    g_game_state.st[0] = 0;
    g_game_state.f66 = 0;
    g_game_state.f67 = 0;
    g_player_win_records[0].f4e = 0;
    g_player_win_records[1].f4e = 0;
    ui_disable_hud();
    if (g_game_work.f2d) {
        bgm_play_continue();
        bgm_set_volume(0, 127);
        snd_play_se_indexed(28);
        fx_spawn_banner_continue();
        fx_spawn_banner_continue_count();
    } else {
        g_game_state.m[0] = 8;
        g_game_state.m[1] = 0;
        g_game_state.st[0] = 0;
    }
    if (g_game_work.f36) {
        g_game_state.m[0] = 8;
        g_game_state.m[1] = 0;
        g_game_state.st[0] = 0;
        g_game_state.f66 = 1;
        return;
    }
    switch (g_game_state.f71) {
    case 0:
    case 3:
        g_players[1].visible = 0;
        g_players[0].pos = k_game_mode5_win_pose_pos[g_game_state.stage];
        g_players[0].rot.y = k_game_mode5_win_pose_rot[g_game_state.stage];
        g_players[1].pos.x = g_players[0].pos.x + -400.0f;
        g_players[1].pos.z = g_players[0].pos.z + -400.0f;
        if (g_players[0].f71f3) {
            pl_set_power_form_off(&g_players[0]);
            g_players[0].stones = 0;
        }
        pl_change_state(&g_players[0], 21, 2);
        pl_change_state(&g_players[1], 8, 0);
        if (g_game_work.f2d) {
            cam_force_mode_10(10, 0);
        } else {
            cam_set_priority(0, 64);
            cam_request_mode_04(7, 0);
        }
        break;
    case 1:
    case 2:
        g_players[2 - g_game_state.f71].visible = 0;
        g_players[g_game_state.f71 - 1].visible = 1;
        g_players[g_game_state.f71 - 1].pos = k_game_mode5_win_pose_pos[g_game_state.stage];
        g_players[g_game_state.f71 - 1].rot.y = k_game_mode5_win_pose_rot[g_game_state.stage];
        g_players[2 - g_game_state.f71].pos.x = g_players[g_game_state.f71 - 1].pos.x + -400.0f;
        g_players[2 - g_game_state.f71].pos.z = g_players[g_game_state.f71 - 1].pos.z + -400.0f;
        if (g_players[g_game_state.f71 - 1].f71f3) {
            pl_set_power_form_off(&g_players[g_game_state.f71 - 1]);
            g_players[g_game_state.f71 - 1].stones = 0;
        }
        pl_change_state(&g_players[g_game_state.f71 - 1], 21, 2);
        pl_change_state(&g_players[2 - g_game_state.f71], 8, 0);
        if (g_game_work.f2d) {
            cam_force_mode_10(10, g_game_state.f71 - 1);
        } else {
            cam_set_priority(0, 64);
            cam_request_mode_04(7, g_game_state.f71 - 1);
        }
        break;
    }
}

void game_mode7_continue_countdown(void)
{
    if (g_player_win_records[0].count[0] == g_player_win_records[1].count[0]) {
        if (g_player_win_records[0].count[1] < g_player_win_records[1].count[1]) {
            g_game_state.score[0] = g_player_win_records[1].count[0];
            g_game_state.score[1] = g_player_win_records[1].count[1];
        } else {
            g_game_state.score[0] = g_player_win_records[0].count[0];
            g_game_state.score[1] = g_player_win_records[0].count[1];
        }
    } else {
        if (g_player_win_records[0].count[0] < g_player_win_records[1].count[0]) {
            g_game_state.score[0] = g_player_win_records[1].count[0];
            g_game_state.score[1] = g_player_win_records[1].count[1];
        } else {
            g_game_state.score[0] = g_player_win_records[0].count[0];
            g_game_state.score[1] = g_player_win_records[0].count[1];
        }
    }
    switch (g_game_state.st[0]) {
    case 0:
        if (g_game_state.score[0] <= 8) {
            g_game_state.st[0]++;
            switch (g_game_state.f71) {
            case 0:
            case 3:
                snd_play_char_voice(&g_players[0], 21);
                break;
            case 1:
            case 2:
                snd_play_char_voice(&g_players[g_game_state.f71 - 1], 21);
                break;
            }
        }
        break;
    case 1:
        break;
    }
    if (g_game_state.score[0] <= 0 && g_game_state.score[1] <= 0) {
        g_game_state.m[1]++;
        g_game_state.st[0] = 0;
    }
}

void game_mode_handler_7(void)
{
    switch (g_game_state.m[1]) {
    case 0:
        game_mode7_continue_start();
        break;
    case 1:
        game_mode7_continue_countdown();
        break;
    default:
        g_game_state.m[0]++;
        g_game_state.m[1] = 0;
        g_game_state.st[0] = 0;
        g_game_state.st[1] = 0;
        break;
    }
}

void game_mode_handler_8(void)
{
    g_boot_screen_step[0] = 6;
    game_clear_step_counters();
}

void game_start_ranking_win_pose(char side)
{
    int pick;

    g_game_state.m[0] = 9;
    g_game_state.m[1] = 0;
    g_game_state.st[0] = 0;
    g_game_state.st[1] = 0;
    g_game_state.f4 = 0;
    obj_release_class(1);
    obj_release_class(2);
    obj_release_class(3);
    obj_release_class(4);
    obj_release_class(5);
    pl_place_start_positions();
    fx_spawn_stage_corner_frame(0);
    fx_spawn_stage_corner_frame(1);
    item_director_init();
    fxslot_stop_dim();
    g_game_state.f16b = 0;
    g_game_state.f36 = 0;
    g_game_state.f166 = 0;
    g_game_state.f76 = 0;
    g_game_state.f168 = 0;
    g_game_state.winner = side;
    g_players[1 - g_game_state.winner].visible = 0;
    g_players[g_game_state.winner].pos = k_game_mode5_win_pose_pos[g_game_state.stage];
    g_players[g_game_state.winner].rot.y = k_game_mode5_win_pose_rot[g_game_state.stage];
    g_players[1 - g_game_state.winner].pos.x = g_players[g_game_state.winner].pos.x + -400.0f;
    g_players[1 - g_game_state.winner].pos.z = g_players[g_game_state.winner].pos.z + -400.0f;
    pick = (unsigned int)(math_rand_float() * 255.0f) % 2;
    cam_reset_shake(0, 0, 99, 0);
    cam_force_mode(0, 0, 64);
    if (0U)
        pick = 0;
    cam_request_mode_06(
        k_win_pose_cams[g_players[side].chara][pick][(unsigned int)(math_rand_float() * 255.0f) % 4],
        side = g_game_state.winner);
    pl_change_state(&g_players[g_game_state.winner], 21, pick);
    pl_change_state(&g_players[(char)(1 - g_game_state.winner)], 8, 0);
}

int game_mode_handler_9(void)
{
    g_players[1 - g_game_state.winner].visible = 0;
    return 0;
}

void game_frame_noop_hook(void)
{
}

void pl_update_health_bar(Fighter *p)
{
    if (--(*(unsigned char *)&p->hp_regen_timer) <= 0) {
        if (p->hp + 1 < p->hp_ref + 1) {
            p->hp++;
            p->hp_regen_timer = 40;
        }
    }
    if (!(g_frame_counter & 1)) {
        if (p->hp_display + 1 > p->hp_ref + 1) {
            p->hp_display--;
        }
    }
}

void pl_update_health_bars_both(void)
{
    pl_update_health_bar(&g_players[0]);
    pl_update_health_bar(&g_players[1]);
}

int game_is_battle_active(void)
{
    if (g_game_state.m[0] == 3 && g_game_state.m[1] == 0) {
        return 1;
    }
    return 0;
}

int game_should_end_effects(void)
{
    GameStateView *g = &g_game_state;
    int mode = g->m[0];

    if (mode == 5 || mode == 9) {
        g->f16d = 1;
    }
    return g->f16d;
}

int game_is_win_pose_over(void)
{
    if (g_game_state.m[0] == 5 && g_game_state.m[1] <= 1) {
        return 0;
    }
    return 1;
}

int game_is_boss_event_active(void)
{
    if (g_game_state.m[0] == 5 && g_game_state.m[1] == 3) {
        g_game_state.f16f = 1;
    }
    return g_game_state.f16f;
}

int game_is_any_player_down(void)
{
    if (g_players[0].hp < 0 || g_players[1].hp < 0) {
        return 1;
    }
    return 0;
}

void game_update_power_form_bgm(void)
{
    if (g_power_form_bgm_off != 0) {
        return;
    }
    switch (g_game_state.f16a) {
    case 0:
        if ((g_power_form_side = game_get_power_form_side()) != 0) {
            g_game_state.f16a = 1;
            bgm_set_volume(0, 0);
            if (g_players[g_power_form_side - 1].chara >= 9) {
                bgm_play_hen_01();
            } else {
                bgm_play_hen_00();
            }
        }
        break;
    case 1:
        if (g_power_form_side != game_get_power_form_side()) {
            g_game_state.f16a = 0;
            if (!game_get_power_form_side()) {
                fx_spawn_bgm_volume_fader(1, 0, 30, 0);
                fx_spawn_bgm_volume_fader(0, 1, 30, 0);
            }
        }
        break;
    }
}

int save_unlock_set0_by_clear_count(int n)
{
    int old;
    int ret = 0;

    old = g_save_options.f0;
    if (g_save_options.f0 < 4 && n >= 4) {
        g_save_options.f0 = 4;
    }
    if (g_save_options.f0 < 3 && n >= 3) {
        g_save_options.f0 = 3;
    }
    if (g_save_options.f0 < 2 && n >= 2) {
        g_save_options.f0 = 2;
    }
    if (g_save_options.f0 < 1 && n >= 1) {
        g_save_options.f0 = 1;
    }
    if (old != g_save_options.f0) {
        ret = 1;
    }
    return ret;
}

int save_unlock_set2_by_clear_count(int n)
{
    int old;
    int ret = 0;

    old = g_save_options.f2;
    if (g_save_options.f2 < 3 && n >= 7) {
        g_save_options.f2 = 3;
    }
    if (g_save_options.f2 < 2 && n >= 6) {
        g_save_options.f2 = 2;
    }
    if (g_save_options.f2 < 1 && n >= 5) {
        g_save_options.f2 = 1;
    }
    if (old != g_save_options.f2) {
        ret = 1;
    }
    return ret;
}

int save_unlock_set1_by_clears(int n, int slot)
{
    int old;
    int ret = 0;

    old = g_save_options.f1;
    if (g_save_options.f1 < 1 && n >= 8) {
        g_save_options.f1 = 1;
    }
    if (g_save_options.f1 < 2 && (g_save_options.mask & 0x100)) {
        g_save_options.f1 = 2;
    }
    if (g_save_options.f1 < 3 && (g_save_options.mask & 0x200) && g_player_slot_records[slot].f0 == 0) {
        g_save_options.f1 = 3;
    }
    if (old != g_save_options.f1) {
        ret = 1;
    }
    return ret;
}

int save_unlock_set3_4_by_character(void)
{
    int old3;
    int old4;
    int ret = 0;

    old3 = g_save_options.f3;
    old4 = g_save_options.f4;
    if (g_save_options.f3 < 1 && (g_save_options.mask & 0x100)) {
        g_save_options.f3 = 1;
    }
    if (g_save_options.f4 < 1 && (g_save_options.mask & 0x200)) {
        g_save_options.f4 = 1;
    }
    if (old3 != g_save_options.f3) {
        ret = 1;
    }
    if (old4 != g_save_options.f4) {
        ret = 1;
    }
    return ret;
}

void save_record_character_clear(signed char slot)
{
    int count = 0;
    int changed = 0;
    int i;
    int old_mask;
    int ch;

    ch = g_players[slot].chara;
    old_mask = g_save_options.mask;
    g_save_options.mask |= 1 << ch;
    if (old_mask != g_save_options.mask) {
        changed = 1;
    }
    for (i = 0; i < 10; i++) {
        if (g_save_options.mask & (1 << i)) {
            count++;
        }
    }
    if (count != 0) {
        g_save_options.f5 = 1;
    }
    changed |= save_unlock_set0_by_clear_count(count);
    changed |= save_unlock_set2_by_clear_count(count);
    changed |= save_unlock_set1_by_clears(count, slot);
    changed |= save_unlock_set3_4_by_character();
    g_save_options.f7 = 1;
    if (changed) {
        game_play_request_omake_page();
    }
}
