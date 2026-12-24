/* @unit 0c0d71f4-0c0d7f30 -extra=a=400 */
/* Title menu: the intro, the option wheel and the handler of each item */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

typedef struct OptWork {
    signed char st[6]; /* 0x00 */
    char _06[3];
    signed char f9; /* 0x09 */
    signed char start_delay;
    char _0b[4];
    signed char f0f; /* 0x0F */
    char _10[4];
    signed char cursor; /* 0x14 */
    signed char game_options_unlocked;
    signed char title_confirmed;
    signed char wheel_turning;
    char _18[2];
    signed char page; /* 0x1A */
    signed char omake_item;
    char _1c[4];
    signed char unlocked0, unlocked1, unlocked2, unlocked3; /* 0x20 */
    signed char option1, option2, option0, option3, option6, option7, option8;
    char _2b;
} OptWork;
typedef struct SaveOptionsView {
    char _00[5];
    signed char unlock5; /* 0x05 */
    char _06[0x14 - 6];
    signed char option0, option1, option2, option3; /* 0x14 */
    signed char option4, option5; /* 0x18 */
    signed char option6, option7, option8; /* 0x1A */
} SaveOptionsView;
typedef struct OptBackup {
    signed char difficulty, round_time, rounds, damage_level, sound_mode, vib_disabled;
    char _06[2];
    char keys[16]; /* 0x08 */
} OptBackup;
typedef struct FadeRgb {
    int r, g, b;
} FadeRgb;
extern OptWork g_menu_option_work;
extern SaveOptionsView g_save_options;
extern OptBackup g_keycfg_saved;
extern FadeRgb g_screen_fade_rgb;
extern void gfx_set_background_color(int, int, int);
extern void *memset(void *, int, unsigned int);
extern void *memcpy(void *, const void *, unsigned int);
extern void game_clear_win_records(void);
extern void game_reset_objects(void);
extern void cam_init_records(void);
extern void fxslot_setup_scene_lights(char, char);
extern void cam_reset_shake(int, int, int, int);
extern void cam_request_mode(int, int, int);
extern void cam_update_view_matrices(void);
extern void fxslot_update_all(void);
extern void game_frame_noop_hook(void);
extern void game_draw_frame(void);
extern int attract_take_step3_flag(void);
extern void res_switch_scene(int);
extern void bgm_stop_all(void);
extern void snd_play_side_se(int, int);
extern void obj_tick_class(int);
extern void obj_update_matrices_class(int);
extern void game_request_exit(int);
extern void title_screen_update_intro(void);
extern void title_screen_update_skip_intro(void);
extern void ui_fade_reset(void);
extern void entry_start_player(int, int);
extern void logo_spawn_overlay(float);
extern void keycfg_menu_init(void);
extern void keycfg_menu_main(void);
extern signed char keycfg_settings_changed(void);
extern void syCfgSetSoundMode(int);
extern void snd_set_output_mode(unsigned char);
extern void opt_page_leave_reset(void);
extern void opt_game_settings_init(void);
extern void opt_game_settings_main(void);
extern signed char opt_game_settings_changed(void);
extern void vmu_menu_init(void);
extern void vmu_menu_save_load_main(void);
extern void vmu_menu_save_prompt_main(void);
extern void omake_state_reset(void);
extern void omake_menu_main(void);
extern void opt_page1_init(void);
extern void opt_page2_init(void);
extern void opt_page3_init(void);
extern void opt_page4_init(void);
extern void opt_page1_main(void);
extern void opt_page2_main(void);
extern void opt_page3_main(void);
extern void opt_page4_main(char);
void menu_option_update(void);
void menu_option_init(void);
void menu_title_intro_update(void);
void menu_title_open_update(void);
void menu_title_select_update(void);
void menu_title_move_cursor(void);
int input_get_start_trigger_sides(void);
int input_get_trigger_sides(int mask);
void menu_option_start_omake_mode1(void);
void menu_option_start_omake_mode2(void);
void menu_option_run_item(void);

/* Stores the side that started the game */
void menu_option_set_player_side(int side)
{
    g_menu_player_side = side;
}

/* Joins the players for the chosen side */
void menu_option_enter_players(void)
{
    g_select_player_mode = 0;
    switch (g_menu_player_side) {
    case 1:
        entry_start_player(0, 0);
        break;
    case 2:
        entry_start_player(1, 0);
        break;
    default:
        if (g_game_work.single_entry) {
            entry_start_player(0, 0);
        } else {
            entry_start_player(0, 0);
            entry_start_player(1, 0);
        }
        break;
    }
}

