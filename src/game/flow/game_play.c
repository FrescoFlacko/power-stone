/* @unit 0c0d46e4-0c0d54c0 -macsave=1 -extra=a=400 */
/* Game flow: default rankings, pause, join-in, the in-game state machine and its world tick. */
#define OWN_g_boot_screen_step
#define OWN_g_frame_counter
#define OWN_g_game_state
#define OWN_g_game_work
#define OWN_g_pad_state
#define OWN_g_player_win_records
#define OWN_g_players
#include "game/globals.h"

typedef struct {
    unsigned char m[4]; /* 0x000: mode, sub-mode, argument */
    struct {
        unsigned char a[10];
    } st; /* 0x004: match state, step, ... */
    char p00e[2];
    short wait; /* 0x010 */
    short timer; /* 0x012 */
    char p014[0x3c - 0x14];
    unsigned int play_time[4]; /* 0x03C */
    char p04c[0x12b - 0x4c];
    signed char f12b; /* 0x12B */
    char p12c[2];
    signed char f12e; /* 0x12E */
    char p12f[0x13c - 0x12f];
    signed char f13c; /* 0x13C */
    char p13d[0x148 - 0x13d];
    int paused; /* 0x148 */
} GameWorkView;

typedef struct {
    signed char c[4];
} RankName;

typedef struct {
    signed char st[37]; /* 0x000 */
    signed char f25; /* 0x025 */
    char p26[66 - 38];
    signed char f42; /* 0x042 */
    char p43;
    signed char f44; /* 0x044 */
    signed char side_mask; /* 0x045 */
    signed char prev_mask; /* 0x046 */
    char p47;
    signed char f48; /* 0x048 */
    signed char f49; /* 0x049 */
    signed char f4a; /* 0x04A */
    char p4b[84 - 75];
    signed char f54; /* 0x054 */
    char p55[97 - 85];
    RankName time_name[10]; /* 0x061 */
    char p89;
    short time[10][3]; /* 0x08A */
    char pc6[298 - 198];
    RankName win_name[10]; /* 0x12A */
    short win[10]; /* 0x152 */
    char p166[0x171 - 0x166];
    char f171; /* 0x171 */
    char f172; /* 0x172 */
    char p173;
} GameStateView;

typedef struct {
    int m[2]; /* now, last frame */
    int lost, found; /* pads unplugged / plugged in since the last frame */
} PadMask;

extern GameWorkView g_game_work;
extern WinRecord g_player_win_records[2];
extern GameStateView g_game_state;
extern SaveOptions g_save_options;
extern PadState g_pad_state[2];
extern PadMask g_game_play_pad_mask;
extern unsigned char g_boot_screen_step[];
typedef struct {
    int v;
} FC;
extern FC g_frame_counter;
extern unsigned int g_screen_fade_rgb[];
extern Fighter g_players[2];
extern void *memset(void *, int, unsigned int);
extern int sprintf(char *, const char *, ...);
extern float ui_get_text_y_offset(void);
extern void ui_draw_text_stub(char *, float, float, int, float, float);
extern void dbg_print_at(char *s, float x, float y, int layer, float w, float h);
extern void vib_stop_all(void);
extern void bgm_duck(void);
extern void bgm_unduck(void);
extern void snd_play_side_se(int, int);
extern void game_reset_objects(void);
extern void thunk_hit_load_object_table(void);
extern void cam_init_records(void);
extern void ui_draw_challenger_info(void);
extern void cam_update_view_matrices(void);
extern void fxslot_update_all(void);
extern void game_frame_noop_hook(void);
extern int game_is_battle_active(void);
extern void game_draw_frame(void);
extern void pause_menu_init(char);
extern int pause_menu_update(void);
extern void pause_pad_lost_reset(void);
extern void pause_pad_lost_update(void);
extern void game_request_exit(int);
extern void menu_option_open_page(char);
extern void ending_main(void);
extern void ending_scene_main(void);
extern int eyecatch_update(void);
extern void menu_scene1_update(void);
extern void menu_player_select_scene_update(void);
extern void menu_stage_select_scene_update(void);
extern void game_frame_update(void);
extern void ui_fade_reset(void);
extern void bgm_stop_streams(void);
extern void bgm_play_game_over(void);
extern void fx_spawn_banner_the_end(void);
extern void game_update_fighters(void);
extern void item_director_tick(void);
extern void pl_build_model_matrix(Fighter *);
extern void hit_world_step(void);
extern void pl_sway_update(Fighter *);
extern void obj_update_matrices_displaced(int);
extern void stage_update_object_culling(void);
extern void fxslot_stop_dim(void);
extern void fxslot_start_long_dim(void);
extern void fxslot_stop_long_dim(void);
extern void obj_update_matrices_class(int);
extern void bgm_stop_all(void);
extern void bgm_play_here(void);
extern void snd_play_se_indexed(int);
extern void fx_spawn_banner_new_challenger(void);
extern void cam_reset_shake(int, int, int, int);
extern void obj_tick_class(int);
void game_play_dispatch_state(void);
void game_play_state_00(void);
void game_play_state_01(void);
void game_play_state_02(void);
void game_play_state_03(void);
void game_play_state_04(void);
void game_play_state_05(void);
void game_play_state_06(void);
void game_play_state_07(void);
void game_play_state_10_noop(void);
void game_count_play_time(void);
void game_clear_omake_mode_flags(void);
void game_world_tick(void);

