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
#include "../include/ps1_constants.h"
#include "../include/ps1_ui_constants.h"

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
    signed char stage; /* 0x025 */
    char p26[66 - 38];
    signed char join_locked; /* 0x042 */
    char p43;
    signed char f44; /* 0x044 */
    signed char vs_mode; /* 0x045 */
    signed char prev_mask; /* 0x046 */
    char p47;
    signed char last_vs_mode; /* 0x048 */
    signed char older_vs_mode; /* 0x049 */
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
    int appeared, gone; /* pads plugged in / unplugged since the last frame */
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

/* Fills the time and win rankings with the name CAP. */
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

/* Clears the match state and the rankings. */
void savedata_reset_default(void)
{
    memset(&g_game_state, 0, sizeof(GameStateView));
    rank_init_default_entries();
}

/* Returns the active extra game mode (1, 2 or 0) */
int game_get_omake_mode(void)
{
    if (g_save_options.option[4])
        return 1;
    else if (g_save_options.option[5])
        return 2;
    return 0;
}

/* Prints the wins in a row on the player's side. */
void ui_draw_win_count(int id)
{
    WinRecord *record = &g_player_win_records[id];

    if (record->streak > 1)
        sprintf(g_dbg_text_buf, !record->side ? k_fmt_d_wins_a : k_fmt_d_wins_b, record->streak);
    else
        sprintf(g_dbg_text_buf, !record->side ? k_fmt_d_win_a : k_fmt_d_win_b, record->streak);
    ui_draw_text_stub(g_dbg_text_buf, (record->side * 19 + 1) * 16.0f,
                      ui_get_text_y_offset() + 16.0f, 0, 1.0f, 1.0f);
}

/* Prints them for both sides. */
void ui_draw_win_counts_both(void)
{
    ui_draw_win_count(0);
    ui_draw_win_count(1);
}

/* Requests the extras page (new unlocks) after the game over screen */
void game_play_request_omake_page(void)
{
    g_omake_page_requested = 1;
}

/* Ports with a pad: bit 0 player 1, bit 1 player 2. */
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

/* Port on which Start was pressed, 0 for none. */
int input_get_start_pressed_pad(void)
{
    if (g_pad_state[0].trig & BTN_START)
        return 1;
    else if (g_pad_state[1].trig & BTN_START)
        return 2;
    return 0;
}

/* Stops the vibration and lowers the music for the pause */
void game_pause_vibration_and_music(void)
{
    vib_stop_all();
    bgm_duck();
}

/* Jump thunk to `bgm_unduck` */
void thunk_bgm_unduck(void)
{
    bgm_unduck();
}

/* Leaves the play state with a next scene number */
void game_play_request_exit(int sub)
{
    g_game_work.m[0] = 4;
    g_game_work.m[1] = 0;
    g_game_work.st.a[1] = sub;
}

/* Main step of the game, once per frame. It first compares the connected pads with those of the last frame. m[0]
   is the state: 0 sets everything up, 1 plays, 2 is paused, 3 waits because a player's pad was pulled out, the
   rest leaves the game. In state 1 the play screen runs (game_play_dispatch_state) before cameras, lights and
   drawing. Start or a missing pad stops only a fight that is running. In state 3 the missing pads must be back for
   30 frames before the pause menu returns. */