/* Initialises the menu scene and opens a page */
void menu_option_open_page(char page)
{
    gfx_set_background_color(0xFF000000, 0xFF000000, 0xFF000000);
    g_game_work.scene = 1;
    g_game_work.step[0] = g_game_work.step[1] = g_game_work.step[2] = g_game_work.step[3] =
        g_game_work.step[4] = g_game_work.step[5] = g_game_work.step[6] = g_game_work.step[7] =
            g_game_work.step[8] = g_game_work.step[9] = 0;
    memset(&g_menu_option_work, 0, sizeof(OptWork));
    game_clear_win_records();
    game_reset_objects();
    cam_init_records();
    fxslot_setup_scene_lights(SCENE_LIGHTS_MENU, 0);
    g_screen_fade_rgb.r = g_screen_fade_rgb.g = g_screen_fade_rgb.b = 0;
    g_menu_option_work.st[0] = TITLE_MODE_RUN;
    g_menu_option_work.st[1] = TITLE_PHASE_RUN_ITEM;
    g_menu_option_work.st[3] = g_menu_option_work.st[4] = 0;
    g_save_options.option4 = 0;
    g_save_options.option5 = 0;
    cam_reset_shake(0, 0, 99, 0);
    if ((g_menu_option_work.game_options_unlocked = g_save_options.unlock5) != 0) {
        g_menu_option_work.unlocked0 = 1;
        g_menu_option_work.unlocked1 = 1;
        g_menu_option_work.unlocked2 = 1;
        g_menu_option_work.unlocked3 = 1;
    }
    g_menu_option_work.title_confirmed = 1;
    opt_page_leave_reset();
    g_menu_option_work.cursor = TITLE_ITEM_OMAKE;
    g_menu_option_work.page = page + 4;
}

/* Main update of the title and option menu scene */
void menu_option_scene_update(void)
{
    switch (g_game_work.scene) {
    case 0:
        gfx_set_background_color(0xFF000000, 0xFF000000, 0xFF000000);
        g_game_work.scene = 1;
        g_game_work.step[0] = g_game_work.step[1] = g_game_work.step[2] = g_game_work.step[3] =
            g_game_work.step[4] = g_game_work.step[5] = g_game_work.step[6] = g_game_work.step[7] =
                g_game_work.step[8] = g_game_work.step[9] = 0;
        memset(&g_menu_option_work, 0, sizeof(OptWork));
        game_clear_win_records();
        game_reset_objects();
        cam_init_records();
        fxslot_setup_scene_lights(SCENE_LIGHTS_MENU, 0);
        g_save_options.option4 = 0;
        g_save_options.option5 = 0;
    case 1:
        if (!g_game_work.debug_pause && !g_game_work.update_off) {
            menu_option_update();
            cam_update_view_matrices();
            fxslot_update_all();
            game_frame_noop_hook();
        }
        game_draw_frame();
    }
    if (!g_menu_option_work.title_confirmed)
        g_game_work.title_waiting = 1;
}

/* Title menu: runs the current phase or leaves for the game */
void menu_option_update(void)
{
    switch (g_menu_option_work.st[0]) {
    case TITLE_MODE_INIT:
        menu_option_init();
        break;
    case TITLE_MODE_RUN:
        switch (g_menu_option_work.st[1]) {
        case TITLE_PHASE_START:
            game_reset_objects();
            g_menu_option_work.st[1]++;
            g_menu_option_work.st[2] = 0;
            g_menu_option_work.st[3] = 0;
            g_menu_option_work.st[4] = 0;
            if (attract_take_step3_flag()) {
                g_menu_option_work.st[1]++;
                g_menu_option_work.title_confirmed = 1;
            }
            break;
        case TITLE_PHASE_INTRO:
            menu_title_intro_update();
            break;
        case TITLE_PHASE_OPEN:
            menu_title_open_update();
            break;
        case TITLE_PHASE_SELECT:
            menu_title_select_update();
            break;
        case TITLE_PHASE_RUN_ITEM:
            menu_option_run_item();
            break;
        }
        break;
    case TITLE_MODE_LEAVE:
        g_game_state.f44 = 1;
        g_game_state.join_locked = 1;
        g_game_work.menu_active = 0;
        break;
    }
}