void rank_init_default_entries(void)
{
    int i;

    for (i = 0; i < 10; i++) {
        g_game_state.time_name[i].c[0] = 'C';
        g_game_state.time_name[i].c[1] = 'A';
        g_game_state.time_name[i].c[2] = 'P';
        g_game_state.time[i][0] = 30;
        g_game_state.time[i][1] = 0;
        g_game_state.time[i][2] = 0;
        g_game_state.win_name[i].c[0] = 'C';
        g_game_state.win_name[i].c[1] = 'A';
        g_game_state.win_name[i].c[2] = 'P';
        g_game_state.win[i] = 2;
    }
}

void savedata_reset_default(void)
{
    memset(&g_game_state, 0, sizeof(GameStateView));
    rank_init_default_entries();
}

int game_get_omake_mode(void)
{
    if (g_save_options.option[4])
        return 1;
    else if (g_save_options.option[5])
        return 2;
    return 0;
}

void ui_draw_win_count(int id)
{
    WinRecord *r = &g_player_win_records[id];

    if (r->streak > 1)
        sprintf(g_dbg_text_buf, !r->side ? k_fmt_d_wins_a : k_fmt_d_wins_b, r->streak);
    else
        sprintf(g_dbg_text_buf, !r->side ? k_fmt_d_win_a : k_fmt_d_win_b, r->streak);
    ui_draw_text_stub(g_dbg_text_buf, (r->side * 19 + 1) * 16.0f, ui_get_text_y_offset() + 16.0f, 0, 1.0f,
                      1.0f);
}

void ui_draw_win_counts_both(void)
{
    ui_draw_win_count(0);
    ui_draw_win_count(1);
}

void game_play_request_omake_page(void)
{
    g_omake_page_requested = 1;
}

int input_get_active_pads_mask(void)
{
    if (g_pad_state[0].connected && g_pad_state[1].connected)
        return 3;
    if (g_pad_state[0].connected)
        return 1;
    if (g_pad_state[1].connected)
        return 2;
    return 0;
}

int input_get_start_pressed_pad(void)
{
    if (g_pad_state[0].trig & 8)
        return 1;
    else if (g_pad_state[1].trig & 8)
        return 2;
    return 0;
}

void game_pause_vibration_and_music(void)
{
    vib_stop_all();
    bgm_duck();
}

void thunk_bgm_unduck(void)
{
    bgm_unduck();
}

