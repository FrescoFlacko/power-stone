/* @unit 0c0d71f4-0c0d7f30 -extra=a=400 */
#include "game/globals.h"

typedef struct OptWork {
    signed char st[6]; /* 0x00 */
    char _06[3];
    signed char f9; /* 0x09 */
    signed char fa;
    char _0b[4];
    signed char ff; /* 0x0F */
    char _10[4];
    signed char cursor; /* 0x14 */
    signed char f15;
    signed char f16;
    signed char f17;
    char _18[2];
    signed char f1a; /* 0x1A */
    signed char f1b;
    char _1c[4];
    signed char f20, f21, f22, f23; /* 0x20 */
    signed char f24, f25, f26, f27, f28, f29, f2a;
    char _2b;
} OptWork;
typedef struct SaveOptionsView {
    char _00[5];
    signed char f5; /* 0x05 */
    char _06[0x14 - 6];
    signed char f14, f15, f16, f17; /* 0x14 */
    signed char f18, f19; /* 0x18 */
    signed char f1a, f1b, f1c; /* 0x1A */
} SaveOptionsView;
typedef struct OptBackup {
    signed char f0, f1, f2, f3, f4, f5;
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

void menu_option_set_player_side(int side)
{
    g_menu_player_side = side;
}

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
        if (g_game_work.f37) {
            entry_start_player(0, 0);
        } else {
            entry_start_player(0, 0);
            entry_start_player(1, 0);
        }
        break;
    }
}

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
    fxslot_setup_scene_lights(3, 0);
    g_screen_fade_rgb.r = g_screen_fade_rgb.g = g_screen_fade_rgb.b = 0;
    g_menu_option_work.st[0] = 1;
    g_menu_option_work.st[1] = 4;
    g_menu_option_work.st[3] = g_menu_option_work.st[4] = 0;
    g_save_options.f18 = 0;
    g_save_options.f19 = 0;
    cam_reset_shake(0, 0, 99, 0);
    if ((g_menu_option_work.f15 = g_save_options.f5) != 0) {
        g_menu_option_work.f20 = 1;
        g_menu_option_work.f21 = 1;
        g_menu_option_work.f22 = 1;
        g_menu_option_work.f23 = 1;
    }
    g_menu_option_work.f16 = 1;
    opt_page_leave_reset();
    g_menu_option_work.cursor = 5;
    g_menu_option_work.f1a = page + 4;
}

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
        fxslot_setup_scene_lights(3, 0);
        g_save_options.f18 = 0;
        g_save_options.f19 = 0;
    case 1:
        if (!g_game_work.f12b && !g_game_work.f12e) {
            menu_option_update();
            cam_update_view_matrices();
            fxslot_update_all();
            game_frame_noop_hook();
        }
        game_draw_frame();
    }
    if (!g_menu_option_work.f16)
        g_game_work.f13f = 1;
}

void menu_option_update(void)
{
    switch (g_menu_option_work.st[0]) {
    case 0:
        menu_option_init();
        break;
    case 1:
        switch (g_menu_option_work.st[1]) {
        case 0:
            game_reset_objects();
            g_menu_option_work.st[1]++;
            g_menu_option_work.st[2] = 0;
            g_menu_option_work.st[3] = 0;
            g_menu_option_work.st[4] = 0;
            if (attract_take_step3_flag()) {
                g_menu_option_work.st[1]++;
                g_menu_option_work.f16 = 1;
            }
            break;
        case 1:
            menu_title_intro_update();
            break;
        case 2:
            menu_title_open_update();
            break;
        case 3:
            menu_title_select_update();
            break;
        case 4:
            menu_option_run_item();
            break;
        }
        break;
    case 2:
        g_game_state.f44 = 1;
        g_game_state.f42 = 1;
        g_game_work.f24 = 0;
        break;
    }
}

