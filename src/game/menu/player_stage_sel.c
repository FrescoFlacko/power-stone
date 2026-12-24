/* @unit 0c0a41a0-0c0a71c4 -extra=a=400 -macsave=1 */
/* Player select, stage select and the VS screen, with UI tasks 0-9 of the opening */
#include "game/game.h"
#include "../include/ps1_ui_constants.h"

/* The stage select keeps its own values from timer[3] on, past the end of GameState.timer[4]:
 * [4] is the padding at 0x12, [5] and [6] are f14[0] and f14[1], [7] is f18. They stay timer[]
 * indexes because the fields' own names compile to different code. */
#define SSEL_SECONDS timer[3] /* time left to choose */
#define SSEL_FRAMES timer[4] /* 60 -> 0 within a second */
#define SSEL_PREV_CURSOR timer[5]
#define SSEL_CURSOR timer[6] /* 0-9, an index into k_ssel_slot_stages */
#define SSEL_REPEAT_DELAY timer[7] /* frames before a held direction repeats */

typedef struct {
    int cur, prev, press;
    char pc[36 - 12];
} Pad;
typedef struct {
    char p0[73];
    signed char last_chara;
    char p74[2];
    signed char continued, rejoined, f4e;
    char p79[85 - 79];
    signed char order[2];
    char p87[90 - 87];
    signed char step[4];
    signed char cursor_turn[2];
    short timer[2];
    signed char pos[20];
} Rec;
typedef struct {
    char p0;
    signed char stage_unlock;
} SaveOpts;
typedef struct {
    Vec3 a, b;
} VecPair;
typedef struct {
    unsigned int held;
    char p4[32];
} PadHeld;
typedef struct {
    int r, g, b;
} Rgb;
extern Fighter g_players[2];
extern Rec g_player_win_records[2];
extern Pad g_pad_buttons[2];
extern GameState g_game_state;
extern GameWork g_game_work;
extern Rgb g_screen_fade_rgb;
extern Rgb k_csel_fade_colors[];
extern float g_csel_cam_eye_x;
extern float g_csel_cam_eye_y;
extern float g_csel_cam_eye_z;
extern float g_csel_cam_target_x;
extern float g_csel_cam_target_y;
extern float g_csel_cam_target_z;
extern void game_reset_objects(void);
extern void bgm_stop_streams(void);
extern void eyecatch_finish(void);
extern void res_switch_scene(int id);
extern void res_load_select_sound_banks(void);
extern void bgm_play_demo_00(void);
extern void fxslot_setup_scene_lights(int a, int b);
extern void cam_set_priority(int a, int b);
extern int cam_request_mode_with_args(char, unsigned char, Vec3 *, Vec3 *);
extern void menu_ui_spawn_01(void);
extern void menu_ui_spawn_02(void);
extern void menu_ui_spawn_03(void);
extern void menu_ui_spawn_04(void);
extern void menu_ui_spawn_05(void);
extern void menu_ui_spawn_06(void);
extern void ui_fade_start(int a, int b, int c, int d);
extern void fx_spawn_bgm_volume_fader(int a, int b, int c, int d);
extern signed char k_cpu_opponent_orders[12][9];
typedef struct Task Task;
struct Task {
    char p0[3];
    signed char side;
    char p4[4];
    signed char state, sub;
    char p10[6];
    void (*func)(void);
    char p20[4];
    Task *next;
};
extern signed char g_csel_valgas_unlocked;
extern char g_ui_task_list_head[];
extern signed char k_csel_slot_chars[], k_csel_char_slots[];
extern char k_fmt_csel_timer_2d[], g_dbg_text_buf[];
extern int sprintf(char *buf, const char *fmt, ...);
extern float math_rand_float(void);
extern void ui_draw_text_stub(char *s, float x, float y, int n, float w, float h);
extern void snd_play_side_se(signed char side, int id);
extern void snd_play_announcer(char, char);
extern void bgm_stop_all(void);
extern void bgm_play_player_select(void);
extern void cam_force_mode_23(int n);
extern void eyecatch_reset(void);
extern void game_clear_step_counters(void);
extern void menu_ui_task_16(void);
extern void menu_ui_spawn_08(void);
void menu_ui_spawn_09(signed char id);
extern void menu_ui_spawn_11(void);
extern void menu_ui_spawn_12(void);
extern void menu_ui_spawn_13(signed char);
extern void menu_ui_spawn_14(signed char);
extern void menu_ui_spawn_15(void);
extern void menu_ui_spawn_17(void);
extern void menu_ui_spawn_18(void);
extern void menu_ui_spawn_19(void);
extern void menu_ui_spawn_20(void);
extern void menu_ui_spawn_22(void);
extern SaveOpts g_save_options;
extern signed char k_csel_announce_names[];
extern signed char k_ssel_stage_slots[];
extern signed char k_ssel_slot_stages[];
extern Vec3 k_ui_task_scale_one;
extern void item_clear_state(void);
extern void game_clear_unread_work_block(void);
extern void obj_system_init(void);
extern GameObject *obj_create(int a, int b, int c, int d);
extern void bgm_play_stage_select(void);
extern void bgm_play_vs(void);
extern void snd_stop_port(int n);
extern void cam_reset_shake(int a, int b, int c, int d);
void menu_ui_task_08(GameObject *o);
extern void menu_ui_spawn_23(GameObject *);
extern void menu_stage_select_spawn_marker(GameObject *);
extern void menu_ui_spawn_24(void);
extern void menu_ui_spawn_25(signed char, signed char, signed char);
extern void menu_ui_spawn_26(GameObject *);
extern void menu_ui_spawn_28(void);
extern void menu_ui_spawn_30(GameObject *);
extern void menu_ui_spawn_31(void);
extern void menu_ui_spawn_32(char);
extern void menu_ui_spawn_33(void);
extern void menu_ui_spawn_35(char);
extern void menu_ui_spawn_36(signed char n);
extern void menu_ui_spawn_38(void);
void menu_player_select_slot_update(Fighter *o);

extern ResModel g_res_csel_open;
extern char g_res_csel_ksel[];
extern Vec3 k_menu_ui_spawn_00_pos;
extern Vec3 k_menu_ui_spawn_00_rot;
extern Vec3 k_menu_ui_spawn_00_scale;
extern Vec3 k_menu_ui_spawn_01_scale;
extern Vec3 k_menu_ui_spawn_02_scale;
extern Vec3 k_menu_ui_spawn_03_scale;
extern Vec3 k_menu_ui_spawn_04_scale;
extern Vec3 k_menu_ui_spawn_05_scale;
extern VecPair k_csel_model2_vecs;
extern short k_ssel_marker_times[];
extern unsigned char g_select_player_mode;
extern PadHeld g_pad_held_by_player[2];
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model_with_pose(ObjPart *, void *, int);
void menu_ui_task_01(GameObject *o);
void menu_ui_task_02(GameObject *o);
void menu_ui_task_03(GameObject *o);
void menu_ui_task_04(GameObject *o);
void menu_ui_task_05(GameObject *o);
void menu_ui_task_09(GameObject *o);
void menu_ui_spawn_10(GameObject *owner);
extern void menu_ui_task_10(GameObject *o);

/* 1 when player side pressed any of A, B, X, Y */
signed char menu_pad_any_button(signed char side)
{
    return ((g_pad_buttons[side].press & BTN_A) || (g_pad_buttons[side].press & BTN_B) ||
            (g_pad_buttons[side].press & BTN_X) || (g_pad_buttons[side].press & BTN_Y))
               ? 1
               : 0;
}