void game_play_request_exit(int sub)
{
    g_game_work.m[0] = 4;
    g_game_work.m[1] = 0;
    g_game_work.st.a[1] = sub;
}

void game_play_step(void)
{
    int *now = &g_game_play_pad_mask.m[0];
    int *prev = &g_game_play_pad_mask.m[1];
    int mask;
    int n;

    *prev = *now;
    *now = input_get_active_pads_mask();
    if (0U) {
        snd_play_side_se(0, 77);
    }
    g_game_play_pad_mask.lost = *now & ~*prev;
    g_game_play_pad_mask.found = *prev & ~*now;
    mask = (unsigned char)g_game_state.side_mask;
    switch (g_game_work.m[0]) {
    case 0:
        g_game_work.m[0] = 1;
        g_game_work.st.a[0] = g_game_work.st.a[1] = g_game_work.st.a[2] = g_game_work.st.a[3] =
            g_game_work.st.a[4] = g_game_work.st.a[5] = g_game_work.st.a[6] = g_game_work.st.a[7] =
                g_game_work.st.a[8] = g_game_work.st.a[9] = 0;
        g_game_state.f49 = 0;
        g_game_state.f48 = 0;
        g_game_state.f25 = 0;
        game_reset_objects();
        thunk_hit_load_object_table();
        cam_init_records();
        g_omake_page_requested = 0;
        /* fall through */
    case 1:
        if (!g_game_work.f12b) {
            if (!g_game_work.f12e) {
                if (!g_game_work.f13c)
                    ui_draw_challenger_info();
                else
                    ui_draw_win_counts_both();
                game_play_dispatch_state();
                cam_update_view_matrices();
                fxslot_update_all();
                game_frame_noop_hook();
            }
        }
        g_game_work.paused = 0;
        if (g_game_work.st.a[0] == 4 && game_is_battle_active() &&
            (g_select_player_mode & g_game_play_pad_mask.m[0]) != g_select_player_mode) {
            g_game_work.m[0] = 3;
            g_game_work.m[1] = 0;
            game_pause_vibration_and_music();
        } else {
            n = input_get_start_pressed_pad();
            if (((unsigned char)g_game_state.side_mask & n) && g_boot_screen_step[0] == 4 &&
                game_is_battle_active()) {
                g_game_work.m[0]++;
                g_game_work.m[1] = 0;
                g_game_work.m[2] = n;
                game_pause_vibration_and_music();
            }
        }
        game_draw_frame();
        return;
    case 2:
        mask = (unsigned char)g_game_state.side_mask;
        if (0U) {
            prev = 0;
        }
        if ((g_game_play_pad_mask.m[0] & mask) != mask) {
            g_game_work.m[0] = 3;
            g_game_work.m[1] = 0;
        } else {
            switch (g_game_work.m[1]) {
            case 0:
                g_game_work.m[1]++;
                snd_play_side_se(0, 77);
                pause_menu_init(g_game_work.m[2] - 1 ? 1 : 0);
                g_game_work.paused = 1;
                break;
            }
            if (0U) {
                n++;
            }
            switch (pause_menu_update()) {
            case 0:
                break;
            case 1:
                g_game_work.m[0]--;
                g_game_work.m[1] = 0;
                thunk_bgm_unduck();
                if (0U) {
                }
                snd_play_side_se(0, 77);
                break;
            case 2:
                game_play_request_exit(1);
                break;
            }
        }
        fxslot_update_all();
        game_draw_frame();
        break;
    case 3:
        switch (g_game_work.m[1]) {
        case 0:
            g_game_work.m[1]++;
            snd_play_side_se(0, 77);
            pause_pad_lost_reset();
            g_game_work.paused = 1;
            /* fall through */
        case 1:
            g_game_work.m[1]++;
            g_game_work.timer = g_game_work.wait = 0;
            /* fall through */
        case 2:
            if (++g_game_work.wait >= 30)
                g_game_work.m[1]++;
            if (g_game_work.st.a[0] == 4 && game_is_battle_active() &&
                (g_select_player_mode & g_game_play_pad_mask.m[0]) != g_select_player_mode)
                g_game_work.m[1] = 1;
            if (g_game_play_pad_mask.lost) {
                if ((g_game_play_pad_mask.lost & (unsigned char)g_game_state.side_mask) == 3)
                    g_game_work.m[2] = 1;
                else
                    g_game_work.m[2] = g_game_state.side_mask & g_game_play_pad_mask.lost;
            }
            break;
        default:
            if ((g_game_play_pad_mask.m[0] & mask) == mask) {
                g_game_work.m[0]--;
                g_game_work.m[1] = 0;
                if (g_game_play_pad_mask.lost) {
                    if ((g_game_play_pad_mask.lost & (unsigned char)g_game_state.side_mask) == 3)
                        g_game_work.m[2] = 1;
                    else
                        g_game_work.m[2] = g_game_state.side_mask & g_game_play_pad_mask.lost;
                }
            }
            break;
        }
        pause_pad_lost_update();
        fxslot_update_all();
        game_draw_frame();
        break;
    default:
        switch (g_game_work.m[1]) {
        case 0:
            g_game_work.m[1]++;
            break;
        case 1:
            g_game_work.m[1]++;
            break;
        default:
            switch (g_game_work.st.a[1]) {
            case 0:
            case 1:
            case 2:
                game_request_exit(g_game_work.st.a[1]);
                break;
            case 3:
                n = game_get_omake_mode();
                game_request_exit(1);
                menu_option_open_page(n - 1);
                break;
            }
            break;
        }
        break;
    }
}