void game_play_step(void)
{
    int *now = &g_game_play_pad_mask.m[0];
    int *prev = &g_game_play_pad_mask.m[1];
    int mask;
    int pads;

    *prev = *now;
    *now = input_get_active_pads_mask();
    if (0U) { /* no effect: steers SHC's registers */
        snd_play_side_se(0, SE_MENU_CONFIRM);
    }
    g_game_play_pad_mask.appeared = *now & ~*prev;
    g_game_play_pad_mask.gone = *prev & ~*now;
    mask = (unsigned char)g_game_state.vs_mode;
    switch (g_game_work.m[0]) {
    case 0:
        g_game_work.m[0] = 1;
        g_game_work.st.a[0] = g_game_work.st.a[1] = g_game_work.st.a[2] = g_game_work.st.a[3] =
            g_game_work.st.a[4] = g_game_work.st.a[5] = g_game_work.st.a[6] = g_game_work.st.a[7] =
                g_game_work.st.a[8] = g_game_work.st.a[9] = 0;
        g_game_state.older_vs_mode = 0;
        g_game_state.last_vs_mode = 0;
        g_game_state.stage = 0;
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
        if (g_game_work.st.a[0] == PLAY_MATCH && game_is_battle_active() &&
            (g_select_player_mode & g_game_play_pad_mask.m[0]) != g_select_player_mode) {
            g_game_work.m[0] = 3;
            g_game_work.m[1] = 0;
            game_pause_vibration_and_music();
        } else {
            pads = input_get_start_pressed_pad();
            if (((unsigned char)g_game_state.vs_mode & pads) &&
                g_boot_screen_step[0] == PLAY_MATCH && game_is_battle_active()) {
                g_game_work.m[0]++;
                g_game_work.m[1] = 0;
                g_game_work.m[2] = pads;
                game_pause_vibration_and_music();
            }
        }
        game_draw_frame();
        return;
    case 2:
        mask = (unsigned char)g_game_state.vs_mode;
        if (0U) { /* no effect: steers SHC's registers */
            prev = 0;
        }
        if ((g_game_play_pad_mask.m[0] & mask) != mask) {
            g_game_work.m[0] = 3;
            g_game_work.m[1] = 0;
        } else {
            switch (g_game_work.m[1]) {
            case 0:
                g_game_work.m[1]++;
                snd_play_side_se(0, SE_MENU_CONFIRM);
                pause_menu_init(g_game_work.m[2] - 1 ? 1 : 0);
                g_game_work.paused = 1;
                break;
            }
            if (0U) { /* no effect: steers SHC's registers */
                pads++;
            }
            switch (pause_menu_update()) {
            case 0:
                break;
            case 1:
                g_game_work.m[0]--;
                g_game_work.m[1] = 0;
                thunk_bgm_unduck();
                if (0U) { /* no effect: steers SHC's registers */
                }
                snd_play_side_se(0, SE_MENU_CONFIRM);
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
            snd_play_side_se(0, SE_MENU_CONFIRM);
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
            if (g_game_work.st.a[0] == PLAY_MATCH && game_is_battle_active() &&
                (g_select_player_mode & g_game_play_pad_mask.m[0]) != g_select_player_mode)
                g_game_work.m[1] = 1;
            if (g_game_play_pad_mask.appeared) {
                if ((g_game_play_pad_mask.appeared & (unsigned char)g_game_state.vs_mode) ==
                    SLOT_MASK_BOTH)
                    g_game_work.m[2] = 1;
                else
                    g_game_work.m[2] = g_game_state.vs_mode & g_game_play_pad_mask.appeared;
            }
            break;
        default:
            if ((g_game_play_pad_mask.m[0] & mask) == mask) {
                g_game_work.m[0]--;
                g_game_work.m[1] = 0;
                if (g_game_play_pad_mask.appeared) {
                    if ((g_game_play_pad_mask.appeared & (unsigned char)g_game_state.vs_mode) ==
                        SLOT_MASK_BOTH)
                        g_game_work.m[2] = 1;
                    else
                        g_game_work.m[2] = g_game_state.vs_mode & g_game_play_pad_mask.appeared;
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
                /* a menu page, not pads: SHC keeps it in the register of `pads` */
                pads = game_get_omake_mode();
                game_request_exit(1);
                menu_option_open_page(pads - 1);
                break;
            }
            break;
        }
        break;
    }
}

/* Handles a second player who joins. From the title it opens the menu or the character select; during a match the
   running game ends and the challenger is announced (state 7). Does nothing while joining is locked. */
void game_check_player_join(void)
{
    unsigned char prev = g_game_state.prev_mask;
    unsigned int now = (unsigned char)g_game_state.vs_mode;

    if ((now & ~prev) && g_game_state.join_locked == 0 && g_boot_screen_step[0] >= 1) {
        if (0U) { /* no effect: steers SHC's registers */
            g_game_state.join_locked = g_game_state.vs_mode;
        }
        if (0U) { /* no effect: steers SHC's registers */
            g_select_player_mode++;
        }
        if (!prev && g_select_player_mode) {
            switch (now) {
            case 1:
            case 2:
                if (g_player_win_records[(unsigned char)(g_game_state.vs_mode - 1)].continued) {
                    g_game_work.st.a[0] = PLAY_CHARA_SELECT;
                    g_game_work.st.a[1] = 1;
                } else {
                    g_game_work.st.a[0] = PLAY_MENU;
                    g_game_work.st.a[1] = 0;
                }
                break;
            case 0:
            case 3:
                g_game_work.st.a[0] = PLAY_CHARA_SELECT;
                g_game_work.st.a[1] = 1;
                break;
            }
        } else if (g_game_work.st.a[0] > PLAY_CHARA_SELECT ||
                   g_game_work.st.a[0] == PLAY_CHARA_SELECT && g_game_work.st.a[1] >= 3) {
            g_game_work.st.a[0] = PLAY_GAME_OVER;
            g_game_state.f4a = g_game_state.prev_mask ^ 3;
            g_game_work.st.a[1] = 0;
        }
        g_game_state.prev_mask = g_game_state.vs_mode;
    }
}

/* Runs the screen of the play state (PLAY_*). */
void game_play_dispatch_state(void)
{
    game_check_player_join();
    switch (g_boot_screen_step[0]) {
    case PLAY_RESET:
        game_play_state_00();
        break;
    case PLAY_MENU:
        game_play_state_01();
        break;
    case PLAY_CHARA_SELECT:
        game_play_state_02();
        break;
    case PLAY_STAGE_SELECT:
        game_play_state_03();
        break;
    case PLAY_MATCH:
        game_play_state_04();
        break;
    case PLAY_AFTER_MATCH:
        game_play_state_05();
        break;
    case PLAY_GAME_OVER_START:
        game_play_state_06();
        break;
    case PLAY_GAME_OVER:
        game_play_state_07();
        break;
    case PLAY_ENDING:
        ending_main();
        break;
    case PLAY_ENDING_SCENE:
        ending_scene_main();
        break;
    case 10:
        game_play_state_10_noop();
        break;
    }
    eyecatch_update();
    game_count_play_time();
}

/* PLAY_RESET: clears the objects and the flags, then the menu follows. */
void game_play_state_00(void)
{
    game_reset_objects();
    g_boot_screen_step[0] = PLAY_MENU;
    g_game_state.join_locked = 0;
    g_game_state.f44 = 0;
    g_game_state.f54 = 0;
    game_clear_omake_mode_flags();
    g_screen_fade_rgb[0] = g_screen_fade_rgb[1] = g_screen_fade_rgb[2] = 0;
}

/* PLAY_MENU. */
void game_play_state_01(void)
{
    game_clear_omake_mode_flags();
    menu_scene1_update();
    obj_tick_class(OBJ_CLASS_FX);
    obj_update_matrices_class(OBJ_CLASS_FX);
    obj_tick_class(OBJ_CLASS_DELAYED);
    obj_update_matrices_class(OBJ_CLASS_DELAYED);
}

/* PLAY_CHARA_SELECT. */
void game_play_state_02(void)
{
    game_clear_omake_mode_flags();
    menu_player_select_scene_update();
    obj_tick_class(OBJ_CLASS_FX);
    obj_update_matrices_class(OBJ_CLASS_FX);
    obj_tick_class(OBJ_CLASS_DELAYED);
    obj_update_matrices_class(OBJ_CLASS_DELAYED);
}

/* PLAY_STAGE_SELECT. */
void game_play_state_03(void)
{
    game_clear_omake_mode_flags();
    menu_stage_select_scene_update();
    obj_tick_class(OBJ_CLASS_FX);
    obj_update_matrices_class(OBJ_CLASS_FX);
    obj_tick_class(OBJ_CLASS_DELAYED);
    obj_update_matrices_class(OBJ_CLASS_DELAYED);
}

/* PLAY_MATCH: takes over the option for the extra view (option 4 on one screen, 5 on the split screen) and runs
   the match. */
void game_play_state_04(void)
{
    game_clear_omake_mode_flags();
    if (!g_301c)
        g_game_state.f171 = g_save_options.option[4] ? 1 : 0;
    else
        g_game_state.f172 = g_save_options.option[5] ? 1 : 0;
    game_frame_update();
}

/* PLAY_AFTER_MATCH: goes on to game over. */
void game_play_state_05(void)
{
    game_clear_omake_mode_flags();
    g_game_work.st.a[0] = PLAY_GAME_OVER_START;
    g_game_work.st.a[1] = 0;
}

/* Game over: stops the music, plays the jingle and shows the banner. */
void game_play_start_game_over(void)
{
    game_clear_omake_mode_flags();
    g_game_work.st.a[1]++;
    g_game_work.st.a[2] = 0;
    ui_fade_reset();
    bgm_stop_streams();
    bgm_play_game_over();
    snd_play_se_indexed(CALL_GAME_OVER);
    if (g_the_end_banner_off == 0)
        fx_spawn_banner_the_end();
}

/* Waits 300 frames and until no ranking entry is open, then leaves for the extras page (new unlocks) or the title. */
void game_play_game_over_update(void)
{
    unsigned char *step = &g_game_work.st.a[2];
    short *timer;

    switch (*step) {
    case 0:
        (*step)++;
        g_game_work.timer = 300;
        g_entry_blocked = 1;
        /* fall through */
    case 1:
        timer = &g_game_work.timer;
        if (*timer)
            (*timer)--;
        if (g_game_work.timer <= 0 &&
            (g_player_win_records[0].step[0] > 4 || g_player_win_records[0].step[0] <= 1) &&
            (g_player_win_records[1].step[0] > 4 || g_player_win_records[1].step[0] <= 1)) {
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

/* The world without a match, behind the game over screen. The order is that of game_frame_update_inner: fighters,
   items and objects, matrices, collisions, matrices again, then effects. */
void game_world_tick(void)
{
    g_frame_counter.v++;
    game_update_fighters();
    item_director_tick();
    obj_tick_class(OBJ_CLASS_STAGE);
    obj_tick_class(OBJ_CLASS_SHOT);
    obj_tick_class(OBJ_CLASS_GIMMICK);
    obj_tick_class(OBJ_CLASS_FIGHTER_FX);
    pl_build_model_matrix(&g_players[0]);
    pl_build_model_matrix(&g_players[1]);
    obj_update_matrices_class(OBJ_CLASS_STAGE);
    obj_update_matrices_class(OBJ_CLASS_SHOT);
    obj_update_matrices_class(OBJ_CLASS_GIMMICK);
    obj_update_matrices_class(OBJ_CLASS_FIGHTER_FX);
    hit_world_step();
    pl_build_model_matrix(&g_players[0]);
    pl_build_model_matrix(&g_players[1]);
    pl_sway_update(&g_players[0]);
    pl_sway_update(&g_players[1]);
    obj_update_matrices_displaced(OBJ_CLASS_STAGE);
    obj_update_matrices_displaced(OBJ_CLASS_SHOT);
    obj_update_matrices_displaced(OBJ_CLASS_GIMMICK);
    obj_update_matrices_displaced(OBJ_CLASS_FIGHTER_FX);
    obj_tick_class(OBJ_CLASS_FX);
    obj_tick_class(OBJ_CLASS_FX_LATE);
    obj_update_matrices_class(OBJ_CLASS_FX);
    obj_update_matrices_class(OBJ_CLASS_FX_LATE);
    obj_tick_class(OBJ_CLASS_DELAYED);
    obj_update_matrices_class(OBJ_CLASS_DELAYED);
    stage_update_object_culling();
}

/* PLAY_GAME_OVER_START: the game over screen. */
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

/* Tests if the play state is 7 */
int game_play_is_state_07(void)
{
    return g_boot_screen_step[0] == PLAY_GAME_OVER ? 1 : 0;
}

/* Play state 7: stops effects and starts the challenger music */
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
    g_player_win_records[0].lost = 0;
    g_player_win_records[1].lost = 0;
    fxslot_start_long_dim();
    cam_reset_shake(0, 0, 99, 0);
}

/* Play state 7: waits 100 frames, then goes to the character select */
void game_play_state_07_wait(void)
{
    unsigned char *step = &g_game_work.st.a[2];

    switch (*step) {
    case 0:
        (*step)++;
        g_game_work.timer = 100;
    case 1:
        if (--g_game_work.timer <= 0) {
            g_game_work.st.a[0] = PLAY_CHARA_SELECT;
            g_game_work.st.a[1] = 1;
            g_game_work.st.a[2] = g_game_work.st.a[3] = 0;
            fxslot_stop_long_dim();
        }
        break;
    }
    obj_tick_class(OBJ_CLASS_DELAYED);
    obj_update_matrices_class(OBJ_CLASS_DELAYED);
}

/* PLAY_GAME_OVER: a challenger has come. */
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

/* Clears the ten step counters of the game state */
void game_clear_step_counters(void)
{
    int i;

    for (i = 0; i < 10; i++) {
        g_game_state.st[i] = 0;
    }
}

/* Play state 10: empty handler */
void game_play_state_10_noop(void)
{
}

/* Prints play time and records on the debug screen */
void dbg_print_play_records(void)
{
    short time[3];
    int mode = g_select_player_mode;
    int id = mode - 1;
    float y;

    if (mode == 1 || mode == 2) {
        time[0] = g_player_win_records[id].time[0][0];
        time[1] = g_player_win_records[id].time[0][1];
        time[2] = g_player_win_records[id].time[0][2];
        time[2] += g_player_win_records[id].time[1][2];
        if (time[2] >= 60) {
            time[2] -= 60;
            time[1]++;
        }
        time[1] += g_player_win_records[id].time[1][1];
        if (time[1] >= 60) {
            time[1] -= 60;
            time[0]++;
        }
        time[0] += g_player_win_records[id].time[1][0];
        sprintf(g_dbg_text_buf, k_fmt_play_record_2d, time[0]);
        dbg_print_at(g_dbg_text_buf, 240.0f, 40.0f, 7, 8.0f, 8.0f);
        if (0U) /* no effect: steers SHC's registers */
            if (y > 40.0f)
                mode = 0;
        dbg_print_at(k_txt_play_record_comma, 256.0f, 40.0f, 7, 8.0f, 8.0f);
        sprintf(g_dbg_text_buf, k_fmt_play_record_2d, time[1]);
        dbg_print_at(g_dbg_text_buf, 264.0f, 40.0f, 7, 8.0f, 8.0f);
        dbg_print_at(k_txt_play_record_comma, 280.0f, 40.0f, 7, 8.0f, 8.0f);
        sprintf(g_dbg_text_buf, k_fmt_play_record_2d, time[2]);
        dbg_print_at(g_dbg_text_buf, 288.0f, 40.0f, 7, 8.0f, 8.0f);
    }
}

/* Counts the play time in frames, seconds, minutes and hours */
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

/* Clears both extra game mode flags */
void game_clear_omake_mode_flags(void)
{
    g_game_state.f172 = 0;
    g_game_state.f171 = 0;
}