/* The opening before player select; START skips it */
void menu_scene1_update(void)
{
    switch (g_game_work.step[1]) {
    case 0:
        g_game_work.step[1]++;
        g_game_work.step[2] = 0;
        game_reset_objects();
        bgm_stop_streams();
        {
            Rgb *fade = &g_screen_fade_rgb;
            fade->r = fade->g = fade->b = 0;
        }
        eyecatch_finish();
        res_switch_scene(RES_SCENE_SELECT_OPENING);
        res_load_select_sound_banks();
        bgm_play_demo_00();
        fxslot_setup_scene_lights(SCENE_LIGHTS_SELECT, 0);
        g_csel_cam_eye_x = 0.0f;
        g_csel_cam_eye_y = 110.0f;
        g_csel_cam_eye_z = 0.0f;
        g_csel_cam_target_x = 0.0f;
        g_csel_cam_target_y = 110.0f;
        g_csel_cam_target_z = 0.0f;
        cam_set_priority(0, 64);
        cam_request_mode_with_args(23, 64, (Vec3 *)&g_csel_cam_eye_x, (Vec3 *)&g_csel_cam_target_x);
        {
            Rgb *fade = &g_screen_fade_rgb;
            fade->r = fade->g = fade->b = 0;
        }
    case 1:
        g_game_work.step[1]++;
        g_game_state.timer[0] = 180;
        menu_ui_spawn_01();
        menu_ui_spawn_02();
        menu_ui_spawn_03();
        menu_ui_spawn_04();
        menu_ui_spawn_05();
        menu_ui_spawn_06();
        break;
    case 2:
        switch (g_game_state.vs_mode) {
        case SLOT_MASK_P1:
            if (g_pad_buttons[0].press & BTN_START) {
                g_game_state.timer[0] = 0;
            }
            break;
        case SLOT_MASK_P2:
            if (g_pad_buttons[1].press & BTN_START) {
                g_game_state.timer[0] = 0;
            }
            break;
        case SLOT_MASK_BOTH:
            if (g_pad_buttons[0].press & BTN_START) {
                g_game_state.timer[0] = 0;
            }
            if (g_pad_buttons[1].press & BTN_START) {
                g_game_state.timer[0] = 0;
            }
            break;
        }
        if (--g_game_state.timer[0] <= 0) {
            g_game_work.step[1]++;
        }
        if (g_game_state.timer[0] == 16) {
            ui_fade_start(FADE_WHITE, FADE_FLAT, FADE_OUT, 15);
            fx_spawn_bgm_volume_fader(0, 0, 15, 0);
        }
        break;
    default:
        g_game_work.step[0] = PLAY_CHARA_SELECT;
        g_game_work.step[1] = g_game_work.step[2] = g_game_work.step[3] = 0;
        break;
    }
}

/* Sets the stage and the CPU opponent from the win record of a side */
void menu_set_next_cpu_opponent(signed char side)
{
    g_game_state.area = g_game_state.stage =
        k_cpu_opponent_orders[g_player_win_records[side].order[0]]
                             [g_player_win_records[side].order[1]];
    g_players[1 - side].chara = g_game_state.stage;
    g_players[1 - side].pad_no = 1;
    if (g_players[side].chara == g_players[1 - side].chara) {
        if (g_players[side].pad_no == g_players[1 - side].pad_no) {
            g_players[1 - side].pad_no = g_players[1 - side].pad_no == 1 ? 2 : 1;
        }
    }
}

/* Spawns the player select screen and starts its music */
void menu_player_select_init(void)
{
    g_game_work.step[2] = g_game_work.step[3] = 0;
    g_player_win_records[0].step[0] = 0;
    g_player_win_records[1].step[0] = 0;
    g_player_win_records[0].f4e = 0;
    g_player_win_records[1].f4e = 0;
    g_players[0].visible = g_players[1].visible = 0;
    if (g_game_work.versus_mode) {
        g_game_state.last_vs_mode = 0;
        g_game_state.vs_mode = SLOT_MASK_BOTH;
    }
    g_screen_fade_rgb.r = k_csel_fade_colors[0].r;
    g_screen_fade_rgb.g = k_csel_fade_colors[0].g;
    g_screen_fade_rgb.b = k_csel_fade_colors[0].b;
    menu_ui_spawn_17();
    menu_ui_spawn_18();
    menu_ui_spawn_19();
    menu_ui_spawn_20();
    menu_ui_spawn_15();
    menu_ui_spawn_08();
    menu_ui_spawn_09(0);
    menu_ui_spawn_09(1);
    menu_ui_spawn_11();
    menu_ui_spawn_12();
    if (g_csel_valgas_unlocked)
        menu_ui_spawn_22();
    bgm_stop_all();
    bgm_play_player_select();
    snd_play_announcer(0, 23);
    snd_play_announcer(0, 24);
    fxslot_setup_scene_lights(SCENE_LIGHTS_SELECT, 0);
    cam_force_mode_23(2);
    ui_fade_start(FADE_WHITE, FADE_FLAT, FADE_IN, 15);
    eyecatch_finish();
}

/* Runs the joined players until all of them have chosen */
void menu_player_select_update_slots(void)
{
    switch (g_game_state.vs_mode) {
    case SLOT_MASK_P1:
        menu_player_select_slot_update(&g_players[0]);
        break;
    case SLOT_MASK_P2:
        menu_player_select_slot_update(&g_players[1]);
        break;
    case SLOT_MASK_BOTH:
        menu_player_select_slot_update(&g_players[0]);
        menu_player_select_slot_update(&g_players[1]);
        break;
    }
    if (g_game_state.last_vs_mode == g_game_state.vs_mode) {
        g_game_work.step[1]++;
        g_game_work.step[2] = 0;
    }
}

/* Closes the character select and enters the next scene */
void menu_player_select_finish_step(void)
{
    int side;

    switch (g_game_work.step[2]) {
    case 0:
        g_game_work.step[2]++;
        g_game_work.finish_frames = 0;
    case 1:
        g_game_work.finish_frames++;
        if (g_game_work.finish_frames == 40)
            fx_spawn_bgm_volume_fader(0, 0, 20, 0);
        if (g_game_work.finish_frames >= 60)
            g_game_work.step[2]++;
        break;
    case 2:
        if (g_game_state.vs_mode <= SLOT_MASK_P2 &&
            g_player_win_records[g_game_state.vs_mode - 1].rejoined) {
            g_game_work.step[2]++;
            g_game_state.join_locked = 1;
            g_game_state.timer[0] = 31;
            side = g_game_state.vs_mode - 1;
            menu_set_next_cpu_opponent(side);
            g_game_state.eyecatch_on = 1;
            eyecatch_reset();
        } else {
            g_game_work.step[0] = PLAY_STAGE_SELECT;
            g_game_work.step[1] = 0;
            g_game_work.step[2] = 0;
            g_game_work.step[3] = 1;
        }
        break;
    case 3:
        if (--g_game_state.timer[0] <= 0)
            g_game_work.step[2]++;
        break;
    default:
        g_game_work.step[0] = PLAY_MATCH;
        g_game_work.step[1] = 0;
        game_clear_step_counters();
        break;
    }
}