void game_check_player_join(void)
{
    unsigned char prev = g_game_state.prev_mask;
    unsigned int now = (unsigned char)g_game_state.side_mask;

    if ((now & ~prev) && g_game_state.f42 == 0 && g_boot_screen_step[0] >= 1) {
        if (0U) {
            g_game_state.f42 = g_game_state.side_mask;
        }
        if (0U) {
            g_select_player_mode++;
        }
        if (!prev && g_select_player_mode) {
            switch (now) {
            case 1:
            case 2:
                if (g_player_win_records[(unsigned char)(g_game_state.side_mask - 1)].f4c) {
                    g_game_work.st.a[0] = 2;
                    g_game_work.st.a[1] = 1;
                } else {
                    g_game_work.st.a[0] = 1;
                    g_game_work.st.a[1] = 0;
                }
                break;
            case 0:
            case 3:
                g_game_work.st.a[0] = 2;
                g_game_work.st.a[1] = 1;
                break;
            }
        } else if (g_game_work.st.a[0] > 2 ||
                   g_game_work.st.a[0] == 2 && g_game_work.st.a[1] >= 3) {
            g_game_work.st.a[0] = 7;
            g_game_state.f4a = g_game_state.prev_mask ^ 3;
            g_game_work.st.a[1] = 0;
        }
        g_game_state.prev_mask = g_game_state.side_mask;
    }
}

void game_play_dispatch_state(void)
{
    game_check_player_join();
    switch (g_boot_screen_step[0]) {
    case 0:
        game_play_state_00();
        break;
    case 1:
        game_play_state_01();
        break;
    case 2:
        game_play_state_02();
        break;
    case 3:
        game_play_state_03();
        break;
    case 4:
        game_play_state_04();
        break;
    case 5:
        game_play_state_05();
        break;
    case 6:
        game_play_state_06();
        break;
    case 7:
        game_play_state_07();
        break;
    case 8:
        ending_main();
        break;
    case 9:
        ending_scene_main();
        break;
    case 10:
        game_play_state_10_noop();
        break;
    }
    eyecatch_update();
    game_count_play_time();
}

void game_play_state_00(void)
{
    game_reset_objects();
    g_boot_screen_step[0] = 1;
    g_game_state.f42 = 0;
    g_game_state.f44 = 0;
    g_game_state.f54 = 0;
    game_clear_omake_mode_flags();
    g_screen_fade_rgb[0] = g_screen_fade_rgb[1] = g_screen_fade_rgb[2] = 0;
}