void menu_option_init(void)
{
    game_reset_objects();
    g_screen_fade_rgb.r = g_screen_fade_rgb.g = g_screen_fade_rgb.b = -1;
    g_menu_option_work.st[0] = 1;
    g_menu_option_work.st[1] = g_menu_option_work.st[2] = g_menu_option_work.st[3] =
        g_menu_option_work.st[4] = 0;
    cam_reset_shake(0, 0, 99, 0);
    if ((g_menu_option_work.f15 = g_save_options.f5) != 0) {
        g_menu_option_work.f20 = 1;
        g_menu_option_work.f21 = 1;
        g_menu_option_work.f22 = 1;
        g_menu_option_work.f23 = 1;
    }
    g_menu_option_work.f16 = 0;
    res_switch_scene(2);
    res_switch_scene(13);
}

void menu_option_return_to_title(void)
{
    switch (g_menu_option_work.cursor) {
    case 2:
    case 3:
        g_menu_option_work.st[2]++;
        break;
    case 5:
        res_switch_scene(2);
        res_switch_scene(13);
        bgm_stop_all();
        g_menu_option_work.st[1] = 2;
        g_menu_option_work.st[2] = 0;
        break;
    case 6:
        g_menu_option_work.cursor = g_menu_option_work.st[3];
        g_menu_option_work.st[1] = 2;
        g_menu_option_work.st[2] = 0;
        break;
    default:
        g_menu_option_work.st[1] = 2;
        g_menu_option_work.st[2] = 0;
        break;
    }
}

void menu_title_intro_update(void)
{
    switch (g_menu_option_work.st[2]) {
    case 0:
        g_menu_option_work.st[2]++;
        g_menu_option_work.st[3] = g_menu_option_work.st[4] = 0;
        g_menu_option_work.st[5] = 0;
        g_menu_option_work.fa = 60;
        fxslot_setup_scene_lights(3, 0);
        g_screen_fade_rgb.r = g_screen_fade_rgb.g = g_screen_fade_rgb.b = -1;
        game_reset_objects();
        cam_request_mode(28, 0, 240);
    case 1:
        title_screen_update_intro();
        obj_tick_class(5);
        obj_update_matrices_class(5);
        if (g_menu_option_work.fa)
            g_menu_option_work.fa--;
        if (g_menu_option_work.fa == 0) {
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
            snd_play_side_se(0, 67);
            g_menu_option_work.st[2]++;
            g_menu_option_work.f16 = 1;
        }
        if (--g_menu_title_timer == 0 && !g_menu_option_work.f16) {
            game_request_exit(0);
            return;
        }
        obj_tick_class(5);
        obj_update_matrices_class(5);
        break;
    case 3:
        title_screen_update_intro();
        if (g_menu_option_work.st[4] && g_menu_option_work.st[5]) {
            g_menu_option_work.st[1] += 2;
            g_menu_option_work.st[2] = g_menu_option_work.st[3] = g_menu_option_work.st[4] = 0;
        }
        obj_tick_class(5);
        obj_update_matrices_class(5);
        break;
    }
}

void menu_title_open_update(void)
{
    switch (g_menu_option_work.st[2]) {
    case 0:
        g_menu_option_work.st[2]++;
        g_menu_option_work.st[3] = g_menu_option_work.st[4] = 0;
        g_menu_option_work.st[5] = 0;
        g_menu_option_work.f16 = 1;
        fxslot_setup_scene_lights(3, 0);
        g_screen_fade_rgb.r = g_screen_fade_rgb.g = g_screen_fade_rgb.b = -1;
        game_reset_objects();
        cam_request_mode(28, 0, 240);
        ui_fade_reset();
        if ((g_menu_option_work.f15 = g_save_options.f5) != 0) {
            g_menu_option_work.f20 = 1;
            g_menu_option_work.f21 = 1;
            g_menu_option_work.f22 = 1;
            g_menu_option_work.f23 = 1;
        }
    case 1:
        title_screen_update_skip_intro();
        obj_tick_class(5);
        obj_update_matrices_class(5);
        if (g_menu_option_work.st[4] && g_menu_option_work.st[5]) {
            g_menu_option_work.st[1]++;
            g_menu_option_work.st[2] = g_menu_option_work.st[3] = g_menu_option_work.st[4] = 0;
        }
        break;
    }
}