/* One player's choice of a character: cursor, countdown, colour, then the panel's page */
void menu_player_select_slot_update(Fighter *fighter)
{
    signed char unlocked;
    Task *task;

    switch (g_player_win_records[fighter->slot].step[0]) {
    case 0:
        g_player_win_records[fighter->slot].step[0]++;
        g_player_win_records[fighter->slot].timer[0] = 20;
        g_player_win_records[fighter->slot].timer[1] = 60;
        if (g_game_state.last_vs_mode & (fighter->slot + 1)) {
            g_player_win_records[fighter->slot].pos[0] = k_csel_char_slots[fighter->chara];
        } else if (!g_player_win_records[fighter->slot].continued) {
            g_player_win_records[fighter->slot].pos[0] = fighter->slot == 0 ? 1 : 8;
            g_player_win_records[fighter->slot].order[0] =
                (unsigned int)(math_rand_float() * RAND_SPAN) % 8;
        } else {
            g_player_win_records[fighter->slot].pos[0] =
                k_csel_char_slots[g_player_win_records[fighter->slot].last_chara];
        }
        fighter->chara = k_csel_slot_chars[g_player_win_records[fighter->slot].pos[0]];
        menu_ui_spawn_14(fighter->slot);
        break;
    case 1:
        if (~g_game_state.last_vs_mode & (fighter->slot + 1)) {
            g_player_win_records[fighter->slot].step[0]++;
            fighter->pad_no = 0;
            menu_ui_spawn_13(fighter->slot);
        }
        break;
    case 2:
        unlocked = g_csel_valgas_unlocked;
        if (g_pad_buttons[fighter->slot].press & BTN_RIGHT) {
            g_player_win_records[fighter->slot].pos[0]++;
            switch (unlocked) {
            case 0:
                if (g_player_win_records[fighter->slot].pos[0] > 8)
                    g_player_win_records[fighter->slot].pos[0] = 1;
                break;
            case 1:
                if (g_player_win_records[fighter->slot].pos[0] > 8)
                    g_player_win_records[fighter->slot].pos[0] = 0;
                break;
            case 2:
                if (g_player_win_records[fighter->slot].pos[0] > 9)
                    g_player_win_records[fighter->slot].pos[0] = 0;
                break;
            case 3:
                if (g_game_work.versus_mode) {
                    if (g_player_win_records[fighter->slot].pos[0] == 10 &&
                        fighter->opponent->chara == CHARA_VALGAS_BOSS)
                        g_player_win_records[fighter->slot].pos[0]++;
                    if (g_player_win_records[fighter->slot].pos[0] > 10)
                        g_player_win_records[fighter->slot].pos[0] = 0;
                } else {
                    if (g_player_win_records[fighter->slot].pos[0] > 9)
                        g_player_win_records[fighter->slot].pos[0] = 0;
                }
                break;
            }
            snd_play_side_se(fighter->slot, SE_SELECT_MOVE);
        } else if (g_pad_buttons[fighter->slot].press & BTN_LEFT) {
            g_player_win_records[fighter->slot].pos[0]--;
            switch (unlocked) {
            case 0:
                if (g_player_win_records[fighter->slot].pos[0] < 1)
                    g_player_win_records[fighter->slot].pos[0] = 8;
                break;
            case 1:
                if (g_player_win_records[fighter->slot].pos[0] < 0)
                    g_player_win_records[fighter->slot].pos[0] = 8;
                break;
            case 2:
                if (g_player_win_records[fighter->slot].pos[0] < 0)
                    g_player_win_records[fighter->slot].pos[0] = 9;
                break;
            case 3:
                if (g_game_work.versus_mode) {
                    if (g_player_win_records[fighter->slot].pos[0] < 0)
                        g_player_win_records[fighter->slot].pos[0] = 10;
                    if (g_player_win_records[fighter->slot].pos[0] == 10 &&
                        fighter->opponent->chara == CHARA_VALGAS_BOSS)
                        g_player_win_records[fighter->slot].pos[0]--;
                } else {
                    if (g_player_win_records[fighter->slot].pos[0] < 0)
                        g_player_win_records[fighter->slot].pos[0] = 9;
                }
                break;
            }
            snd_play_side_se(fighter->slot, SE_SELECT_MOVE);
        }
        fighter->chara = k_csel_slot_chars[g_player_win_records[fighter->slot].pos[0]];
        if (g_player_win_records[fighter->slot].timer[0]) {
            if (--g_player_win_records[fighter->slot].timer[1] == 0) {
                g_player_win_records[fighter->slot].timer[1] = 60;
                g_player_win_records[fighter->slot].timer[0]--;
            }
        }
        sprintf(g_dbg_text_buf, k_fmt_csel_timer_2d, g_player_win_records[fighter->slot].timer[0]);
        ui_draw_text_stub(g_dbg_text_buf, !fighter->slot ? 208 : 400, 280.0f, 1, 1.0f, 1.0f);
        if (menu_pad_any_button(fighter->slot) ||
            g_player_win_records[fighter->slot].timer[0] == 0) {
            g_game_work.chara_counts[fighter->chara]++;
            snd_play_side_se(fighter->slot, SE_SELECT_DECIDE);
            if (g_pad_buttons[fighter->slot].press != BTN_B) {
                fighter->pad_no = 1;
                if (fighter->chara == fighter->opponent->chara && fighter->opponent->pad_no == 1) {
                    switch (g_game_state.vs_mode) {
                    case SLOT_MASK_NONE:
                    case SLOT_MASK_BOTH:
                        fighter->pad_no = 2;
                        break;
                    case SLOT_MASK_P1:
                    case SLOT_MASK_P2:
                        fighter->opponent->pad_no = 2;
                        break;
                    }
                }
            } else {
                fighter->pad_no = 2;
                if (fighter->chara == fighter->opponent->chara && fighter->opponent->pad_no == 2) {
                    switch (g_game_state.vs_mode) {
                    case SLOT_MASK_NONE:
                    case SLOT_MASK_BOTH:
                        fighter->pad_no = 1;
                        break;
                    case SLOT_MASK_P1:
                    case SLOT_MASK_P2:
                        fighter->opponent->pad_no = 1;
                        break;
                    }
                }
            }
            g_player_win_records[fighter->slot].step[0] += 3;
        }
        break;
    case 3:
        if (--g_player_win_records[fighter->slot].timer[1] <= 0) {
            g_player_win_records[fighter->slot].step[0]++;
            g_player_win_records[fighter->slot].timer[0] = 20;
            g_player_win_records[fighter->slot].timer[1] = 60;
        }
        break;
    case 4:
        if (g_pad_buttons[fighter->slot].press & BTN_DIRS) {
            task = *(Task **)g_ui_task_list_head;
            goto test;
        next:
            task = task->next;
        test:
            if (task->func != menu_ui_task_16 || task->side != fighter->slot)
                goto next;
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U)
                task = task->next;
            if (task->state == 2 && task->sub == 0)
                g_player_win_records[fighter->slot].cursor_turn[0] ^= 1;
        }
        if (g_player_win_records[fighter->slot].timer[0]) {
            if (--g_player_win_records[fighter->slot].timer[1] == 0) {
                g_player_win_records[fighter->slot].timer[1] = 60;
                g_player_win_records[fighter->slot].timer[0]--;
            }
        }
        sprintf(g_dbg_text_buf, k_fmt_csel_timer_2d, g_player_win_records[fighter->slot].timer[0]);
        ui_draw_text_stub(g_dbg_text_buf, !fighter->slot ? 240 : 400, 280.0f, 1, 1.0f, 1.0f);
        if (menu_pad_any_button(fighter->slot) ||
            g_player_win_records[fighter->slot].timer[0] == 0) {
            g_player_win_records[fighter->slot].step[0]++;
        }
        break;
    default:
        g_game_state.older_vs_mode = g_game_state.last_vs_mode;
        g_game_state.last_vs_mode |= fighter->slot + 1;
        g_player_win_records[fighter->slot].last_chara = fighter->chara;
        break;
    }
}

/* Player select: start, choose, finish */
void menu_player_select_scene_update(void)
{
    switch (g_game_work.step[1]) {
    case 0:
        g_game_work.step[1] = 2;
        item_clear_state();
        game_clear_unread_work_block();
        obj_system_init();
        res_switch_scene(RES_SCENE_PLAYER_SELECT);
        menu_player_select_init();
        break;
    case 1:
        g_game_work.step[1]++;
        item_clear_state();
        game_clear_unread_work_block();
        obj_system_init();
        res_load_select_sound_banks();
        res_switch_scene(RES_SCENE_PLAYER_SELECT);
        g_game_state.eyecatch_on = 0;
        menu_player_select_init();
        break;
    case 2:
        menu_player_select_update_slots();
        break;
    default:
        menu_player_select_finish_step();
        break;
    }
}

/* START from player side skips the rest of the screen */
int menu_check_start_button(signed char side)
{
    if (g_pad_buttons[side].press & BTN_START) {
        g_game_work.step[1] = SELECT_PHASE_SKIP;
        g_game_work.step[2] = 0;
        menu_set_next_cpu_opponent(side);
        return 1;
    }
    return 0;
}

/* START from either player skips the rest of the screen */
int menu_check_start_any_pad(void)
{
    if ((g_pad_buttons[0].press & BTN_START) || (g_pad_buttons[1].press & BTN_START)) {
        g_game_work.step[1] = SELECT_PHASE_SKIP;
        g_game_work.step[2] = 0;
        return 1;
    }
    return 0;
}