void game_play_state_01(void)
{
    game_clear_omake_mode_flags();
    menu_scene1_update();
    obj_tick_class(5);
    obj_update_matrices_class(5);
    obj_tick_class(6);
    obj_update_matrices_class(6);
}

void game_play_state_02(void)
{
    game_clear_omake_mode_flags();
    menu_player_select_scene_update();
    obj_tick_class(5);
    obj_update_matrices_class(5);
    obj_tick_class(6);
    obj_update_matrices_class(6);
}

void game_play_state_03(void)
{
    game_clear_omake_mode_flags();
    menu_stage_select_scene_update();
    obj_tick_class(5);
    obj_update_matrices_class(5);
    obj_tick_class(6);
    obj_update_matrices_class(6);
}

void game_play_state_04(void)
{
    game_clear_omake_mode_flags();
    if (!g_301c)
        g_game_state.f171 = g_save_options.option[4] ? 1 : 0;
    else
        g_game_state.f172 = g_save_options.option[5] ? 1 : 0;
    game_frame_update();
}

void game_play_state_05(void)
{
    game_clear_omake_mode_flags();
    g_game_work.st.a[0] = 6;
    g_game_work.st.a[1] = 0;
}

void game_play_start_game_over(void)
{
    game_clear_omake_mode_flags();
    g_game_work.st.a[1]++;
    g_game_work.st.a[2] = 0;
    ui_fade_reset();
    bgm_stop_streams();
    bgm_play_game_over();
    snd_play_se_indexed(30);
    if (g_the_end_banner_off == 0)
        fx_spawn_banner_the_end();
}

void game_play_game_over_update(void)
{
    unsigned char *ps = &g_game_work.st.a[2];
    short *t;

    switch (*ps) {
    case 0:
        (*ps)++;
        g_game_work.timer = 300;
        g_entry_blocked = 1;
        /* fall through */
    case 1:
        t = &g_game_work.timer;
        if (*t)
            (*t)--;
        if (g_game_work.timer <= 0 &&
            (g_player_win_records[0].f01[0] > 4 || g_player_win_records[0].f01[0] <= 1) &&
            (g_player_win_records[1].f01[0] > 4 || g_player_win_records[1].f01[0] <= 1)) {
            if (g_omake_page_requested != 0) {
                game_play_request_exit(2);
                g_omake_page_requested = 0;
            } else {
                game_play_request_exit(game_get_omake_mode() ? 3 : 0);
            }
        }
        break;
    }
}

void game_world_tick(void)
{
    g_frame_counter.v++;
    game_update_fighters();
    item_director_tick();
    obj_tick_class(2);
    obj_tick_class(3);
    obj_tick_class(4);
    obj_tick_class(1);
    pl_build_model_matrix(&g_players[0]);
    pl_build_model_matrix(&g_players[1]);
    obj_update_matrices_class(2);
    obj_update_matrices_class(3);
    obj_update_matrices_class(4);
    obj_update_matrices_class(1);
    hit_world_step();
    pl_build_model_matrix(&g_players[0]);
    pl_build_model_matrix(&g_players[1]);
    pl_sway_update(&g_players[0]);
    pl_sway_update(&g_players[1]);
    obj_update_matrices_displaced(2);
    obj_update_matrices_displaced(3);
    obj_update_matrices_displaced(4);
    obj_update_matrices_displaced(1);
    obj_tick_class(5);
    obj_tick_class(7);
    obj_update_matrices_class(5);
    obj_update_matrices_class(7);
    obj_tick_class(6);
    obj_update_matrices_class(6);
    stage_update_object_culling();
}

void game_play_state_06(void)
{
    switch (g_game_over_step[0]) {
    case 0:
        game_play_start_game_over();
        break;
    case 1:
        game_play_game_over_update();
        break;
    }
    game_world_tick();
}