/* Title menu: resets the work area and loads the title's files */
void menu_option_init(void)
{
    game_reset_objects();
    g_screen_fade_rgb.r = g_screen_fade_rgb.g = g_screen_fade_rgb.b = -1;
    g_menu_option_work.st[0] = TITLE_MODE_RUN;
    g_menu_option_work.st[1] = g_menu_option_work.st[2] = g_menu_option_work.st[3] =
        g_menu_option_work.st[4] = 0;
    cam_reset_shake(0, 0, 99, 0);
    if ((g_menu_option_work.game_options_unlocked = g_save_options.unlock5) != 0) {
        g_menu_option_work.unlocked0 = 1;
        g_menu_option_work.unlocked1 = 1;
        g_menu_option_work.unlocked2 = 1;
        g_menu_option_work.unlocked3 = 1;
    }
    g_menu_option_work.title_confirmed = 0;
    res_switch_scene(RES_SCENE_TITLE);
    res_switch_scene(RES_SCENE_OPTION);
}

/* Leaves a menu page and returns to the title menu */
void menu_option_return_to_title(void)
{
    switch (g_menu_option_work.cursor) {
    case TITLE_ITEM_SYSTEM:
    case TITLE_ITEM_GAME_OPTIONS:
        g_menu_option_work.st[2]++;
        break;
    case TITLE_ITEM_OMAKE:
        res_switch_scene(RES_SCENE_TITLE);
        res_switch_scene(RES_SCENE_OPTION);
        bgm_stop_all();
        g_menu_option_work.st[1] = TITLE_PHASE_OPEN;
        g_menu_option_work.st[2] = 0;
        break;
    case TITLE_ITEM_SAVE_PROMPT:
        g_menu_option_work.cursor = g_menu_option_work.st[3];
        g_menu_option_work.st[1] = TITLE_PHASE_OPEN;
        g_menu_option_work.st[2] = 0;
        break;
    default:
        g_menu_option_work.st[1] = TITLE_PHASE_OPEN;
        g_menu_option_work.st[2] = 0;
        break;
    }
}

/* Title menu: intro animation until start is pressed */
void menu_title_intro_update(void)
{
    switch (g_menu_option_work.st[2]) {
    case 0:
        g_menu_option_work.st[2]++;
        g_menu_option_work.st[3] = g_menu_option_work.st[4] = 0;
        g_menu_option_work.st[5] = 0;
        g_menu_option_work.start_delay = 60;
        fxslot_setup_scene_lights(SCENE_LIGHTS_MENU, 0);
        g_screen_fade_rgb.r = g_screen_fade_rgb.g = g_screen_fade_rgb.b = -1;
        game_reset_objects();
        cam_request_mode(CAM_MODE_FIXED, 0, CAM_PRIORITY_MENU);
    case 1:
        title_screen_update_intro();
        obj_tick_class(OBJ_CLASS_FX);
        obj_update_matrices_class(OBJ_CLASS_FX);
        if (g_menu_option_work.start_delay)
            g_menu_option_work.start_delay--;
        if (g_menu_option_work.start_delay == 0) {
            if (input_get_start_trigger_sides()) {
                g_menu_option_work.st[1]++;
                g_menu_option_work.st[2] = 0;
                g_menu_option_work.st[3] = 0;
                g_menu_option_work.st[4] = 0;
            }
        }
        if (g_menu_option_work.st[4]) {
            g_menu_option_work.st[2]++;
            g_menu_title_timer = 3600;
        }
        break;
    case 2:
        title_screen_update_intro();
        if (input_get_start_trigger_sides()) {
            bgm_stop_all();
            snd_play_side_se(0, SE_JOIN);
            g_menu_option_work.st[2]++;
            g_menu_option_work.title_confirmed = 1;
        }
        if (--g_menu_title_timer == 0 && !g_menu_option_work.title_confirmed) {
            game_request_exit(0);
            return;
        }
        obj_tick_class(OBJ_CLASS_FX);
        obj_update_matrices_class(OBJ_CLASS_FX);
        break;
    case 3:
        title_screen_update_intro();
        if (g_menu_option_work.st[4] && g_menu_option_work.st[5]) {
            g_menu_option_work.st[1] += 2;
            g_menu_option_work.st[2] = g_menu_option_work.st[3] = g_menu_option_work.st[4] = 0;
        }
        obj_tick_class(OBJ_CLASS_FX);
        obj_update_matrices_class(OBJ_CLASS_FX);
        break;
    }
}