/* The START test for the players who joined */
int menu_check_start_for_mode(void)
{
    switch (g_game_state.vs_mode) {
    case SLOT_MASK_P1:
    case SLOT_MASK_P2:
        if (menu_check_start_button(g_game_state.vs_mode - 1))
            return 1;
        break;
    case SLOT_MASK_NONE:
    case SLOT_MASK_BOTH:
    default:
        if (menu_check_start_any_pad())
            return 1;
        break;
    }
    return 0;
}

/* Sends the game work to the stage select scene */
void menu_go_to_stage_select(void)
{
    g_game_work.step[0] = PLAY_STAGE_SELECT;
    g_game_work.step[1] = g_game_work.step[2] = g_game_work.step[3] = 0;
}

/* The stage select's cursor task (UI task 8) */
Task *menu_find_cursor_task(void)
{
    Task *task = *(Task **)g_ui_task_list_head;
    goto test;
next:
    task = task->next;
test:
    if (task->func != (void (*)(void))menu_ui_task_08)
        goto next;
    return task;
}

/* Spawns the objects that follow the cursor task */
void menu_stage_select_spawn_ui(void)
{
    Task *task = menu_find_cursor_task();
    if (task) {
        menu_ui_spawn_23((GameObject *)task);
        menu_stage_select_spawn_marker((GameObject *)task);
        menu_ui_spawn_26((GameObject *)task);
        menu_ui_spawn_30((GameObject *)task);
    }
}

/* Stage select: stops the music and chooses the free or the automatic select */
void menu_stage_select_start_step(void)
{
    switch (g_game_work.step[2]) {
    case 0:
        g_game_work.step[2]++;
        bgm_stop_streams();
        break;
    }
    switch (g_game_state.vs_mode) {
    case SLOT_MASK_NONE:
    case SLOT_MASK_BOTH:
        g_game_work.step[1] = SSEL_PHASE_VERSUS;
        g_game_work.step[2] = 0;
        g_game_work.step[3] = 0;
        break;
    case SLOT_MASK_P1:
    case SLOT_MASK_P2:
    default:
        g_game_work.step[1] = SSEL_PHASE_SINGLE;
        g_game_work.step[2] = 0;
        break;
    }
}

/* Versus stage select: music, camera and a 30-frame wait */
void menu_stage_select_init(signed char side)
{
    switch (g_game_work.step[3]) {
    case 0:
        g_game_work.step[3]++;
        bgm_play_stage_select();
        g_game_state.SSEL_SECONDS = 30;
        cam_force_mode_23(1);
        menu_ui_spawn_24();
        menu_ui_spawn_28();
        menu_ui_spawn_35(side);
        menu_stage_select_spawn_ui();
    case 1:
        if (--g_game_state.SSEL_SECONDS <= 0)
            g_game_work.step[3]++;
        break;
    default:
        g_game_work.step[2]++;
        g_game_work.step[3] = 0;
        break;
    }
}

/* Stage select: moves the cursor and skips locked stages */
void menu_stage_select_move_cursor(signed char dir, signed char side)
{
    if (dir == 0) {
        g_game_state.SSEL_CURSOR++;
        switch (g_save_options.stage_unlock) {
        case 0:
        default:
            if (g_game_state.SSEL_CURSOR == 2)
                g_game_state.SSEL_CURSOR++;
            else if (g_game_state.SSEL_CURSOR == 7)
                g_game_state.SSEL_CURSOR++;
            break;
        case 1:
            if (g_game_state.SSEL_CURSOR == 7)
                g_game_state.SSEL_CURSOR++;
            break;
        case 2:
        case 3:
            break;
        }
        if (g_game_state.SSEL_CURSOR > 9)
            g_game_state.SSEL_CURSOR = 0;
    } else {
        g_game_state.SSEL_CURSOR--;
        switch (g_save_options.stage_unlock) {
        case 0:
        default:
            if (g_game_state.SSEL_CURSOR == 2)
                g_game_state.SSEL_CURSOR--;
            else if (g_game_state.SSEL_CURSOR == 7)
                g_game_state.SSEL_CURSOR--;
            break;
        case 1:
            if (g_game_state.SSEL_CURSOR == 7)
                g_game_state.SSEL_CURSOR--;
            break;
        case 2:
        case 3:
            break;
        }
        if (g_game_state.SSEL_CURSOR < 0)
            g_game_state.SSEL_CURSOR = 9;
    }
    snd_play_side_se(side, SE_SELECT_MOVE);
}

/* Stage select: timer, cursor input and choice */
void menu_stage_select_pick_step(signed char side)
{
    Task *task;
    short cursor;

    switch (g_game_work.step[3]) {
    case 0:
        g_game_work.step[3]++;
        g_game_work.step[4] = 0;
        g_game_state.SSEL_SECONDS = 20;
        g_game_state.SSEL_FRAMES = 60;
        g_game_state.SSEL_CURSOR = k_ssel_stage_slots[g_players[side].chara];
        g_game_state.stage = k_ssel_slot_stages[g_game_state.SSEL_CURSOR];
        if (g_players[0].chara == CHARA_VALGAS_BOSS || g_players[1].chara == CHARA_VALGAS_BOSS) {
            g_game_state.SSEL_CURSOR = k_ssel_stage_slots[9];
            g_game_state.stage = STAGE_LAST_BOSS;
        }
    case 1:
        if (g_game_state.SSEL_SECONDS) {
            if (--g_game_state.SSEL_FRAMES == 0) {
                g_game_state.SSEL_FRAMES = 60;
                g_game_state.SSEL_SECONDS--;
            }
        }
        switch (g_game_work.step[4]) {
        case 0:
            task = *(Task **)g_ui_task_list_head;
            goto test;
        next:
            task = task->next;
        test:
            if (task->func != (void (*)(void))menu_ui_task_08)
                goto next;
            if (task->state == 2 && task->sub == 3) {
                g_game_work.step[4]++;
            } else {
                g_game_state.SSEL_REPEAT_DELAY = 20;
                if (g_pad_buttons[side].press & BTN_RIGHT) {
                    cursor = g_game_state.SSEL_CURSOR + 1;
                    if (cursor > 9)
                        cursor = 0;
                    if (g_game_state.SSEL_PREV_CURSOR == cursor) {
                        g_game_state.SSEL_PREV_CURSOR = g_game_state.SSEL_CURSOR;
                        menu_stage_select_move_cursor(0, side);
                    }
                } else if (g_pad_buttons[side].press & BTN_LEFT) {
                    cursor = g_game_state.SSEL_CURSOR - 1;
                    if (cursor < 0)
                        cursor = 9;
                    if (g_game_state.SSEL_PREV_CURSOR == cursor) {
                        g_game_state.SSEL_PREV_CURSOR = g_game_state.SSEL_CURSOR;
                        menu_stage_select_move_cursor(1, side);
                    }
                }
            }
            g_game_state.stage = k_ssel_slot_stages[g_game_state.SSEL_CURSOR];
            break;
        case 1:
            if (g_players[0].chara == CHARA_VALGAS_BOSS ||
                g_players[1].chara == CHARA_VALGAS_BOSS) {
                g_game_state.stage = STAGE_LAST_BOSS;
                g_game_work.step[3]++;
                g_game_work.step[4] = 0;
            } else if (g_game_state.SSEL_SECONDS <= 0 || menu_pad_any_button(side)) {
                g_game_work.step[3]++;
                g_game_work.step[4] = 0;
                snd_play_side_se(side, SE_SELECT_DECIDE);
                g_game_state.stage = k_ssel_slot_stages[g_game_state.SSEL_CURSOR];
                g_game_work.stage_counts[g_game_state.stage]++;
            } else {
                g_game_state.SSEL_PREV_CURSOR = g_game_state.SSEL_CURSOR;
                if (g_game_state.SSEL_REPEAT_DELAY) {
                    g_game_state.SSEL_REPEAT_DELAY--;
                    if (g_pad_buttons[side].press & BTN_RIGHT) {
                        menu_stage_select_move_cursor(0, side);
                        g_game_work.step[4]--;
                    } else if (g_pad_buttons[side].press & BTN_LEFT) {
                        menu_stage_select_move_cursor(1, side);
                        g_game_work.step[4]--;
                    }
                } else {
                    if (g_pad_buttons[side].cur & BTN_RIGHT) {
                        menu_stage_select_move_cursor(0, side);
                        g_game_work.step[4]--;
                    } else if (g_pad_buttons[side].cur & BTN_LEFT) {
                        menu_stage_select_move_cursor(1, side);
                        g_game_work.step[4]--;
                    }
                }
                g_game_state.stage = k_ssel_slot_stages[g_game_state.SSEL_CURSOR];
            }
            break;
        }
        sprintf(g_dbg_text_buf, k_fmt_csel_timer_2d, g_game_state.SSEL_SECONDS);
        ui_draw_text_stub(g_dbg_text_buf, !side ? 260 : 380, 280.0f, 1, 1.0f, 1.0f);
        break;
    default:
        g_game_work.step[2]++;
        g_game_work.step[3] = 0;
        break;
    }
}