void menu_title_select_update(void)
{
    int start, a;

    switch (g_menu_option_work.st[2]) {
    case 0:
        g_menu_option_work.st[2]++;
        g_menu_option_work.st[4] = 0;
        g_menu_option_work.ff = 0;
        g_menu_title_timer = 3600;
    case 1:
        menu_title_move_cursor();
        if (--g_menu_title_timer == 0 || input_get_trigger_sides(2)) {
            game_request_exit(0);
            return;
        }
        if (g_menu_option_work.f17 == 0) {
            start = input_get_start_trigger_sides();
            a = input_get_trigger_sides(4);
            if (start || a) {
                menu_option_set_player_side(start | a);
                g_menu_option_work.st[1]++;
                g_menu_option_work.st[2] = g_menu_option_work.st[3] = g_menu_option_work.st[4] = 0;
                snd_play_side_se(0, 77);
            }
        }
        obj_tick_class(5);
        obj_update_matrices_class(5);
        break;
    }
}

void menu_title_move_cursor(void)
{
    signed char old;

    if (g_menu_option_work.f17 == 0) {
        if (g_menu_option_work.cursor == 1 &&
            (g_pad_state[0].connected == 0 || g_pad_state[1].connected == 0)) {
            if ((g_menu_option_work.f17 = g_menu_option_work.f9) == 1)
                g_menu_option_work.cursor = 0;
            else
                g_menu_option_work.cursor = 2;
            return;
        }
        old = g_menu_option_work.cursor;
        if (g_pad_state[0].trig & 0x10 || g_pad_state[1].trig & 0x10) {
            g_menu_option_work.cursor--;
            g_menu_option_work.f17 = 1;
            if (g_menu_option_work.cursor < 0)
                g_menu_option_work.cursor = 5;
            if (g_menu_option_work.cursor == 3 && g_menu_option_work.f15 == 0)
                g_menu_option_work.cursor = 2;
        }
        if (g_pad_state[0].trig & 0x20 || g_pad_state[1].trig & 0x20) {
            g_menu_option_work.cursor++;
            g_menu_option_work.f17 = 2;
            if (g_menu_option_work.cursor > 5)
                g_menu_option_work.cursor = 0;
            if (g_menu_option_work.cursor == 3 && !g_menu_option_work.f15)
                g_menu_option_work.cursor = 4;
        }
        if (old == g_menu_option_work.cursor) {
            g_menu_option_work.f17 = 0;
        } else {
            snd_play_side_se(0, 75);
            g_menu_title_timer = 3600;
        }
    }
}

int input_get_start_trigger_sides(void)
{
    if (g_pad_state[0].trig & 8 && g_pad_state[1].trig & 8)
        return 3;
    if (g_pad_state[0].trig & 8)
        return 1;
    if (g_pad_state[1].trig & 8)
        return 2;
    return 0;
}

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

void menu_option_item_one_player(void)
{
    g_menu_option_work.st[0] = 2;
    g_game_work.f13c = 0;
    g_save_options.f18 = 0;
    g_save_options.f19 = 0;
    g_game_work.f37 = 1;
    menu_option_enter_players();
}

void menu_option_item_versus(void)
{
    g_menu_option_work.st[0] = 2;
    g_game_work.f13c = 1;
    g_save_options.f18 = 0;
    g_save_options.f19 = 0;
    g_game_work.f37 = 1;
    menu_option_enter_players();
}