/* Title menu: opens without the intro */
void menu_title_open_update(void)
{
    switch (g_menu_option_work.st[2]) {
    case 0:
        g_menu_option_work.st[2]++;
        g_menu_option_work.st[3] = g_menu_option_work.st[4] = 0;
        g_menu_option_work.st[5] = 0;
        g_menu_option_work.title_confirmed = 1;
        fxslot_setup_scene_lights(SCENE_LIGHTS_MENU, 0);
        g_screen_fade_rgb.r = g_screen_fade_rgb.g = g_screen_fade_rgb.b = -1;
        game_reset_objects();
        cam_request_mode(CAM_MODE_FIXED, 0, CAM_PRIORITY_MENU);
        ui_fade_reset();
        if ((g_menu_option_work.game_options_unlocked = g_save_options.unlock5) != 0) {
            g_menu_option_work.unlocked0 = 1;
            g_menu_option_work.unlocked1 = 1;
            g_menu_option_work.unlocked2 = 1;
            g_menu_option_work.unlocked3 = 1;
        }
    case 1:
        title_screen_update_skip_intro();
        obj_tick_class(OBJ_CLASS_FX);
        obj_update_matrices_class(OBJ_CLASS_FX);
        if (g_menu_option_work.st[4] && g_menu_option_work.st[5]) {
            g_menu_option_work.st[1]++;
            g_menu_option_work.st[2] = g_menu_option_work.st[3] = g_menu_option_work.st[4] = 0;
        }
        break;
    }
}

/* Title menu: chooses an item, times out after 3600 frames */
void menu_title_select_update(void)
{
    int start, confirm;

    switch (g_menu_option_work.st[2]) {
    case 0:
        g_menu_option_work.st[2]++;
        g_menu_option_work.st[4] = 0;
        g_menu_option_work.f0f = 0;
        g_menu_title_timer = 3600;
    case 1:
        menu_title_move_cursor();
        if (--g_menu_title_timer == 0 || input_get_trigger_sides(BTN_B)) {
            game_request_exit(0);
            return;
        }
        if (g_menu_option_work.wheel_turning == 0) {
            start = input_get_start_trigger_sides();
            confirm = input_get_trigger_sides(BTN_A);
            if (start || confirm) {
                menu_option_set_player_side(start | confirm);
                g_menu_option_work.st[1]++;
                g_menu_option_work.st[2] = g_menu_option_work.st[3] = g_menu_option_work.st[4] = 0;
                snd_play_side_se(0, SE_MENU_CONFIRM);
            }
        }
        obj_tick_class(OBJ_CLASS_FX);
        obj_update_matrices_class(OBJ_CLASS_FX);
        break;
    }
}

/* Title menu: moves the cursor and skips locked items */
void menu_title_move_cursor(void)
{
    signed char old;

    if (g_menu_option_work.wheel_turning == 0) {
        if (g_menu_option_work.cursor == TITLE_ITEM_VERSUS &&
            (g_pad_state[0].connected == 0 || g_pad_state[1].connected == 0)) {
            if ((g_menu_option_work.wheel_turning = g_menu_option_work.f9) == 1)
                g_menu_option_work.cursor = TITLE_ITEM_ONE_PLAYER;
            else
                g_menu_option_work.cursor = TITLE_ITEM_SYSTEM;
            return;
        }
        old = g_menu_option_work.cursor;
        if (g_pad_state[0].trig & BTN_UP || g_pad_state[1].trig & BTN_UP) {
            g_menu_option_work.cursor--;
            g_menu_option_work.wheel_turning = 1;
            if (g_menu_option_work.cursor < 0)
                g_menu_option_work.cursor = TITLE_ITEM_OMAKE;
            if (g_menu_option_work.cursor == TITLE_ITEM_GAME_OPTIONS &&
                g_menu_option_work.game_options_unlocked == 0)
                g_menu_option_work.cursor = TITLE_ITEM_SYSTEM;
        }
        if (g_pad_state[0].trig & BTN_DOWN || g_pad_state[1].trig & BTN_DOWN) {
            g_menu_option_work.cursor++;
            g_menu_option_work.wheel_turning = 2;
            if (g_menu_option_work.cursor > TITLE_ITEM_OMAKE)
                g_menu_option_work.cursor = TITLE_ITEM_ONE_PLAYER;
            if (g_menu_option_work.cursor == TITLE_ITEM_GAME_OPTIONS &&
                !g_menu_option_work.game_options_unlocked)
                g_menu_option_work.cursor = TITLE_ITEM_VMU;
        }
        if (old == g_menu_option_work.cursor) {
            g_menu_option_work.wheel_turning = 0;
        } else {
            snd_play_side_se(0, SE_MENU_MOVE);
            g_menu_title_timer = 3600;
        }
    }
}