/* Stage select: waits for the end of the choice animation */
void menu_stage_select_confirm_step(void)
{
    register Task *task;

    switch (g_game_work.step[3]) {
    case 0:
        g_game_work.step[3]++;
        g_game_work.step[4] = 0;
    case 1:
        switch (g_game_work.step[4]) {
        case 0:
            task = *(Task **)g_ui_task_list_head;
            goto test;
        next:
            task = task->next;
        test:
            if (task->func != (void (*)(void))menu_ui_task_08)
                goto next;
            if (task->state == 2 && task->sub == 3) {
                g_game_work.step[4]++;
                g_game_state.timer[0] = 60;
            }
            break;
        case 1:
            if (--g_game_state.timer[0] <= 0)
                g_game_work.step[4]++;
            break;
        case 2:
            g_game_work.step[3]++;
            g_game_work.step[4] = 0;
            break;
        }
        break;
    default:
        g_game_work.step[2]++;
        g_game_work.step[3] = 0;
        break;
    }
}

/* Stage select by a player: dispatches the steps */
void menu_stage_select_free_dispatch(void)
{
    signed char side;

    switch (g_game_state.older_vs_mode ^ g_game_state.last_vs_mode) {
    case 1:
        side = 0;
        break;
    case 2:
        side = 1;
        break;
    default:
        side = 0;
        break;
    }
    switch (g_game_work.step[2]) {
    case 0:
        menu_stage_select_init(side);
        break;
    case 1:
        menu_stage_select_pick_step(side);
        break;
    case 2:
        menu_stage_select_confirm_step();
        break;
    default:
        g_game_work.step[1] = SSEL_PHASE_VS_SCREEN;
        g_game_work.step[2] = 0;
        break;
    }
}

/* Automatic stage select: chooses the first step */
void menu_stage_select_auto_start(void)
{
    switch (g_game_work.step[3]) {
    case 0:
        g_game_work.step[2] = 2;
        break;
    default:
        g_game_work.step[2] = 1;
        break;
    }
    g_game_work.step[3] = 0;
}

/* One-player stage select: shows the computer's next opponent and its stage */
void menu_stage_select_open(signed char side)
{
    switch (g_game_work.step[3]) {
    case 0:
        g_game_work.step[3]++;
        g_game_work.step[4] = 0;
        bgm_play_stage_select();
        g_game_state.stage = k_cpu_opponent_orders[g_player_win_records[side].order[0]]
                                                  [g_player_win_records[side].order[1]];
        g_game_state.area = g_game_state.stage;
        menu_ui_spawn_28();
        menu_stage_select_spawn_ui();
        g_game_state.timer[0] = 30;
        cam_force_mode_23(1);
        break;
    case 1:
        if (--g_game_state.timer[0] <= 0)
            g_game_work.step[3]++;
        break;
    case 2:
    default:
        g_game_work.step[2] += 2;
        g_game_work.step[3] = 0;
        break;
    }
}

/* Runs the stage select scene: loads it and spawns its models, waits 65 frames, announces the next
   opponent in one-player games, shows the final-stage step after seven wins, and moves on to the
   next step. */
void menu_stage_select_state_step(signed char side)
{
    switch (g_game_work.step[3]) {
    case 0:
        g_game_work.step[3]++;
        g_game_work.step[4] = 0;
        g_players[0].visible = g_players[1].visible = 0;
        item_clear_state();
        game_clear_unread_work_block();
        obj_system_init();
        fxslot_setup_scene_lights(SCENE_LIGHTS_SELECT, 0);
        g_screen_fade_rgb.r = k_csel_fade_colors[0].r;
        g_screen_fade_rgb.g = k_csel_fade_colors[0].g;
        g_screen_fade_rgb.b = k_csel_fade_colors[0].b;
        res_switch_scene(RES_SCENE_STAGE_SELECT);
        res_load_select_sound_banks();
        bgm_play_stage_select();
        g_game_state.eyecatch_on = 0;
        menu_ui_spawn_08();
        menu_ui_spawn_09(0);
        menu_ui_spawn_09(1);
        menu_ui_spawn_11();
        menu_ui_spawn_12();
        menu_ui_spawn_28();
        menu_stage_select_spawn_ui();
        cam_force_mode_23(3);
        g_game_state.timer[0] = 65;
    case 1:
        if (--g_game_state.timer[0] < 0) {
            g_game_work.step[3]++;
            g_game_work.step[4] = 0;
        }
        break;
    case 2:
        switch (g_game_work.step[4]) {
        case 0:
            if (g_game_state.vs_kind == SLOT_MASK_BOTH) {
                g_game_work.step[4] = 99;
            } else {
                g_game_work.step[4]++;
                menu_ui_spawn_31();
                g_game_state.timer[0] = 70;
                if (g_player_win_records[side].order[1] > 0) {
                    menu_ui_spawn_25(side, g_player_win_records[side].order[1] - 1, 7);
                    menu_ui_spawn_36(g_player_win_records[side].order[1]);
                }
            }
        case 1:
            if (--g_game_state.timer[0] <= 0)
                g_game_work.step[4]++;
            break;
        default:
            if (g_player_win_records[side].order[1] >= 7) {
                g_game_work.step[3]++;
                g_game_work.step[4] = 0;
            } else {
                g_game_work.step[3] += 2;
            }
            break;
        }
        break;
    case 3:
        g_game_work.step[3]++;
        if (!g_player_win_records[side].pos[16])
            menu_ui_spawn_38();
        break;
    default:
        g_game_work.step[2]++;
        g_game_work.step[3] = 0;
        break;
    }
}

/* Automatic stage select: sets the next CPU opponent and plays the animation */
void menu_stage_select_auto_next_step(signed char side)
{
    Task *task;

    switch (g_game_work.step[3]) {
    case 0:
        g_game_work.step[3]++;
    case 1:
        g_game_work.step[3]++;
        g_game_work.step[4] = 0;
        menu_set_next_cpu_opponent(side);
        break;
    case 2:
        switch (g_game_work.step[4]) {
        case 0:
            task = menu_find_cursor_task();
            if (task->state == 2 && task->sub == 3) {
                g_game_work.step[4]++;
                g_game_state.timer[0] = 60;
                if (g_player_win_records[side].order[1] == 7 &&
                    g_player_win_records[side].pos[16] == 0) {
                    cam_reset_shake(5, 60, 2, 5);
                    g_player_win_records[side].pos[16] = 1;
                    g_game_state.timer[0] = 120;
                }
            }
            break;
        case 1:
            if (--g_game_state.timer[0] <= 0)
                g_game_work.step[4]++;
            break;
        default:
            g_game_work.step[3]++;
            g_game_work.step[4] = 0;
            if (g_player_win_records[side].order[1] >= 7)
                menu_ui_spawn_25(side, g_player_win_records[side].order[1], 8);
            else
                menu_ui_spawn_25(side, g_player_win_records[side].order[1], 7);
            if (g_player_win_records[side].order[1] > 0 &&
                g_player_win_records[side].order[1] <= 10)
                menu_ui_spawn_36(g_player_win_records[side].order[1]);
            break;
        }
        break;
    case 3:
        switch (g_game_work.step[4]) {
        case 0:
            g_game_work.step[4]++;
            g_game_state.timer[0] = 120;
        case 1:
            if (--g_game_state.timer[0] <= 0) {
                g_game_work.step[4]++;
                g_game_state.timer[0] = 120;
            }
            break;
        case 2:
            if (g_pad_buttons[side].press & BTN_AXY)
                g_game_state.timer[0] = 1;
            if (--g_game_state.timer[0] <= 0)
                g_game_work.step[4]++;
            break;
        default:
            g_game_work.step[3]++;
            g_game_work.step[4] = 0;
            g_game_state.timer[0] = 30;
            break;
        }
        break;
    case 4:
        if (--g_game_state.timer[0] <= 0) {
            g_game_work.step[3]++;
            g_game_work.step[4] = 0;
        }
        break;
    default:
        g_game_work.step[2] = 99;
        g_game_work.step[3] = 0;
        break;
    }
}