int game_play_is_state_07(void)
{
    return g_boot_screen_step[0] == 7 ? 1 : 0;
}

void game_play_state_07_start(void)
{
    g_game_work.st.a[1]++;
    g_game_work.st.a[2] = 0;
    game_clear_omake_mode_flags();
    fxslot_stop_dim();
    bgm_stop_all();
    bgm_play_here();
    snd_play_se_indexed(29);
    fx_spawn_banner_new_challenger();
    g_player_win_records[0].f4e = 0;
    g_player_win_records[1].f4e = 0;
    fxslot_start_long_dim();
    cam_reset_shake(0, 0, 99, 0);
}

void game_play_state_07_wait(void)
{
    unsigned char *ps = &g_game_work.st.a[2];

    switch (*ps) {
    case 0:
        (*ps)++;
        g_game_work.timer = 100;
    case 1:
        if (--g_game_work.timer <= 0) {
            g_game_work.st.a[0] = 2;
            g_game_work.st.a[1] = 1;
            g_game_work.st.a[2] = g_game_work.st.a[3] = 0;
            fxslot_stop_long_dim();
        }
        break;
    }
    obj_tick_class(6);
    obj_update_matrices_class(6);
}

void game_play_state_07(void)
{
    switch (g_game_work.st.a[1]) {
    case 0:
        game_play_state_07_start();
        break;
    case 1:
        game_play_state_07_wait();
        break;
    }
}

void game_clear_step_counters(void)
{
    int i;

    for (i = 0; i < 10; i++) {
        g_game_state.st[i] = 0;
    }
}

void game_play_state_10_noop(void)
{
}

void dbg_print_play_records(void)
{
    short t[3];
    int mode = g_select_player_mode;
    int id = mode - 1;
    float y;

    if (mode == 1 || mode == 2) {
        t[0] = g_player_win_records[id].time[0][0];
        t[1] = g_player_win_records[id].time[0][1];
        t[2] = g_player_win_records[id].time[0][2];
        t[2] += g_player_win_records[id].time[1][2];
        if (t[2] >= 60) {
            t[2] -= 60;
            t[1]++;
        }
        t[1] += g_player_win_records[id].time[1][1];
        if (t[1] >= 60) {
            t[1] -= 60;
            t[0]++;
        }
        t[0] += g_player_win_records[id].time[1][0];
        sprintf(g_dbg_text_buf, k_fmt_play_record_2d, t[0]);
        dbg_print_at(g_dbg_text_buf, 240.0f, 40.0f, 7, 8.0f, 8.0f);
        if (0U)
            if (y > 40.0f)
                mode = 0;
        dbg_print_at(k_txt_play_record_comma, 256.0f, 40.0f, 7, 8.0f, 8.0f);
        sprintf(g_dbg_text_buf, k_fmt_play_record_2d, t[1]);
        dbg_print_at(g_dbg_text_buf, 264.0f, 40.0f, 7, 8.0f, 8.0f);
        dbg_print_at(k_txt_play_record_comma, 280.0f, 40.0f, 7, 8.0f, 8.0f);
        sprintf(g_dbg_text_buf, k_fmt_play_record_2d, t[2]);
        dbg_print_at(g_dbg_text_buf, 288.0f, 40.0f, 7, 8.0f, 8.0f);
    }
}

void game_count_play_time(void)
{
    g_game_work.play_time[3]++;
    if (g_game_work.play_time[3] > 60) {
        g_game_work.play_time[2]++;
        g_game_work.play_time[3] = 0;
    }
    if (g_game_work.play_time[2] > 60) {
        g_game_work.play_time[1]++;
        g_game_work.play_time[2] = 0;
    }
    if (g_game_work.play_time[1] > 60) {
        g_game_work.play_time[0]++;
        g_game_work.play_time[1] = 0;
    }
}

void game_clear_omake_mode_flags(void)
{
    g_game_state.f172 = 0;
    g_game_state.f171 = 0;
}