/* Returns the sides that pressed start */
int input_get_start_trigger_sides(void)
{
    if (g_pad_state[0].trig & BTN_START && g_pad_state[1].trig & BTN_START)
        return 3;
    if (g_pad_state[0].trig & BTN_START)
        return 1;
    if (g_pad_state[1].trig & BTN_START)
        return 2;
    return 0;
}

/* Returns the sides that pressed a button of a mask */
int input_get_trigger_sides(int mask)
{
    if (g_pad_state[0].trig & mask && g_pad_state[1].trig & mask)
        return 3;
    if (g_pad_state[0].trig & mask)
        return 1;
    if (g_pad_state[1].trig & mask)
        return 2;
    return 0;
}

/* Title menu item 0: starts the one player game */
void menu_option_item_one_player(void)
{
    g_menu_option_work.st[0] = TITLE_MODE_LEAVE;
    g_game_work.versus_mode = 0;
    g_save_options.option4 = 0;
    g_save_options.option5 = 0;
    g_game_work.single_entry = 1;
    menu_option_enter_players();
}

/* Title menu item 1: starts the versus game */
void menu_option_item_versus(void)
{
    g_menu_option_work.st[0] = TITLE_MODE_LEAVE;
    g_game_work.versus_mode = 1;
    g_save_options.option4 = 0;
    g_save_options.option5 = 0;
    g_game_work.single_entry = 1;
    menu_option_enter_players();
}

/* System settings: difficulty, rounds, sound and key configuration. Keeps a copy to see what
 * changed */
void menu_option_item_sound_mode(void)
{
    switch (g_menu_option_work.st[2]) {
    case 0:
        g_menu_option_work.st[2]++;
        game_reset_objects();
        logo_spawn_overlay(0.5f);
        keycfg_menu_init();
        g_keycfg_saved.difficulty = g_game_work.difficulty;
        g_keycfg_saved.round_time = g_game_work.round_time;
        g_keycfg_saved.rounds = g_game_work.rounds_1p;
        g_keycfg_saved.damage_level = g_game_work.damage_level;
        g_keycfg_saved.sound_mode = g_game_work.sound_mode;
        g_keycfg_saved.vib_disabled = g_game_work.vib_disabled;
        memcpy(g_keycfg_saved.keys, g_key_config, 16);
    case 1:
        keycfg_menu_main();
        obj_tick_class(OBJ_CLASS_FX);
        obj_update_matrices_class(OBJ_CLASS_FX);
        break;
    case 2:
        g_game_work.difficulty = g_keycfg_saved.difficulty;
        g_game_work.round_time = g_keycfg_saved.round_time;
        g_game_work.rounds_1p = g_game_work.rounds_vs = g_keycfg_saved.rounds;
        g_game_work.damage_level = g_keycfg_saved.damage_level;
        if (g_game_work.sound_mode != g_keycfg_saved.sound_mode) {
            syCfgSetSoundMode((g_game_work.sound_mode = g_keycfg_saved.sound_mode) == 1 ? 0 : 1);
            snd_set_output_mode(g_game_work.sound_mode);
        }
        g_game_work.vib_disabled = g_keycfg_saved.vib_disabled;
        memcpy(g_key_config, g_keycfg_saved.keys, 16);
        if (keycfg_settings_changed()) {
            g_menu_option_work.st[3] = g_menu_option_work.cursor;
            g_menu_option_work.cursor = TITLE_ITEM_SAVE_PROMPT;
        } else {
            g_menu_option_work.st[1] = TITLE_PHASE_OPEN;
        }
        g_menu_option_work.st[2] = 0;
        break;
    }
}