/* One-player stage select: steps */
void menu_stage_select_step_dispatch(void)
{
    signed char side = g_game_state.vs_mode - 1;

    switch (g_game_work.step[2]) {
    case 0:
        menu_stage_select_auto_start();
        break;
    case 1:
        menu_stage_select_open(side);
        menu_check_start_for_mode();
        break;
    case 2:
        menu_stage_select_state_step(side);
        if (g_game_work.step[3] > 1)
            menu_check_start_for_mode();
        break;
    case 3:
        menu_stage_select_auto_next_step(side);
        menu_check_start_for_mode();
        break;
    default:
        g_game_work.step[1] = SSEL_PHASE_VS_SCREEN;
        g_game_work.step[2] = 0;
        break;
    }
}

void menu_vs_intro_step(void)
{
    switch (g_game_work.step[3]) {
    case 0:
        g_game_work.step[3]++;
        g_game_work.step_timer = 30;
        cam_reset_shake(0, 0, 99, 0);
    case 1:
        if (--g_game_work.step_timer < 0) {
            g_game_work.step[3]++;
            bgm_stop_streams();
            snd_stop_port(4);
            bgm_play_vs();
        }
        break;
    default:
        g_game_work.step[2]++;
        g_game_work.step[3] = 0;
        break;
    }
}

/* VS screen: the announcer calls the first name, "versus" and the second name */
void menu_vs_announce_names(void)
{
    switch (g_game_work.step[3]) {
    case 0:
        g_game_work.step[3]++;
        g_game_work.step_timer = 0;
        menu_ui_spawn_32(0);
        menu_ui_spawn_32(1);
        menu_ui_spawn_33();
    case 1:
        if (g_game_work.step_timer == 0) {
            if (((signed char)g_game_work.region) && g_players[0].chara == CHARA_FALCON)
                snd_play_announcer(0, g_players[0].chara + 10);
            else
                snd_play_announcer(0, k_csel_announce_names[g_players[0].chara]);
        }
        if (g_game_work.step_timer == 40)
            snd_play_announcer(0, ANNOUNCE_VERSUS);
        if (g_game_work.step_timer == 80) {
            if (((signed char)g_game_work.region) != 0 && !g_players[1].chara)
                snd_play_announcer(1, g_players[1].chara + 10);
            else
                snd_play_announcer(1, k_csel_announce_names[g_players[1].chara]);
        }
        if (++g_game_work.step_timer > 160)
            g_game_work.step[3]++;
        break;
    default:
        g_game_work.step[2]++;
        g_game_work.step[3] = 0;
        break;
    }
}

/* Versus screen: intro, then the names of the fighters */
void menu_vs_screen_dispatch(void)
{
    switch (g_game_work.step[2]) {
    case 0:
        menu_vs_intro_step();
        break;
    case 1:
        menu_vs_announce_names();
        break;
    default:
        g_game_work.step[1]++;
        g_game_work.step[2] = 0;
        break;
    }
    menu_check_start_for_mode();
}

/* Closes the stage select and starts the battle load */
void menu_stage_select_finish_step(void)
{
    switch (g_game_work.step[2]) {
    case 0:
        g_game_work.step[2]++;
        g_game_work.step[3] = 0;
        g_game_state.timer[0] = 31;
        g_game_state.eyecatch_on = 1;
        eyecatch_reset();
        fx_spawn_bgm_volume_fader(0, 0, 20, 0);
        break;
    case 1:
        if (--g_game_state.timer[0] <= 0)
            g_game_work.step[2]++;
        break;
    default:
        g_game_state.join_locked = 1;
        g_game_work.step[0] = PLAY_MATCH;
        g_game_work.step[1] = SSEL_PHASE_START;
        g_game_work.step[2] = 0;
        g_game_work.step[3] = 0;
        g_game_work.step[4] = 0;
        game_clear_step_counters();
        bgm_stop_all();
        break;
    }
}

/* Stage select: start, choose, VS screen, finish */
void menu_stage_select_scene_update(void)
{
    switch (g_game_work.step[1]) {
    case SSEL_PHASE_START:
        menu_stage_select_start_step();
        break;
    case SSEL_PHASE_VERSUS:
        menu_stage_select_free_dispatch();
        break;
    case SSEL_PHASE_SINGLE:
        menu_stage_select_step_dispatch();
        break;
    case SSEL_PHASE_VS_SCREEN:
        menu_vs_screen_dispatch();
        break;
    default:
        menu_stage_select_finish_step();
        break;
    }
}

/* A bare UI object with scale 1 */
GameObject *ui_task_create(void)
{
    Vec3 scale;
    GameObject *obj;

    scale = k_ui_task_scale_one;
    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->scale = scale;
    }
    return obj;
}
extern Vec3 k_menu_ui_spawn_06_scale;
void menu_ui_task_06(GameObject *o);
extern Vec3 k_menu_ui_spawn_07_scale;
void menu_ui_task_07(GameObject *o);

GameObject *menu_ui_spawn_00(void)
{
    Vec3 pos;
    Vec3 rot;
    Vec3 scale;
    GameObject *obj;

    pos = k_menu_ui_spawn_00_pos;
    rot = k_menu_ui_spawn_00_rot;
    scale = k_menu_ui_spawn_00_scale;
    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 2)) != 0) {
        obj->active = 1;
        obj->visible = obj->slot = 0;
        obj->flags = DRAW_HIDDEN;
        obj->state = obj->sub = obj->step = obj->step2 = 0;
        obj->pos = pos;
        obj->acc = pos;
        obj->vel = pos;
        obj->timer = 0;
        obj->count_a = 0;
        *(Vec3 *)&obj->part[0]->rot.x = rot;
        obj->scale = scale;
        obj->part[0]->scale = scale;
    }
    return obj;
}

void menu_ui_spawn_01(void)
{
    Vec3 scale;
    GameObject *obj;

    scale = k_menu_ui_spawn_01_scale;
    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->scale = scale;
        obj->update = menu_ui_task_01;
    }
}