void menu_option_item_sound_mode(void)
{
    switch (g_menu_option_work.st[2]) {
    case 0:
        g_menu_option_work.st[2]++;
        game_reset_objects();
        logo_spawn_overlay(0.5f);
        keycfg_menu_init();
        g_keycfg_saved.f0 = g_game_work.f31;
        g_keycfg_saved.f1 = g_game_work.f38;
        g_keycfg_saved.f2 = g_game_work.f34;
        g_keycfg_saved.f3 = g_game_work.f32;
        g_keycfg_saved.f4 = g_game_work.sound_mode;
        g_keycfg_saved.f5 = g_game_work.vib_disabled;
        memcpy(g_keycfg_saved.keys, g_key_config, 16);
    case 1:
        keycfg_menu_main();
        obj_tick_class(5);
        obj_update_matrices_class(5);
        break;
    case 2:
        g_game_work.f31 = g_keycfg_saved.f0;
        g_game_work.f38 = g_keycfg_saved.f1;
        g_game_work.f34 = g_game_work.f35 = g_keycfg_saved.f2;
        g_game_work.f32 = g_keycfg_saved.f3;
        if (g_game_work.sound_mode != g_keycfg_saved.f4) {
            syCfgSetSoundMode((g_game_work.sound_mode = g_keycfg_saved.f4) == 1 ? 0 : 1);
            snd_set_output_mode(g_game_work.sound_mode);
        }
        g_game_work.vib_disabled = g_keycfg_saved.f5;
        memcpy(g_key_config, g_keycfg_saved.keys, 16);
        if (keycfg_settings_changed()) {
            g_menu_option_work.st[3] = g_menu_option_work.cursor;
            g_menu_option_work.cursor = 6;
        } else {
            g_menu_option_work.st[1] = 2;
        }
        g_menu_option_work.st[2] = 0;
        break;
    }
}

void menu_option_item_game_settings(void)
{
    switch (g_menu_option_work.st[2]) {
    case 0:
        g_menu_option_work.st[2]++;
        game_reset_objects();
        logo_spawn_overlay(0.5f);
        opt_game_settings_init();
        g_menu_option_work.f26 = g_save_options.f14;
        g_menu_option_work.f24 = g_save_options.f15;
        g_menu_option_work.f25 = g_save_options.f16;
        g_menu_option_work.f27 = g_save_options.f17;
        g_menu_option_work.f28 = g_save_options.f1a;
        g_menu_option_work.f29 = g_save_options.f1b;
        g_menu_option_work.f2a = g_save_options.f1c;
    case 1:
        opt_game_settings_main();
        obj_tick_class(5);
        obj_update_matrices_class(5);
        break;
    case 2:
        g_save_options.f14 = g_menu_option_work.f26;
        g_save_options.f15 = g_menu_option_work.f24;
        g_save_options.f16 = g_menu_option_work.f25;
        g_save_options.f17 = g_menu_option_work.f27;
        g_save_options.f1a = g_menu_option_work.f28;
        g_save_options.f1b = g_menu_option_work.f29;
        g_save_options.f1c = g_menu_option_work.f2a;
        if (opt_game_settings_changed()) {
            g_menu_option_work.st[3] = g_menu_option_work.cursor;
            g_menu_option_work.cursor = 6;
        } else {
            g_menu_option_work.st[1] = 2;
        }
        g_menu_option_work.st[2] = 0;
        break;
    }
}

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
        obj_tick_class(5);
        obj_update_matrices_class(5);
        break;
    }
}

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
        switch (g_menu_option_work.f1b) {
        case 0:
            opt_page1_init();
            break;
        case 1:
            opt_page3_init();
            break;
        case 2:
            opt_page2_init();
            break;
        case 5:
        case 6:
            opt_page4_init();
            break;
        }
    case 4:
        switch (g_menu_option_work.f1b) {
        case 0:
            opt_page1_main();
            break;
        case 1:
            opt_page3_main();
            break;
        case 2:
            opt_page2_main();
            break;
        case 3:
            menu_option_start_omake_mode1();
            break;
        case 4:
            menu_option_start_omake_mode2();
            break;
        case 5:
            opt_page4_main(0);
            break;
        case 6:
            opt_page4_main(1);
            break;
        }
        break;
    }
}

void menu_option_start_omake_mode1(void)
{
    menu_option_item_one_player();
    g_save_options.f18 = 1;
    g_game_work.f37 = 0;
}

void menu_option_start_omake_mode2(void)
{
    menu_option_item_versus();
    g_save_options.f19 = 1;
    g_game_work.f37 = 1;
}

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
        obj_tick_class(5);
        obj_update_matrices_class(5);
        break;
    }
}

void menu_option_run_item(void)
{
    g_tbl_menu_option_item_handlers[g_menu_option_work.cursor]();
}