/* Title menu item 3: game settings */
void menu_option_item_game_settings(void)
{
    switch (g_menu_option_work.st[2]) {
    case 0:
        g_menu_option_work.st[2]++;
        game_reset_objects();
        logo_spawn_overlay(0.5f);
        opt_game_settings_init();
        g_menu_option_work.option0 = g_save_options.option0;
        g_menu_option_work.option1 = g_save_options.option1;
        g_menu_option_work.option2 = g_save_options.option2;
        g_menu_option_work.option3 = g_save_options.option3;
        g_menu_option_work.option6 = g_save_options.option6;
        g_menu_option_work.option7 = g_save_options.option7;
        g_menu_option_work.option8 = g_save_options.option8;
    case 1:
        opt_game_settings_main();
        obj_tick_class(OBJ_CLASS_FX);
        obj_update_matrices_class(OBJ_CLASS_FX);
        break;
    case 2:
        g_save_options.option0 = g_menu_option_work.option0;
        g_save_options.option1 = g_menu_option_work.option1;
        g_save_options.option2 = g_menu_option_work.option2;
        g_save_options.option3 = g_menu_option_work.option3;
        g_save_options.option6 = g_menu_option_work.option6;
        g_save_options.option7 = g_menu_option_work.option7;
        g_save_options.option8 = g_menu_option_work.option8;
        if (opt_game_settings_changed()) {
            g_menu_option_work.st[3] = g_menu_option_work.cursor;
            g_menu_option_work.cursor = TITLE_ITEM_SAVE_PROMPT;
        } else {
            g_menu_option_work.st[1] = TITLE_PHASE_OPEN;
        }
        g_menu_option_work.st[2] = 0;
        break;
    }
}

/* Title menu item 4: memory card save and load */
void menu_option_item_vmu(void)
{
    switch (g_menu_option_work.st[2]) {
    case 0:
        g_menu_option_work.st[2]++;
        game_reset_objects();
        logo_spawn_overlay(0.5f);
        vmu_menu_init();
    case 1:
        vmu_menu_save_load_main();
        obj_tick_class(OBJ_CLASS_FX);
        obj_update_matrices_class(OBJ_CLASS_FX);
        break;
    }
}

/* Title menu item 5: extras menu and pages */
void menu_option_item_omake(void)
{
    switch (g_menu_option_work.st[2]) {
    case 0:
        g_menu_option_work.st[2]++;
        omake_state_reset();
        break;
    case 1:
        g_menu_option_work.st[2]++;
        break;
    case 2:
        omake_menu_main();
        break;
    case 3:
        g_menu_option_work.st[2]++;
        game_reset_objects();
        switch (g_menu_option_work.omake_item) {
        case OMAKE_SCREEN_ART:
            opt_page1_init();
            break;
        case OMAKE_SCREEN_ENDINGS:
            opt_page3_init();
            break;
        case OMAKE_SCREEN_SOUND_TEST:
            opt_page2_init();
            break;
        case OMAKE_SCREEN_MODE_1_PAGE:
        case OMAKE_SCREEN_MODE_2_PAGE:
            opt_page4_init();
            break;
        }
    case 4:
        switch (g_menu_option_work.omake_item) {
        case OMAKE_SCREEN_ART:
            opt_page1_main();
            break;
        case OMAKE_SCREEN_ENDINGS:
            opt_page3_main();
            break;
        case OMAKE_SCREEN_SOUND_TEST:
            opt_page2_main();
            break;
        case OMAKE_SCREEN_START_MODE_1:
            menu_option_start_omake_mode1();
            break;
        case OMAKE_SCREEN_START_MODE_2:
            menu_option_start_omake_mode2();
            break;
        case OMAKE_SCREEN_MODE_1_PAGE:
            opt_page4_main(0);
            break;
        case OMAKE_SCREEN_MODE_2_PAGE:
            opt_page4_main(1);
            break;
        }
        break;
    }
}

/* Starts the one player game as extra game mode 1 */
void menu_option_start_omake_mode1(void)
{
    menu_option_item_one_player();
    g_save_options.option4 = 1;
    g_game_work.single_entry = 0;
}

/* Starts the versus game as extra game mode 2 */
void menu_option_start_omake_mode2(void)
{
    menu_option_item_versus();
    g_save_options.option5 = 1;
    g_game_work.single_entry = 1;
}

/* Title menu item 6: save prompt */
void menu_option_item_save_prompt(void)
{
    switch (g_menu_option_work.st[2]) {
    case 0:
        g_menu_option_work.st[2]++;
        game_reset_objects();
        logo_spawn_overlay(0.5f);
        vmu_menu_init();
    case 1:
        vmu_menu_save_prompt_main();
        obj_tick_class(OBJ_CLASS_FX);
        obj_update_matrices_class(OBJ_CLASS_FX);
        break;
    }
}

/* Runs the handler of the chosen item */
void menu_option_run_item(void)
{
    g_tbl_menu_option_item_handlers[g_menu_option_work.cursor]();
}