void menu_ui_task_01(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 120;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj_part_set_model_with_pose(obj->part[0], &g_res_csel_open, 0);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    case 1:
        if (g_game_work.step[0] >= PLAY_CHARA_SELECT) {
            obj->state++;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

void menu_ui_spawn_02(void)
{
    Vec3 scale;
    GameObject *obj;

    scale = k_menu_ui_spawn_02_scale;
    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->scale = scale;
        obj->update = menu_ui_task_02;
    }
}

void menu_ui_task_02(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 15;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj_part_set_model_with_pose(obj->part[0], &g_res_csel_open, 1);
        obj->part[0]->rot.x = obj->part[0]->rot.y = obj->part[0]->rot.z = 0;
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    case 1:
        if (--obj->timer <= 0) {
            obj->state++;
            obj->timer = 30;
        }
        break;
    case 2:
        if (g_game_work.step[0] >= PLAY_CHARA_SELECT) {
            obj->state++;
        } else {
            switch (obj->sub) {
            case 0:
                if (obj->timer) {
                    obj->timer--;
                    obj->part[0]->rot.z += 0x444;
                    obj->part[0]->rot.z &= ANGLE_MASK;
                    if (obj->part[0]->rot.z > ANGLE_180)
                        obj->part[0]->rot.z = ANGLE_180;
                } else {
                    obj->sub++;
                }
                break;
            case 1:
                break;
            }
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

void menu_ui_spawn_03(void)
{
    Vec3 scale;
    GameObject *obj;

    scale = k_menu_ui_spawn_03_scale;
    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->scale = scale;
        obj->update = menu_ui_task_03;
    }
}

void menu_ui_task_03(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 15;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj_part_set_model_with_pose(obj->part[0], &g_res_csel_open, 2);
        obj->part[0]->rot.x = obj->part[0]->rot.y = 0;
        obj->part[0]->rot.z = 0;
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    case 1:
        if (--obj->timer <= 0) {
            obj->state++;
            obj->timer = 30;
        }
        break;
    case 2:
        if (g_game_work.step[0] >= PLAY_CHARA_SELECT) {
            obj->state++;
        } else {
            switch (obj->sub) {
            case 0:
                if (obj->timer) {
                    obj->timer--;
                    obj->part[0]->rot.z += 0x444;
                    obj->part[0]->rot.z &= ANGLE_MASK;
                    if (obj->part[0]->rot.z > ANGLE_90)
                        obj->part[0]->rot.z = ANGLE_90;
                } else {
                    obj->sub++;
                }
                break;
            case 1:
                break;
            }
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

void menu_ui_spawn_04(void)
{
    Vec3 scale;
    GameObject *obj;

    scale = k_menu_ui_spawn_04_scale;
    if ((obj = obj_create(OBJ_CLASS_FX, 1, 2, 0)) != 0) {
        obj->active = 1;
        obj->scale = scale;
        obj->update = menu_ui_task_04;
    }
}

/* Opens the character select's door model: it appears after 15 frames, turns up to half a turn and
   stretches upwards, then flattens from frame 30. It ends when character select starts. */
void menu_ui_task_04(GameObject *obj)
{
    int i;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 15;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->pos.y = -10.0f;
        i = 0;
        while (1) {
            obj_part_set_model_with_pose(obj->part[i], &g_res_csel_open, i + 3);
            obj->part[i]->rot.x = obj->part[i]->rot.y = obj->part[i]->rot.z = 0;
            obj->part[i]->active = 1;
            obj->part[i]->flags = DRAW_POS_ROT;
            i++;
            if (i >= 2)
                break;
        }
        obj->scale.x = 0.5f;
        obj->scale.y = 0.0f;
        obj->scale.z = 0.5f;
    case 1:
        if (--obj->timer <= 0) {
            obj->state++;
            obj->visible = 1;
            obj->timer = 0;
        }
        break;
    case 2:
        if (g_game_work.step[0] >= PLAY_CHARA_SELECT) {
            obj->state++;
        } else {
            obj->part[0]->rot.z += 0x444;
            obj->part[0]->rot.z &= ANGLE_MASK;
            if (obj->part[0]->rot.z > ANGLE_180)
                obj->part[0]->rot.z = ANGLE_180;
            obj->timer++;
            if (obj->timer < 30) {
                obj->scale.x += 0.049999997f;
                if (obj->scale.x >= 1.0f)
                    obj->scale.x = 1.0f;
                obj->scale.y += 0.049999997f;
                if (obj->scale.y >= 1.5f)
                    obj->scale.y = 1.5f;
                obj->scale.z += 0.049999997f;
                if (obj->scale.z >= 1.0f)
                    obj->scale.z = 1.0f;
            } else {
                obj->scale.y -= 0.049999997f;
                if (obj->scale.y <= 0.29999998f)
                    obj->scale.y = 0.29999998f;
            }
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

void menu_ui_spawn_05(void)
{
    Vec3 scale;
    GameObject *obj;

    scale = k_menu_ui_spawn_05_scale;
    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->scale = scale;
        obj->update = menu_ui_task_05;
    }
}

void menu_ui_task_05(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 130;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj_part_set_model_with_pose(obj->part[0], &g_res_csel_open, 5);
        obj->part[0]->pos.y = 150.0f;
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT | DRAW_ALPHA;
        obj->part[0]->color.a = 0.0f;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    case 1:
        if (--obj->timer <= 0) {
            obj->state++;
            obj->visible = 1;
        }
        break;
    case 2:
        if (g_game_work.step[0] >= PLAY_CHARA_SELECT) {
            obj->state++;
        }
        obj->part[0]->pos.y += 4.0f;
        obj->part[0]->color.a += 0.024999999f;
        if (obj->part[0]->color.a >= 1.0f)
            obj->part[0]->color.a = 1.0f;
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

/* Menu task: grows and turns model 7 of the select opening */
void menu_ui_task_open_model7(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 85;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj_part_set_model_with_pose(obj->part[0], &g_res_csel_open, 7);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE;
        obj->scale.x = obj->scale.y = obj->scale.z = 0.29999998f;
    case 1:
        if (--obj->timer <= 0) {
            obj->state++;
            obj->visible = 1;
            obj->timer = 15;
        }
        break;
    case 2:
        if (g_game_work.step[0] >= PLAY_CHARA_SELECT) {
            obj->state++;
        } else {
            obj->part[0]->rot.y += 0x1000;
            obj->part[0]->rot.y &= ANGLE_MASK;
            if (obj->timer) {
                obj->scale.x = obj->scale.y = obj->scale.z += 0.049999997f;
                if (obj->scale.z > 1.0f)
                    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
            } else {
                obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
            }
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

void menu_ui_spawn_06(void)
{
    Vec3 scale;
    GameObject *obj;

    scale = k_menu_ui_spawn_06_scale;
    if ((obj = obj_create(OBJ_CLASS_FX, 1, 10, 0)) != 0) {
        obj->active = 1;
        obj->scale = scale;
        obj->update = menu_ui_task_06;
    }
}

/* Spins ten rings that shrink inwards and start again, one more every ten frames, until character
   select starts. */
void menu_ui_task_06(GameObject *obj)
{
    int i;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 60;
        obj->count_b = 0;
        obj->count_a = 0;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        for (i = 0; i < 10; i++) {
            obj_part_set_model_with_pose(obj->part[i], &g_res_csel_open, 8);
            obj->part[i]->active = 1;
            obj->part[i]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
            obj->part[i]->scale.x = 0.59999996f;
            obj->part[i]->scale.y = 0.59999996f;
            obj->part[i]->scale.z = 0.59999996f;
            obj->part[i]->color.a = 1.0f;
        }
    case 1:
        if (--obj->timer <= 0) {
            obj->state++;
            obj->visible = 1;
        }
        break;
    case 2:
        if (g_game_work.step[0] >= PLAY_CHARA_SELECT) {
            obj->state++;
        } else {
            obj->count_a++;
            if (obj->count_a == 10) {
                obj->count_a = 0;
                if (obj->count_b < 9)
                    obj->count_b++;
            }
            if (obj->count_b) {
                for (i = 0; i < obj->count_b; i++) {
                    obj->part[i]->rot.y +=
                        (int)((1.0f / obj->part[i]->scale.x + 12.0f) * ANGLE_TURN / DEGREES_TURN);
                    obj->part[i]->rot.y &= ANGLE_MASK;
                    obj->part[i]->scale.x -= 0.01f;
                    obj->part[i]->scale.z = obj->part[i]->scale.x;
                    if (obj->part[i]->scale.x <= 0.03f) {
                        obj->part[i]->scale.x = 0.59999996f;
                        obj->part[i]->scale.z = 0.59999996f;
                        obj->part[i]->color.a = 1.0f;
                    }
                    if (obj->part[i]->scale.x <= 0.099999994f) {
                        obj->part[i]->color.a -= 0.19999999f;
                        if (obj->part[i]->color.a <= 0.0f)
                            obj->part[i]->color.a = 0.0f;
                    }
                }
            }
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

void menu_ui_task_07(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 120;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj_part_set_model_with_pose(obj->part[0], &g_res_csel_open, 13);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_SCALE | DRAW_BILLBOARD;
        obj->part[0]->scale.x = obj->part[0]->scale.y = obj->part[0]->scale.z = 1.0f;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->pos.x = -100.0f;
        obj->pos.y = 0.0f;
        obj->vel.y = (unsigned int)(math_rand_float() * RAND_SPAN) % 10 + 20;
    case 1:
        if (g_game_work.step[0] >= PLAY_CHARA_SELECT || obj->pos.y > 500.0f) {
            obj->state++;
            break;
        }
        obj->pos.y += obj->vel.y;
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

void menu_ui_spawn_07(void)
{
    Vec3 scale;
    GameObject *obj;

    scale = k_menu_ui_spawn_07_scale;
    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->scale = scale;
        obj->update = menu_ui_task_07;
    }
}

void menu_ui_task_07_spawner(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 130;
        obj->count_a = 0;
    case 1:
        if (--obj->timer <= 0) {
            obj->state++;
        }
        break;
    case 2:
        if (g_game_work.step[0] >= PLAY_CHARA_SELECT) {
            obj->state++;
        }
        obj->count_a++;
        if (obj->count_a % 5 == 0) {
            menu_ui_spawn_07();
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

/* Menu task: grows model 6 of the select opening */
void menu_ui_task_open_model6(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 120;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj_part_set_model_with_pose(obj->part[0], &g_res_csel_open, 6);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
        obj->scale.x = obj->scale.y = obj->scale.z = 0.03f;
    case 1:
        if (--obj->timer <= 0) {
            obj->state++;
            obj->visible = 1;
            obj->timer = 10;
        }
        break;
    case 2:
        obj->scale.z += 0.099999994f;
        if (obj->scale.z >= 1.0f)
            obj->scale.z = 1.0f;
        obj->scale.x = obj->scale.y = obj->scale.z;
        if (obj->scale.z > 60.0f) {
            obj->state++;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

int menu_select_player_skip_held(void)
{
    int mode = g_select_player_mode;
    int k;

    /* never runs: steers SHC's register and scheduling choices (README.md) */
    if (0U) {
        obj_destroy(0);
    }
    if (mode == 0 || mode == 3)
        return 0;
    k = mode - 1;
    return ((g_pad_held_by_player[k].held & BTN_X) || (g_pad_held_by_player[k].held & BTN_Y) ||
            (g_pad_held_by_player[k].held & BTN_A))
               ? 1
               : 0;
}

void menu_ui_spawn_08(void)
{
    GameObject *obj;

    if ((obj = ui_task_create()) != 0) {
        obj->update = menu_ui_task_08;
    }
    menu_ui_spawn_10(obj);
}

/* Turns the stage-select globe. It spins slowly until stage select starts, then turns the short
   way round, two degrees a frame, until the chosen stage faces the front. */
void menu_ui_task_08(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->sub = 0;
        obj->timer = 0;
        obj->count_a = 0;
        obj->count_b = 0;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj_part_set_model_with_pose(obj->part[0], &g_res_csel_ksel, 1);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
        obj->pos.y = 0.0f;
        obj->pos.x = 0.0f;
        obj->pos.z = 0.0f;
        obj->scale.y = 1.0f;
        obj->scale.x = 1.0f;
        obj->scale.z = 1.0f;
        obj->count_a = 0;
        if (g_game_work.step[0] >= PLAY_STAGE_SELECT) {
            obj->sub = 2;
            obj->kind = k_ssel_stage_slots[k_csel_announce_names[g_game_state.stage]];
            obj->timer = k_ssel_marker_times[k_csel_announce_names[g_game_state.stage]];
            obj->part[0]->rot.y = (int)(obj->timer * ANGLE_TURN / DEGREES_TURN);
            obj->part[0]->rot.y &= ANGLE_MASK;
        }
        break;
    case 1:
        obj->state++;
    case 2: {
        signed char *stage_slots = k_ssel_stage_slots;

        switch (obj->sub) {
        case 0:
            obj->part[0]->rot.y += 32;
            obj->part[0]->rot.y &= ANGLE_MASK;
            if (g_game_work.step[0] >= PLAY_STAGE_SELECT) {
                obj->sub++;
                obj->timer = (short)(obj->part[0]->rot.y * DEGREES_TURN / ANGLE_TURN);
                obj->timer &= ~1;
            }
            break;
        case 1: {
            unsigned char *step = g_game_work.step;

            if (step[2] > 0 && step[3] > 0) {
                obj->sub++;
            }
            break;
        }
        case 2:
            obj->kind = stage_slots[k_csel_announce_names[g_game_state.stage]];
            if (obj->timer != k_ssel_marker_times[k_csel_announce_names[g_game_state.stage]]) {
                obj->count_a =
                    k_ssel_marker_times[k_csel_announce_names[g_game_state.stage]] - obj->timer;
                if (obj->count_a >= 360)
                    obj->count_a -= 360;
                if (obj->count_a < 0)
                    obj->count_a += 360;
                if (obj->count_a < 180) {
                    obj->timer += 2;
                    obj->count_b = 1;
                } else {
                    obj->timer -= 2;
                    obj->count_b = 0;
                }
            } else {
                obj->sub++;
            }
            if (obj->timer >= 360)
                obj->timer -= 360;
            if (obj->timer < 0)
                obj->timer += 360;
            obj->part[0]->rot.y = (int)(obj->timer * ANGLE_TURN / DEGREES_TURN);
            obj->part[0]->rot.y &= ANGLE_MASK;
            break;
        case 3:
            if (obj->kind != stage_slots[k_csel_announce_names[g_game_state.stage]]) {
                obj->kind = stage_slots[k_csel_announce_names[g_game_state.stage]];
                obj->sub--;
            }
            break;
        }
        break;
    }
    case 3:
    default:
        obj_destroy(obj);
        break;
    }
}

void menu_ui_spawn_09(signed char kind)
{
    GameObject *obj;

    if ((obj = ui_task_create()) != 0) {
        obj->kind = kind;
        obj->update = menu_ui_task_09;
    }
}

void menu_ui_task_09(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->sub = 0;
        obj->timer = 10;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj_part_set_model_with_pose(obj->part[0], &g_res_csel_ksel, obj->kind == 0 ? 0 : 2);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
        obj->pos.y = 0.0f;
        obj->pos.x = 0.0f;
        obj->pos.z = 0.0f;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        break;
    case 1:
        if (obj->kind == 0) {
            obj->part[0]->active ^= 1;
        }
        break;
    case 2:
    case 3:
    default:
        obj_destroy(obj);
        break;
    }
}

/* Menu task: model 2 of the character select, drops when the stage select starts */
void menu_ui_task_char_select_model2(GameObject *obj)
{
    VecPair *positions = &k_csel_model2_vecs;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->sub = 0;
        obj->timer = 10;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj_part_set_model_with_pose(obj->part[0], &g_res_csel_ksel, 2);
        obj->part[0]->frame = 0.0f;
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
        obj->pos = positions->a;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        if (g_game_work.step[0] >= PLAY_STAGE_SELECT) {
            obj->pos = positions->b;
            obj->part[0]->rot.y = ANGLE_180;
        }
        break;
    case 1:
        if (g_game_work.step[0] >= PLAY_STAGE_SELECT) {
            obj->state++;
            obj->vel.y = (positions->b.y - obj->pos.y) / 36.0f;
        }
        break;
    case 2:
        if (obj->pos.y > positions->b.y) {
            obj->pos.y += obj->vel.y;
        }
        if (obj->part[0]->rot.y < ANGLE_180) {
            obj->part[0]->rot.y += 910;
        } else {
            obj->part[0]->rot.y = ANGLE_180;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

void menu_ui_spawn_10(GameObject *owner)
{
    register int i;
    register int count;
    GameObject *obj;

    count = 8;
    i = 0;
loop:
    if ((obj = ui_task_create()) != 0) {
        obj->kind = i;
        obj->update = menu_ui_task_10;
        obj->owner = owner;
    }
    if (++i < count) {
        goto loop;
    }
}
