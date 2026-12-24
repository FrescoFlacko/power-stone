/* @unit 0c054114-0c0559bc -macsave=1 -extra=a=400 */
/* Round, match and demo flow: result screens, continue, ending and unlock bookkeeping. */

#define OWN_g_boot_screen_step
#define OWN_g_frame_counter
#define OWN_g_game_state
#define OWN_g_game_work
#define OWN_g_player_win_records
#define OWN_g_players
#include "game/globals.h"
#include "../include/ps1_constants.h"

typedef struct {
    signed char m[2]; /* 0x0000 */
    signed char st[2]; /* 0x0002 */
    signed char f04; /* 0x0004 */
    char pad5[0xa - 0x5];
    short timer10; /* 0x000a */
    char padc[0xe - 0xc];
    short timer14; /* 0x000e */
    short timer16; /* 0x0010 */
    char pad12[0x1f - 0x12];
    signed char round; /* 0x001f */
    char pad20[0x21 - 0x20];
    signed char clock[1]; /* 0x0021 */
    char pad22[0x23 - 0x22];
    signed char winner; /* 0x0023 */
    signed char move_ok; /* 0x0024 */
    signed char stage; /* 0x0025 */
    char pad26[0x27 - 0x26];
    signed char round_result[1]; /* 0x0027 */
    signed char match_result; /* 0x0028 */
    char pad29[0x40 - 0x29];
    signed char score[2]; /* 0x0040 */
    signed char join_locked; /* 0x0042 */
    signed char join_locked_b; /* 0x0043 */
    char pad44[0x45 - 0x44];
    signed char vs_mode; /* 0x0045 */
    signed char prev_vs_mode; /* 0x0046 */
    unsigned char vs_kind; /* 0x0047 */
    signed char last_vs_mode; /* 0x0048 */
    signed char older_vs_mode; /* 0x0049 */
    char pad4a[0x4c - 0x4a];
    signed char world_mode; /* 0x004c */
    char pad4d[0x54 - 0x4d];
    signed char f54; /* 0x0054 */
    signed char ending; /* 0x0055 */
    signed char eyecatch_on; /* 0x0056 */
    char pad57[0x166 - 0x57];
    signed char freeze_mask; /* 0x0166 */
    char pad167[0x168 - 0x167];
    short freeze_timer; /* 0x0168 */
    signed char power_bgm_on; /* 0x016a */
    signed char burst_count; /* 0x016b */
    char pad16c[0x16d - 0x16c];
    signed char end_effects; /* 0x016d */
    char pad16e[0x16f - 0x16e];
    signed char boss_event_seen; /* 0x016f */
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
    short unlock_mask;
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

#define RAND(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))

/* Tests if the win record is past the last stage */
int game_is_all_stages_cleared(void)
{
    unsigned char id = g_game_state.vs_kind;

    if (id == 1 || id == 2) {
        if (g_player_win_records[id - 1].level > 8) {
            return 1;
        }
    }
    return 0;
}

/* Clears round objects and restarts the item director */
void game_clear_round_objects(void)
{
    obj_release_class(OBJ_CLASS_STAGE);
    obj_release_class(OBJ_CLASS_SHOT);
    obj_release_class(OBJ_CLASS_GIMMICK);
    obj_release_class(OBJ_CLASS_FX);
    item_director_init();
    fx_spawn_stage_corner_frame(0);
    fx_spawn_stage_corner_frame(1);
}

/* Battle mode 5: chooses the result scene */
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
        g_game_state.world_mode = WORLD_RUNS;
        break;
    }
    g_game_state.m[1]++;
    switch (g_game_state.round_result[0] & 0xF0) {
    case ROUND_KO:
    case ROUND_TIME_UP:
        switch (g_game_state.round_result[0] & 0x0F) {
        case 1:
        case 2:
            if (g_players[g_game_state.winner].hp != PL_HP_FULL) {
                g_game_state.st[0] = 1;
            } else {
                g_game_state.st[0] = 2;
                if (0U) { /* no effect: steers SHC's registers */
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
    case ROUND_DOUBLE_KO:
        if (g_game_state.match_result == 1 || g_game_state.match_result == 2) {
            g_game_state.st[0] = 1;
        } else {
            if (0U) { /* no effect: steers SHC's registers */
            }
            g_game_state.st[0] = 99;
        }
        g_game_state.st[1] = 0;
        break;
    }
}

/* Battle mode 5: result scene of a drawn round */
void game_mode5_draw_result(void)
{
    switch (g_game_state.st[1]) {
    case 0:
        g_game_state.st[1]++;
        g_game_state.timer10 = 240;
        fx_spawn_banner_draw();
        pl_change_state(&g_players[0], PL_STATE_RESULT_POSE, 3);
        pl_change_state(&g_players[1], PL_STATE_RESULT_POSE, 3);
    case 1:
        if (!g_301c) {
            if (0U) { /* no effect: steers SHC's registers */
            }
            if (!game_is_all_stages_cleared() && g_game_state.timer10 <= 60 &&
                g_select_player_mode) {
                g_game_state.join_locked = 0;
            }
        }
        if (--g_game_state.timer10 <= 0) {
            g_game_state.st[1]++;
            return;
        }
        switch (g_game_state.vs_kind) {
        case SLOT_MASK_P1:
        case SLOT_MASK_P2:
            game_poll_start_button_pl(g_game_state.vs_kind - 1);
            break;
        case 0:
        case SLOT_MASK_BOTH:
        default:
            game_poll_start_button();
            break;
        }
        break;
    default:
        if (g_game_state.match_result == 1 || g_game_state.match_result == 2) {
            g_game_state.st[0] = 1;
        } else {
            if (0U) { /* no effect: steers SHC's registers */
            }
            g_game_state.st[0] = 99;
        }
        g_game_state.st[1] = 0;
        break;
    }
}

/* Battle mode 5: win pose of the round winner */
void game_mode5_win_pose(void)
{
    int pose;

    switch (g_game_state.st[1]) {
    case 0:
        g_game_state.st[1]++;
        g_game_state.timer10 = 240;
        game_clear_round_objects();
        if (g_game_state.match_result) {
            bgm_stop_streams();
            bgm_play_win();
        }
        g_players[!g_game_state.winner].visible = 0;
        g_players[g_game_state.winner].pos = k_game_mode5_win_pose_pos[g_game_state.stage];
        g_players[g_game_state.winner].rot.y = k_game_mode5_win_pose_rot[g_game_state.stage];
        g_players[1 - g_game_state.winner].pos.x = g_players[g_game_state.winner].pos.x + -400.0f;
        g_players[1 - g_game_state.winner].pos.z = g_players[g_game_state.winner].pos.z + -400.0f;
        pose = RAND(2);
        cam_request_mode_06(k_win_pose_cams[g_players[g_game_state.winner].chara][pose][RAND(4)],
                            g_game_state.winner);
        pl_change_state(&g_players[g_game_state.winner], PL_STATE_RESULT_POSE, pose);
        pl_change_state(&g_players[(signed char)(1 - g_game_state.winner)], PL_STATE_ROUND_LOST, 0);
        if (g_game_state.st[0] == 2) {
            snd_play_se_indexed(CALL_PERFECT);
            fx_spawn_banner_perfect();
        } else {
            snd_play_se_indexed(CALL_WIN);
            fx_spawn_banner_victory();
        }
    case 1:
        if (g_301c) {
        } else if (!game_is_all_stages_cleared() && g_game_state.timer10 <= 60 &&
                   g_select_player_mode) {
            g_game_state.join_locked = 0;
        }
        if (--g_game_state.timer10 <= 0) {
            if (g_game_state.match_result) {
                g_game_state.timer10 = 30;
                fx_spawn_bgm_volume_fader(0, 0, 30, 0);
                g_game_state.st[1]++;
            } else {
                g_game_state.st[1] = 99;
            }
            break;
        }
        switch (g_game_state.vs_kind) {
        case SLOT_MASK_P1:
        case SLOT_MASK_P2:
            game_poll_start_button_pl(g_game_state.vs_kind - 1);
            break;
        case 0:
        case SLOT_MASK_BOTH:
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

/* Battle mode 5: runs the chosen result scene */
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
            g_game_state.join_locked = 0;
        }
        break;
    }
}

/* Battle mode 5: opens the continue menu */
void game_mode5_continue_menu_start(void)
{
    g_game_state.st[0]++;
    g_game_state.st[1] = 0;
    continue_menu_reset();
}

/* Battle mode 5: runs the continue menu */
void game_mode5_continue_menu_step(void)
{
    switch (continue_menu_update()) {
    case 0:
        break;
    case 1:
        g_game_state.join_locked = 0;
        g_game_state.last_vs_mode = 0;
        g_game_state.prev_vs_mode = 0;
        g_game_state.vs_mode = SLOT_MASK_BOTH;
        g_player_win_records[0].continued = 1;
        g_player_win_records[1].continued = 1;
        g_players[1].visible = 0;
        g_players[0].visible = 0;
        break;
    case 2:
    default:
        game_play_request_exit(1);
        break;
    }
}

/* Battle mode 5: dispatches the continue menu steps */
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

/* Chooses the next flow step after a match */
void game_flow_select_next(void)
{
    signed char *state;
    char scene_arg;

    g_player_win_records[0].lost = 0;
    g_player_win_records[1].lost = 0;
    state = &g_game_state.match_result;
    if (*state & 15) {
        if (g_start_both_sides) {
            g_game_state.st[0] = 5;
            return;
        }
    }
    if (*state & 15)
        snd_stop_port(4);
    state = (signed char *)&g_game_state.st[0];
    scene_arg = g_301c;
    if (0U) { /* no effect: steers SHC's registers */
        *state = 0;
    }
    switch (g_game_state.match_result & 15) {
    case 0:
        *state = 1;
        break;
    case 1:
    case 2:
        if (scene_arg == 0) {
            switch (g_game_state.vs_kind) {
            case 0:
            case SLOT_MASK_BOTH:
                *state = 2;
                break;
            case SLOT_MASK_P1:
            case SLOT_MASK_P2:
                if (g_game_state.vs_mode) {
                    if (g_player_win_records[(unsigned char)(g_game_state.vs_kind - 1)].level > 8)
                        *state = 4;
                    else if (g_player_win_records[(unsigned char)(g_game_state.vs_kind - 1)]
                                 .level == 8)
                        *state = 6;
                    else
                        *state = 3;
                } else {
                    *state = 5;
                }
                break;
            }
        } else {
            *state = 7;
        }
        break;
    case 3:
        if (scene_arg != 0) {
            *state = 7;
            break;
        }
        *state = 5;
        break;
    }
    g_game_state.st[1] = 0;
}

/* Sends the flow to the next round */
void game_flow_to_next_round(void)
{
    g_game_state.m[0] = MATCH_ROUND_START;
    g_game_state.m[1] = 0;
    g_game_state.st[0] = 0;
    g_game_state.round++;
}

/* Sends the flow to the versus character select */
void game_flow_to_vs_select(void)
{
    switch (g_game_state.st[1]) {
    case 0:
        g_game_state.st[1]++;
        bgm_stop_streams();
        g_game_state.timer16 = 31;
        g_game_state.eyecatch_on = 1;
        eyecatch_reset();
    case 1:
        if (--g_game_state.timer16 < 0) {
            g_game_state.st[1]++;
        }
        break;
    default:
        menu_go_to_stage_select();
        g_game_state.m[0] = MATCH_SETUP;
        g_game_state.m[1] = 0;
        g_game_state.st[0] = 0;
        g_game_state.st[1] = 0;
        break;
    }
}

/* Sends the flow to the next stage */
void game_flow_to_next_stage(void)
{
    switch (g_game_state.st[1]) {
    case 0:
        g_game_state.st[1]++;
        g_game_state.timer16 = 31;
        bgm_stop_streams();
        g_game_state.eyecatch_on = 1;
        eyecatch_reset();
    case 1:
        if (--g_game_state.timer16 < 0) {
            g_game_state.st[1]++;
        }
        break;
    default:
        menu_go_to_stage_select();
        g_game_state.m[0] = MATCH_SETUP;
        g_game_state.m[1] = 0;
        g_game_state.st[0] = 0;
        g_game_state.st[1] = 0;
        pl_add_gauge_by_percent(g_game_state.clock[0]);
        pl_add_gauge_by_value(g_players[g_game_state.vs_kind - 1].hp);
        pl_add_gauge_random();
        break;
    }
}

/* Leaves the match for the ending: fades for 31 frames behind the eyecatch, stores the winner's character for the
   scene and records the clear with its unlocks (not in the extra mode), closes the join-in and clears the step
   counters. */
void game_flow_start_ending(void)
{
    signed char *mode;

    switch (g_game_state.st[1]) {
    case 0:
        bgm_stop_streams();
        g_game_state.st[1]++;
        g_game_state.timer16 = 31;
        g_game_state.eyecatch_on = 1;
        eyecatch_reset();
    case 1:
        if (--g_game_state.timer16 < 0) {
            g_game_state.st[1]++;
        }
        break;
    case 2:
        g_game_state.ending =
            g_players[(unsigned char)g_game_state.vs_mode == SLOT_MASK_P1 ? 0 : 1].chara;
        if (!g_301c && !g_save_clear_off) {
            save_record_character_clear(
                g_players[(unsigned char)g_game_state.vs_mode == SLOT_MASK_P1 ? 0 : 1].slot);
        }
        g_game_state.join_locked = 1;
        g_boot_screen_step[0] = PLAY_ENDING;
        g_game_state.f54 = 1;
        mode = &g_game_state.m[0];
        mode[0] = mode[1] = mode[2] = mode[3] = 0;
        g_game_state.vs_mode &= 0xFC;
        g_game_state.older_vs_mode = g_game_state.last_vs_mode;
        g_game_state.prev_vs_mode = g_game_state.last_vs_mode = g_game_state.vs_mode;
        break;
    }
}

/* Sends the flow to the continue screen */
void game_flow_to_continue(void)
{
    bgm_stop_streams();
    g_game_state.m[0] = 7;
    g_game_state.m[1] = 0;
    g_game_state.st[0] = 0;
    g_game_state.st[1] = 0;
}

/* Sends the flow to the boss transformation event */
void game_flow_to_boss_event(void)
{
    g_game_state.m[1] = 3;
    g_game_state.st[0] = 0;
    pl_add_gauge_by_percent(g_game_state.clock[0]);
    pl_add_gauge_by_value(g_players[g_game_state.vs_kind - 1].hp);
    pl_add_gauge_random();
}

/* Sends the flow to the end of match menu */
void game_flow_to_end_menu(void)
{
    g_game_state.m[1] = 4;
    g_game_state.st[0] = 0;
    g_game_state.st[1] = 0;
}

/* Runs the chosen flow step */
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

/* Battle mode 5: plays the boss transformation scene */
void game_mode5_boss_transform_scene(void)
{
    signed char who = 2 - g_game_state.vs_kind;

    switch (g_game_state.st[0]) {
    case 0:
        g_game_state.st[0]++;
        g_game_state.st[1] = 0;
        g_game_state.timer14 = 0;
        bgm_play_demo_01();
        pl_change_state(&g_players[who], PL_STATE_TRANSFORM, 0);
        pl_change_state(&g_players[1 - who], PL_STATE_ROUND_LOST, 0);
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
            g_game_state.join_locked = 1;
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
        g_game_state.m[0] = MATCH_SETUP;
        g_game_state.m[1] = 0;
        g_game_state.st[0] = 0;
        g_game_state.st[1] = 0;
        return;
    }
}

/* Match phase 5, the result of a round: choose the scene, play it, then choose where the flow goes. Steps 3 and 4
   are the boss transformation and the continue menu, which other steps jump to. */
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

/* Battle mode 6: advances the first step */
void game_mode6_advance_a(void)
{
    g_game_state.m[1]++;
    g_game_state.st[0] = 0;
}

/* Battle mode 6: advances the second step */
void game_mode6_advance_b(void)
{
    g_game_state.m[1]++;
    g_game_state.st[0] = 0;
}

/* Battle mode 6: returns to the select screen */
void game_mode6_return_to_select(void)
{
    switch (g_game_state.st[0]) {
    case 0:
        g_game_state.st[0]++;
        g_game_state.timer14 = 31;
        g_game_state.eyecatch_on = 1;
        eyecatch_reset();
    case 1:
        if (--g_game_state.timer14 < 0) {
            g_game_state.st[0]++;
        }
        break;
    default:
        menu_go_to_stage_select();
        g_game_state.m[0] = MATCH_SETUP;
        g_game_state.m[1] = 0;
        g_game_state.st[0] = 0;
        g_game_state.st[1] = 0;
        break;
    }
}

/* Match phase 6: two waiting steps, then back to the select screen. */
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

/* Battle mode 7: sets up the continue screen */
void game_mode7_continue_start(void)
{
    g_game_state.m[1]++;
    g_game_state.st[0] = 0;
    g_game_state.join_locked = 0;
    g_game_state.join_locked_b = 0;
    g_player_win_records[0].lost = 0;
    g_player_win_records[1].lost = 0;
    ui_disable_hud();
    if (g_game_work.continue_on) {
        bgm_play_continue();
        bgm_set_volume(0, 127);
        snd_play_se_indexed(CALL_CONTINUE);
        fx_spawn_banner_continue();
        fx_spawn_banner_continue_count();
    } else {
        g_game_state.m[0] = MATCH_TO_GAME_OVER;
        g_game_state.m[1] = 0;
        g_game_state.st[0] = 0;
    }
    if (g_game_work.f36) {
        g_game_state.m[0] = MATCH_TO_GAME_OVER;
        g_game_state.m[1] = 0;
        g_game_state.st[0] = 0;
        g_game_state.join_locked = 1;
        return;
    }
    switch (g_game_state.vs_kind) {
    case 0:
    case SLOT_MASK_BOTH:
        g_players[1].visible = 0;
        g_players[0].pos = k_game_mode5_win_pose_pos[g_game_state.stage];
        g_players[0].rot.y = k_game_mode5_win_pose_rot[g_game_state.stage];
        g_players[1].pos.x = g_players[0].pos.x + -400.0f;
        g_players[1].pos.z = g_players[0].pos.z + -400.0f;
        if (g_players[0].power_active) {
            pl_set_power_form_off(&g_players[0]);
            g_players[0].stones = 0;
        }
        pl_change_state(&g_players[0], PL_STATE_RESULT_POSE, 2);
        pl_change_state(&g_players[1], PL_STATE_ROUND_LOST, 0);
        if (g_game_work.continue_on) {
            cam_force_mode_10(10, 0);
        } else {
            cam_set_priority(0, 64);
            cam_request_mode_04(7, 0);
        }
        break;
    case SLOT_MASK_P1:
    case SLOT_MASK_P2:
        g_players[2 - g_game_state.vs_kind].visible = 0;
        g_players[g_game_state.vs_kind - 1].visible = 1;
        g_players[g_game_state.vs_kind - 1].pos = k_game_mode5_win_pose_pos[g_game_state.stage];
        g_players[g_game_state.vs_kind - 1].rot.y = k_game_mode5_win_pose_rot[g_game_state.stage];
        g_players[2 - g_game_state.vs_kind].pos.x =
            g_players[g_game_state.vs_kind - 1].pos.x + -400.0f;
        g_players[2 - g_game_state.vs_kind].pos.z =
            g_players[g_game_state.vs_kind - 1].pos.z + -400.0f;
        if (g_players[g_game_state.vs_kind - 1].power_active) {
            pl_set_power_form_off(&g_players[g_game_state.vs_kind - 1]);
            g_players[g_game_state.vs_kind - 1].stones = 0;
        }
        pl_change_state(&g_players[g_game_state.vs_kind - 1], PL_STATE_RESULT_POSE, 2);
        pl_change_state(&g_players[2 - g_game_state.vs_kind], PL_STATE_ROUND_LOST, 0);
        if (g_game_work.continue_on) {
            cam_force_mode_10(10, g_game_state.vs_kind - 1);
        } else {
            cam_set_priority(0, 64);
            cam_request_mode_04(7, g_game_state.vs_kind - 1);
        }
        break;
    }
}

/* Battle mode 7: counts down the continue time */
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
            switch (g_game_state.vs_kind) {
            case 0:
            case SLOT_MASK_BOTH:
                snd_play_char_voice(&g_players[0], 21);
                break;
            case SLOT_MASK_P1:
            case SLOT_MASK_P2:
                snd_play_char_voice(&g_players[g_game_state.vs_kind - 1], 21);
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

/* Battle mode 7: dispatches the continue screen steps */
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

/* Match phase 8: game over. */
void game_mode_handler_8(void)
{
    g_boot_screen_step[0] = PLAY_GAME_OVER_START;
    game_clear_step_counters();
}

/* Starts the win pose used before the ranking entry */
void game_start_ranking_win_pose(char side)
{
    int pick;

    g_game_state.m[0] = 9;
    g_game_state.m[1] = 0;
    g_game_state.st[0] = 0;
    g_game_state.st[1] = 0;
    g_game_state.f04 = 0;
    obj_release_class(OBJ_CLASS_FIGHTER_FX);
    obj_release_class(OBJ_CLASS_STAGE);
    obj_release_class(OBJ_CLASS_SHOT);
    obj_release_class(OBJ_CLASS_GIMMICK);
    obj_release_class(OBJ_CLASS_FX);
    pl_place_start_positions();
    fx_spawn_stage_corner_frame(0);
    fx_spawn_stage_corner_frame(1);
    item_director_init();
    fxslot_stop_dim();
    g_game_state.burst_count = 0;
    g_game_state.move_ok = 0;
    g_game_state.freeze_mask = 0;
    g_game_state.world_mode = WORLD_RUNS;
    g_game_state.freeze_timer = 0;
    g_game_state.winner = side;
    g_players[1 - g_game_state.winner].visible = 0;
    g_players[g_game_state.winner].pos = k_game_mode5_win_pose_pos[g_game_state.stage];
    g_players[g_game_state.winner].rot.y = k_game_mode5_win_pose_rot[g_game_state.stage];
    g_players[1 - g_game_state.winner].pos.x = g_players[g_game_state.winner].pos.x + -400.0f;
    g_players[1 - g_game_state.winner].pos.z = g_players[g_game_state.winner].pos.z + -400.0f;
    pick = (unsigned int)(math_rand_float() * RAND_SPAN) % 2;
    cam_reset_shake(0, 0, 99, 0);
    cam_force_mode(0, 0, 64);
    if (0U) /* no effect: steers SHC's registers */
        pick = 0;
    cam_request_mode_06(k_win_pose_cams[g_players[side].chara][pick]
                                       [(unsigned int)(math_rand_float() * RAND_SPAN) % 4],
                        side = g_game_state.winner);
    pl_change_state(&g_players[g_game_state.winner], PL_STATE_RESULT_POSE, pick);
    pl_change_state(&g_players[(char)(1 - g_game_state.winner)], PL_STATE_ROUND_LOST, 0);
}

/* Match phase 9: the winner alone, while the ranking entry runs. */
int game_mode_handler_9(void)
{
    g_players[1 - g_game_state.winner].visible = 0;
    return 0;
}

/* Empty per-frame hook of the battle frame */
void game_frame_noop_hook(void)
{
}

/* Eases recoverable health and the red part of the health bar */
void pl_update_health_bar(Fighter *fighter)
{
    if (--(*(unsigned char *)&fighter->hp_regen_timer) <= 0) {
        if (fighter->hp + 1 < fighter->hp_ref + 1) {
            fighter->hp++;
            fighter->hp_regen_timer = 40;
        }
    }
    if (!(g_frame_counter & 1)) {
        if (fighter->hp_display + 1 > fighter->hp_ref + 1) {
            fighter->hp_display--;
        }
    }
}

/* Updates the health bars of both fighters */
void pl_update_health_bars_both(void)
{
    pl_update_health_bar(&g_players[0]);
    pl_update_health_bar(&g_players[1]);
}

/* Tests if the fight itself is running (mode 3, step 0) */
int game_is_battle_active(void)
{
    if (g_game_state.m[0] == MATCH_FIGHT && g_game_state.m[1] == 0) {
        return 1;
    }
    return 0;
}

/* Tests if running effects must end because the round is over */
int game_should_end_effects(void)
{
    GameStateView *state = &g_game_state;
    int mode = state->m[0];

    if (mode == MATCH_ROUND_RESULT || mode == 9) {
        state->end_effects = 1;
    }
    return state->end_effects;
}

/* Tests if the win pose is over */
int game_is_win_pose_over(void)
{
    if (g_game_state.m[0] == MATCH_ROUND_RESULT && g_game_state.m[1] <= 1) {
        return 0;
    }
    return 1;
}

/* Tests if the boss transformation event is running */
int game_is_boss_event_active(void)
{
    if (g_game_state.m[0] == MATCH_ROUND_RESULT && g_game_state.m[1] == 3) {
        g_game_state.boss_event_seen = 1;
    }
    return g_game_state.boss_event_seen;
}

/* Tests if any fighter has no health left */
int game_is_any_player_down(void)
{
    if (g_players[0].hp < 0 || g_players[1].hp < 0) {
        return 1;
    }
    return 0;
}

/* Switches the music when a fighter enters or leaves the power form */
void game_update_power_form_bgm(void)
{
    if (g_power_form_bgm_off != 0) {
        return;
    }
    switch (g_game_state.power_bgm_on) {
    case 0:
        if ((g_power_form_side = game_get_power_form_side()) != 0) {
            g_game_state.power_bgm_on = 1;
            bgm_set_volume(0, 0);
            if (g_players[g_power_form_side - 1].chara >= CHARA_VALGAS) {
                bgm_play_hen_01();
            } else {
                bgm_play_hen_00();
            }
        }
        break;
    case 1:
        if (g_power_form_side != game_get_power_form_side()) {
            g_game_state.power_bgm_on = 0;
            if (!game_get_power_form_side()) {
                fx_spawn_bgm_volume_fader(1, 0, 30, 0);
                fx_spawn_bgm_volume_fader(0, 1, 30, 0);
            }
        }
        break;
    }
}

/* Unlocks extras set 0 by the number of clears */
int save_unlock_set0_by_clear_count(int clears)
{
    int old;
    int ret = 0;

    old = g_save_options.f0;
    if (g_save_options.f0 < 4 && clears >= 4) {
        g_save_options.f0 = 4;
    }
    if (g_save_options.f0 < 3 && clears >= 3) {
        g_save_options.f0 = 3;
    }
    if (g_save_options.f0 < 2 && clears >= 2) {
        g_save_options.f0 = 2;
    }
    if (g_save_options.f0 < 1 && clears >= 1) {
        g_save_options.f0 = 1;
    }
    if (old != g_save_options.f0) {
        ret = 1;
    }
    return ret;
}

/* Unlocks extras set 2 by the number of clears */
int save_unlock_set2_by_clear_count(int clears)
{
    int old;
    int ret = 0;

    old = g_save_options.f2;
    if (g_save_options.f2 < 3 && clears >= 7) {
        g_save_options.f2 = 3;
    }
    if (g_save_options.f2 < 2 && clears >= 6) {
        g_save_options.f2 = 2;
    }
    if (g_save_options.f2 < 1 && clears >= 5) {
        g_save_options.f2 = 1;
    }
    if (old != g_save_options.f2) {
        ret = 1;
    }
    return ret;
}

/* Unlocks extras set 1 by clear conditions */
int save_unlock_set1_by_clears(int clears, int slot)
{
    int old;
    int ret = 0;

    old = g_save_options.f1;
    if (g_save_options.f1 < 1 && clears >= 8) {
        g_save_options.f1 = 1;
    }
    if (g_save_options.f1 < 2 && (g_save_options.unlock_mask & 0x100)) {
        g_save_options.f1 = 2;
    }
    if (g_save_options.f1 < 3 && (g_save_options.unlock_mask & 0x200) &&
        g_player_slot_records[slot].f0 == 0) {
        g_save_options.f1 = 3;
    }
    if (old != g_save_options.f1) {
        ret = 1;
    }
    return ret;
}

/* Unlocks extras sets 3 and 4 by the cleared character */
int save_unlock_set3_4_by_character(void)
{
    int old3;
    int old4;
    int ret = 0;

    old3 = g_save_options.f3;
    old4 = g_save_options.f4;
    if (g_save_options.f3 < 1 && (g_save_options.unlock_mask & 0x100)) {
        g_save_options.f3 = 1;
    }
    if (g_save_options.f4 < 1 && (g_save_options.unlock_mask & 0x200)) {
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

/* Records a clear with a character and updates the unlocks */
void save_record_character_clear(signed char slot)
{
    int count = 0;
    int changed = 0;
    int i;
    int old_mask;
    int chara;

    chara = g_players[slot].chara;
    old_mask = g_save_options.unlock_mask;
    g_save_options.unlock_mask |= 1 << chara;
    if (old_mask != g_save_options.unlock_mask) {
        changed = 1;
    }
    for (i = 0; i < 10; i++) {
        if (g_save_options.unlock_mask & (1 << i)) {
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
