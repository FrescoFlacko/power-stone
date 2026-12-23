/* @unit 0c0cd028-0c0cf408 -extra=a=400 -macsave=1 */
#define OWN_g_boot_screen_step
#define OWN_g_game_work
#define OWN_g_pad_state
#include "game/globals.h"

typedef struct {
    signed char v[11];
} GameConfig;
typedef struct {
    char p0[4];
    unsigned char cursor[8]; /* 0x04 */
    char p0c[2];
    short snd[8]; /* 0x0E */
    char p1e[4];
    unsigned char f22; /* 0x22 */
    char p23[5];
    unsigned char region; /* 0x28 */
    unsigned char coin_mode; /* 0x29 */
    unsigned char chuter; /* 0x2A */
    unsigned char freeplay; /* 0x2B */
    unsigned char demo_sound; /* 0x2C */
    signed char c0; /* 0x2D */
    signed char c1; /* 0x2E */
    signed char c2; /* 0x2F */
    signed char c3; /* 0x30 */
    signed char c4; /* 0x31 */
    signed char c5; /* 0x32 */
    signed char c6; /* 0x33 */
    signed char c7; /* 0x34 */
    signed char c8; /* 0x35 */
    signed char c9; /* 0x36 */
    signed char c10; /* 0x37 */
    char p38[0x10];
    int coins; /* 0x48 */
    int plays; /* 0x4C */
    int time; /* 0x50 */
    int pl_cnt[11]; /* 0x54 */
    int arr80[11]; /* 0x80 */
    int arrac[11]; /* 0xAC */
    int stg_cnt[9]; /* 0xD8 */
    int arrfc[11]; /* 0xFC */
} GameWorkView;
typedef struct {
    char p0[0x14];
    unsigned char chuter; /* 0x14 */
    unsigned char freeplay; /* 0x15 */
    unsigned char coin_per_cred; /* 0x16 */
    unsigned char cred_per_coin; /* 0x17 */
} CoinWork;
typedef struct {
    signed char x;
    signed char y;
    signed char color;
    char *text;
} TextEntry;
typedef struct {
    char text[20];
    signed char x; /* 0x14 */
    signed char y; /* 0x15 */
    signed char first; /* 0x16 */
    signed char count; /* 0x17 */
} OptionEntry;
typedef struct {
    int mask;
    signed char x;
    signed char y;
} ButtonEntry;
typedef struct {
    int addr;
    int size;
    int sum;
} RomEntry;
typedef struct {
    int v[7];
} Int7;
typedef struct {
    char *v[12];
} Ptr12;

extern void dbg_print_at(char *s, float x, float y, int color, float w, float h);
extern GameWorkView g_game_work;
extern CoinWork g_coin_work;
extern PadState g_pad_state[2];
extern GameConfig g_game_config;
extern unsigned char g_boot_screen_step[];
extern GameConfig k_game_config_defaults[];
extern TextEntry k_testmode_main_labels[];
extern TextEntry k_testmode_footer_labels[];
extern TextEntry k_testmode_input_labels[];
extern TextEntry k_testmode_output_labels[];
extern TextEntry k_testmode_sound_labels[];
extern TextEntry k_testmode_color_labels[];
extern TextEntry k_testmode_counter_labels[];
extern TextEntry k_testmode_game_config_labels[];
extern TextEntry k_testmode_game_labels[];
extern TextEntry k_testmode_select_items[];
extern TextEntry k_testmode_input_test_labels[];
extern TextEntry k_testmode_game_data_labels[];
extern OptionEntry k_game_config_options[];
extern OptionEntry k_game_config_options_region1[];
extern ButtonEntry k_input_test_buttons[][2];
extern ButtonEntry k_testmode_input_buttons[][2];
extern RomEntry k_rom_check_entries[];
extern Int7 k_sound_test_row_y;
extern Ptr12 k_sound_test_row_names;
typedef struct {
    short a;
    short b;
} TexRes;

extern TexRes g_res_test_tex;

extern int sprintf(char *s, const char *fmt, ...);
extern void *memcpy(void *dst, const void *src, unsigned int n);
extern void nl_sprite_draw(UiSprite *sp);
#ifdef PS1_DC_PORT
extern void dc_port_sprite_draw(UiSprite *sp); /* dc/port/dc_port.c */
#define nl_sprite_draw dc_port_sprite_draw
#endif
extern void dbgmotion_update(void);
extern void dbgedit_update(void);
extern void testmode_entry_2_noop_stub(void);
extern void testmode_entry_3_noop_stub(void);
extern void testmode_ending_viewer_update(void);
extern void ending_mode_frame(void);
extern void res_load_match_sound_banks(char, char, char);
extern void snd_stop_port(int);
extern void res_load_ending_sound_banks(char);
extern void snd_play_test_inst(char);
extern void snd_play_test_select_se(signed char);
extern void snd_play_test_common_se(unsigned char);
extern void snd_play_test_ending_se(signed char);
extern void snd_play_test_player_voice(signed char, signed char);
extern void snd_play_test_stage_se(signed char);
extern void snd_play_test_henshin_se(signed char);
extern void bgm_stop_all(void);

void testmode_main_menu(void);
void testmode_game_check_menu(void);
void testmode_input_screen(void);
void testmode_output_screen(void);
void testmode_sound_screen(void);
void testmode_draw_color_bars(void);
void testmode_color_test_screen(void);
void testmode_dot_screen(void);
void testmode_game_data_counters_screen(void);
void testmode_configuration_screen(void);
static void testmode_system_config_screen(void);
static void testmode_game_config_submenu(void);
void testmode_memory_check_screen(void);
void testmode_draw_string_list(int x, int y, int n, char **s);
void testmode_move_cursor(int x, int y, int n, int idx);
void testmode_move_config_cursor(int x, int y, int n, int idx);
void testmode_draw_config_values_a(int x, int y, int n);
void testmode_draw_config_values_b(int x, int y, int n);
void testmode_draw_game_config_values(int x, int y, int n);
void testmode_adjust_option_value(int i, signed char (*tbl)[2], unsigned char *v);
char testmode_check_exit_combo(void);
void testmode_draw_title_and_footer(char *title);
void testmode_draw_text_table(TextEntry *t, int n);

void testmode_menu_scene_update(void)
{
    switch (g_game_work.cursor[0]) {
    case 0:
        g_game_work.cursor[0]++;
        if (g_coin_work.coin_per_cred == 1) {
            g_testmode_system_config[0][0] = g_coin_work.cred_per_coin - 1;
        } else {
            g_testmode_system_config[0][0] = g_coin_work.coin_per_cred + 7;
        }
        if (g_coin_work.freeplay) {
            g_testmode_system_config[0][0] = 17;
        }
        if (g_game_work.freeplay) {
            g_testmode_system_config[0][0] = 18;
        }
        g_testmode_system_config[0][1] = g_coin_work.chuter;
        g_testmode_system_config[0][2] = g_game_work.c0;
        g_testmode_system_config[0][3] = g_game_work.demo_sound;
        g_testmode_system_config[0][4] = g_game_work.c1;
        g_testmode_system_config[0][5] = g_game_work.region;
        g_testmode_system_config[0][6] = g_game_work.c2;
        g_testmode_system_config[0][7] = g_game_work.c3;
        g_testmode_system_config[0][10] = g_game_work.c4;
        g_testmode_system_config[0][11] = g_game_work.c5;
        g_testmode_system_config[0][12] = g_game_work.c6;
        g_testmode_system_config[0][13] = g_game_work.c7;
        g_testmode_system_config[0][14] = g_game_work.c8;
        g_testmode_system_config[0][15] = g_game_work.c9;
        g_testmode_system_config[0][16] = g_game_work.c10;
    case 1:
        testmode_main_menu();
        break;
    }
}

void testmode_main_menu(void)
{
    switch (g_game_work.cursor[1]) {
    case 0:
        g_game_work.cursor[1]++;
        break;
    case 1:
        testmode_draw_text_table(&k_testmode_main_labels[0], 1);
        testmode_draw_string_list(10, 7, 10, k_testmode_main_items);
        testmode_draw_text_table(&k_testmode_main_labels[1], 2);
        testmode_move_cursor(8, 7, 10, 2);
        if (g_pad_state[0].trig & 4) {
            g_game_work.cursor[1]++;
            g_game_work.cursor[3] = g_game_work.cursor[4] = 0;
        }
        break;
    case 2:
        switch (g_game_work.cursor[2]) {
        case 0:
            testmode_input_screen();
            break;
        case 1:
            testmode_output_screen();
            break;
        case 2:
            testmode_sound_screen();
            break;
        case 3:
            testmode_color_test_screen();
            break;
        case 4:
            testmode_dot_screen();
            break;
        case 5:
            testmode_game_data_counters_screen();
            break;
        case 6:
            testmode_configuration_screen();
            break;
        case 7:
            testmode_memory_check_screen();
            break;
        case 8:
            testmode_game_check_menu();
            break;
        case 9:
            g_game_work.f22 = 0;
            g_game_work.cursor[1] = 0;
            break;
        }
        break;
    }
}

void testmode_game_check_menu(void)
{
    switch (g_game_work.cursor[3]) {
    case 0:
        testmode_draw_text_table(&k_testmode_main_labels[0], 1);
        testmode_draw_string_list(10, 7, 7, k_testmode_game_check_items);
        testmode_draw_text_table(&k_testmode_main_labels[1], 2);
        testmode_move_cursor(8, 7, 7, 4);
        if (g_pad_state[0].trig & 4) {
            g_game_work.cursor[3]++;
            g_game_work.cursor[5] = 0;
            g_game_work.cursor[6] = 0;
        }
        break;
    case 1:
        switch (g_game_work.cursor[4]) {
        case 0:
            dbgmotion_update();
            break;
        case 1:
            dbgedit_update();
            break;
        case 2:
            testmode_entry_2_noop_stub();
            break;
        case 3:
            testmode_entry_3_noop_stub();
            break;
        case 4:
            testmode_ending_viewer_update();
            break;
        case 5:
            ending_mode_frame();
            break;
        default:
            g_game_work.cursor[1] = 0;
            g_game_work.cursor[4] = 0;
            break;
        }
        break;
    }
}

void testmode_input_screen(void)
{
    int i;
    int j;
    int found;

    testmode_draw_title_and_footer(k_testmode_main_items[0]);
    testmode_draw_text_table(k_testmode_input_labels, 8);
    for (i = 0; i < 2; i++) {
        found = 0;
        for (j = 0; j < 4; j++) {
            if ((g_pad_state[i].held & k_testmode_input_buttons[j][i].mask) == k_testmode_input_buttons[j][i].mask) {
                found = 1;
                dbg_print_at(k_txt_input_pressed, k_testmode_input_buttons[j][i].x * 16.0f,
                             k_testmode_input_buttons[j][i].y * 8.0f, 1, 16.0f, 8.0f);
            } else {
                dbg_print_at(k_txt_input_released, k_testmode_input_buttons[j][i].x * 16.0f,
                             k_testmode_input_buttons[j][i].y * 8.0f, 7, 16.0f, 8.0f);
            }
        }
        for (j = 4; j < 8; j++) {
            if (found == 0 && (g_pad_state[i].held & k_testmode_input_buttons[j][i].mask)) {
                dbg_print_at(k_txt_input_pressed, k_testmode_input_buttons[j][i].x * 16.0f,
                             k_testmode_input_buttons[j][i].y * 8.0f, 1, 16.0f, 8.0f);
            } else {
                dbg_print_at(k_txt_input_released, k_testmode_input_buttons[j][i].x * 16.0f,
                             k_testmode_input_buttons[j][i].y * 8.0f, 7, 16.0f, 8.0f);
            }
        }
        for (j = 8; j < 19; j++) {
            if (g_pad_state[i].held & k_testmode_input_buttons[j][i].mask) {
                dbg_print_at(k_txt_input_pressed, k_testmode_input_buttons[j][i].x * 16.0f,
                             k_testmode_input_buttons[j][i].y * 8.0f, 1, 16.0f, 8.0f);
            } else {
                dbg_print_at(k_txt_input_released, k_testmode_input_buttons[j][i].x * 16.0f,
                             k_testmode_input_buttons[j][i].y * 8.0f, 7, 16.0f, 8.0f);
            }
        }
    }
    testmode_check_exit_combo();
}

void testmode_output_screen(void)
{
    testmode_draw_title_and_footer(k_testmode_main_items[1]);
    testmode_draw_text_table(k_testmode_output_labels, 3);
    testmode_check_exit_combo();
}

void testmode_sound_screen(void)
{
    int i;
    Int7 ypos;
    Ptr12 names;

    ypos = k_sound_test_row_y;
    names = k_sound_test_row_names;

    switch (g_game_work.cursor[3]) {
    case 0:
        res_load_match_sound_banks(g_game_work.snd[1], g_game_work.snd[0], g_game_work.snd[0]);
        g_game_work.cursor[3]++;
        g_game_work.cursor[4] = 0;
        g_game_work.snd[0] = g_game_work.snd[1] = g_game_work.snd[2] = g_game_work.snd[3] =
            g_game_work.snd[4] = g_game_work.snd[5] = g_game_work.snd[6] = g_game_work.snd[7] = 0;
    case 1:
        if (g_pad_state[0].trig & 16) {
            if (--g_game_work.cursor[4] > 6 || (int)g_game_work.cursor[4] < 0) {
                g_game_work.cursor[4] = 6;
            }
        }
        if (g_pad_state[0].trig & 32) {
            if (++g_game_work.cursor[4] > 6) {
                g_game_work.cursor[4] = 0;
            }
        }
        switch (g_game_work.cursor[4]) {
        case 0:
            if (g_pad_state[0].trig & 64) {
                if (--g_game_work.snd[0] < 0) {
                    g_game_work.snd[0] = 11;
                }
            }
            if (g_pad_state[0].trig & 128) {
                if (++g_game_work.snd[0] >= 12) {
                    g_game_work.snd[0] = 0;
                }
            }
            if (g_pad_state[0].trig & 4) {
                if ((signed char)g_game_work.snd[0] == 11) {
                    res_load_ending_sound_banks(0);
                } else {
                    res_load_match_sound_banks(g_game_work.snd[0], g_game_work.snd[0],
                                               g_game_work.snd[0]);
                }
            }
            break;
        case 1:
            if (g_pad_state[0].trig & 64) {
                g_game_work.snd[1]--;
            }
            if (g_pad_state[0].trig & 128) {
                g_game_work.snd[1]++;
            }
            if (g_pad_state[1].trig & 64) {
                g_game_work.snd[1] -= 16;
            }
            if (g_pad_state[1].trig & 128) {
                g_game_work.snd[1] += 16;
            }
            g_game_work.snd[1] &= 0xFF;
            if (g_pad_state[0].trig & 4) {
                snd_play_test_inst(g_game_work.snd[1]);
            }
            if (g_pad_state[0].trig & 2) {
                bgm_stop_all();
            }
            break;
        case 2:
            if (g_pad_state[0].trig & 64) {
                g_game_work.snd[2]--;
            }
            if (g_pad_state[0].trig & 128) {
                g_game_work.snd[2]++;
            }
            if (g_pad_state[1].trig & 64) {
                g_game_work.snd[2] -= 16;
            }
            if (g_pad_state[1].trig & 128) {
                g_game_work.snd[2] += 16;
            }
            g_game_work.snd[2] &= 0xFF;
            if (g_pad_state[0].trig & 4) {
                snd_play_test_select_se(g_game_work.snd[2]);
            } else if (g_pad_state[0].trig & 2) {
                bgm_stop_all();
            }
            break;
        case 3:
            if (g_pad_state[0].trig & 64) {
                g_game_work.snd[3]--;
            }
            if (g_pad_state[0].trig & 128) {
                g_game_work.snd[3]++;
            }
            if (g_pad_state[1].trig & 64) {
                g_game_work.snd[3] -= 16;
            }
            if (g_pad_state[1].trig & 128) {
                g_game_work.snd[3] += 16;
            }
            g_game_work.snd[3] &= 0xFF;
            if (g_pad_state[0].trig & 4) {
                snd_play_test_common_se(g_game_work.snd[3]);
            }
            if (g_pad_state[0].trig & 2) {
                snd_stop_port(2);
            }
            break;
        case 4:
            if (g_pad_state[0].trig & 64) {
                g_game_work.snd[4]--;
            }
            if (g_pad_state[0].trig & 128) {
                g_game_work.snd[4]++;
            }
            if (g_pad_state[1].trig & 64) {
                g_game_work.snd[4] -= 16;
            }
            if (g_pad_state[1].trig & 128) {
                g_game_work.snd[4] += 16;
            }
            g_game_work.snd[4] &= 0xFF;
            if (g_pad_state[0].trig & 4) {
                if ((signed char)g_game_work.snd[0] == 11) {
                    snd_play_test_ending_se(g_game_work.snd[4]);
                } else {
                    snd_play_test_player_voice(g_game_work.snd[4], g_game_work.snd[0]);
                }
            }
            if (g_pad_state[0].trig & 2) {
                snd_stop_port(4);
            }
            break;
        case 5:
            if (g_pad_state[0].trig & 64) {
                g_game_work.snd[5]--;
            }
            if (g_pad_state[0].trig & 128) {
                g_game_work.snd[5]++;
            }
            if (g_pad_state[1].trig & 64) {
                g_game_work.snd[5] -= 16;
            }
            if (g_pad_state[1].trig & 128) {
                g_game_work.snd[5] += 16;
            }
            g_game_work.snd[5] &= 0xFF;
            if (g_pad_state[0].trig & 4) {
                snd_play_test_stage_se(g_game_work.snd[5]);
            }
            if (g_pad_state[0].trig & 2) {
                snd_stop_port(6);
            }
            break;
        default:
            if (g_pad_state[0].trig & 64) {
                g_game_work.snd[6]--;
            }
            if (g_pad_state[0].trig & 128) {
                g_game_work.snd[6]++;
            }
            if (g_pad_state[1].trig & 64) {
                g_game_work.snd[6] -= 16;
            }
            if (g_pad_state[1].trig & 128) {
                g_game_work.snd[6] += 16;
            }
            g_game_work.snd[6] &= 0xFF;
            if (g_pad_state[0].trig & 4) {
                snd_play_test_henshin_se(g_game_work.snd[6]);
            }
            if (g_pad_state[0].trig & 2) {
                bgm_stop_all();
            }
            break;
        }
        break;
    }
    dbg_print_at(k_txt_cursor_star, 128.0f, ypos.v[g_game_work.cursor[4]] * 8.0f, 7, 16.0f, 8.0f);
    testmode_draw_title_and_footer(k_testmode_main_items[2]);
    testmode_draw_text_table(k_testmode_sound_labels, 11);
    dbg_print_at(names.v[g_game_work.snd[0]], 304.0f, 80.0f, 7, 16.0f, 8.0f);
    for (i = 0; i < 6; i++) {
        sprintf(g_dbg_text_buf, k_fmt_02x, g_game_work.snd[i + 1]);
        dbg_print_at(g_dbg_text_buf, 320.0f, (i + 16) * 8.0f, 7, 16.0f, 8.0f);
    }
    if (testmode_check_exit_combo()) {
        bgm_stop_all();
    }
}

void testmode_draw_color_bars(void)
{
    UiSprite sp;

    sp._00 = g_res_test_tex.b;
    sp.x = 96.0f;
    sp.y = 64.0f;
    sp.z = 7.0f;
    sp.rot = 0;
    sp.layer = 5;
    sp.alpha = 1.0f;
    sp.scale_x = 2.125f;
    sp.scale_y = 1.5f;
    (*(float *)sp._18) = 0.0f;
    (*(float *)&sp._18[1]) = 0.0f;
    (*(float *)&sp._18[2]) = 1.0f;
    (*(float *)&sp._18[3]) = 1.0f;
    sp._30 = 2;
    nl_sprite_draw(&sp);
}

void testmode_color_test_screen(void)
{
    testmode_draw_color_bars();
    testmode_draw_text_table(k_testmode_color_labels, 5);
    testmode_check_exit_combo();
}

void testmode_dot_screen(void)
{
    testmode_draw_title_and_footer(k_testmode_main_items[4]);
    testmode_check_exit_combo();
}

void testmode_game_data_counters_screen(void)
{
    int i;

    testmode_draw_title_and_footer(k_testmode_main_items[5]);
    testmode_draw_text_table(k_testmode_counter_labels, 4);
    sprintf(g_dbg_text_buf, k_fmt_08d, g_game_work.coins);
    dbg_print_at(g_dbg_text_buf, 400.0f, 64.0f, 7, 16.0f, 8.0f);
    sprintf(g_dbg_text_buf, k_fmt_08d, g_game_work.plays);
    dbg_print_at(g_dbg_text_buf, 400.0f, 80.0f, 7, 16.0f, 8.0f);
    sprintf(g_dbg_text_buf, k_fmt_08d, g_game_work.time);
    dbg_print_at(g_dbg_text_buf, 400.0f, 96.0f, 7, 16.0f, 8.0f);
    for (i = 0; i < 11; i++) {
        sprintf(g_dbg_text_buf, k_fmt_plx_d, i, g_game_work.pl_cnt[i]);
        dbg_print_at(g_dbg_text_buf, 112.0f, (i + 15) * 8, 7, 16.0f, 8.0f);
    }
    for (i = 0; i < 9; i++) {
        sprintf(g_dbg_text_buf, k_fmt_stgx_d, i, g_game_work.stg_cnt[i]);
        dbg_print_at(g_dbg_text_buf, 112.0f, (i + 30) * 8, 7, 16.0f, 8.0f);
    }
    if ((g_pad_state[0].trig & 8) && (g_pad_state[0].trig & 2) && (g_pad_state[0].trig & 1)) {
        for (i = 0; i < 11; i++) {
            g_game_work.pl_cnt[i] = 0;
        }
        for (i = 0; i < 11; i++) {
            g_game_work.arr80[i] = 0;
        }
        for (i = 0; i < 11; i++) {
            g_game_work.arrac[i] = 0;
        }
        for (i = 0; i < 9; i++) {
            g_game_work.stg_cnt[i] = 0;
        }
        for (i = 0; i < 11; i++) {
            g_game_work.arrfc[i] = 0;
        }
    }
    testmode_check_exit_combo();
}

void testmode_configuration_screen(void)
{
    switch (g_game_work.cursor[3]) {
    case 0:
        g_game_work.cursor[3]++;
    case 1:
        testmode_draw_text_table(&k_testmode_main_labels[5], 1);
        testmode_draw_text_table(&k_testmode_main_labels[1], 1);
        testmode_draw_string_list(10, 7, 4, k_testmode_config_items);
        testmode_move_cursor(8, 7, 4, 4);
        switch (g_game_work.cursor[4]) {
        case 0:
        case 1:
        case 3:
            if (g_pad_state[0].trig & 4) {
                g_game_work.cursor[3]++;
            }
            testmode_draw_text_table(&k_testmode_main_labels[2], 1);
            break;
        case 2:
            if (((g_pad_state[0].trig & 4) && (g_pad_state[0].held & 2)) ||
                ((g_pad_state[0].trig & 2) && (g_pad_state[0].held & 4))) {
                g_game_work.cursor[3]++;
                g_game_work.cursor[5] = 0;
            }
            testmode_draw_text_table(&k_testmode_main_labels[6], 1);
            dbg_print_at(k_testmode_config_items[2], 160.0f, 88.0f, 1, 16.0f, 8.0f);
            break;
        }
        break;
    case 2:
        switch (g_game_work.cursor[4]) {
        case 0:
            testmode_system_config_screen();
            break;
        case 1:
            testmode_game_config_submenu();
            break;
        case 2:
            g_game_work.cursor[3] = 1;
            g_game_work.cursor[4] = 0;
            memcpy(g_testmode_system_config[0],
                   &k_testmode_system_config_presets[(unsigned char)(g_testmode_system_config[0][5] * 20)], 20);
            break;
        case 3:
            if (g_testmode_system_config[0][0] >= 0 && g_testmode_system_config[0][0] <= 8) {
                g_coin_work.coin_per_cred = 1;
                g_coin_work.cred_per_coin = g_testmode_system_config[0][0] + 1;
                g_coin_work.freeplay = 0;
                g_game_work.freeplay = 0;
            }
            if (g_testmode_system_config[0][0] >= 9 && g_testmode_system_config[0][0] <= 16) {
                g_coin_work.coin_per_cred = g_testmode_system_config[0][0] - 7;
                g_coin_work.cred_per_coin = 1;
                g_coin_work.freeplay = 0;
                g_game_work.freeplay = 0;
            }
            if (g_testmode_system_config[0][0] == 17) {
                g_coin_work.coin_per_cred = 1;
                g_coin_work.cred_per_coin = 1;
                g_coin_work.freeplay = 1;
                g_game_work.freeplay = 0;
            }
            if (g_testmode_system_config[0][0] == 18) {
                g_coin_work.coin_per_cred = 1;
                g_coin_work.cred_per_coin = 1;
                g_coin_work.freeplay = 0;
                g_game_work.freeplay = 1;
            }
            g_game_work.coin_mode = g_testmode_system_config[0][0];
            g_coin_work.chuter = g_game_work.chuter = g_testmode_system_config[0][1];
            g_game_work.c0 = g_testmode_system_config[0][2];
            g_game_work.demo_sound = g_testmode_system_config[0][3];
            g_game_work.c1 = g_testmode_system_config[0][4];
            g_game_work.region = g_testmode_system_config[0][5];
            g_game_work.c2 = g_testmode_system_config[0][6];
            g_game_work.c3 = g_testmode_system_config[0][7];
            g_game_work.c4 = g_testmode_system_config[0][10];
            g_game_work.c5 = g_testmode_system_config[0][11];
            g_game_work.c6 = g_testmode_system_config[0][12];
            g_game_work.c7 = g_testmode_system_config[0][13];
            g_game_work.c8 = g_testmode_system_config[0][14];
            g_game_work.c9 = g_testmode_system_config[0][15];
            g_game_work.c10 = g_testmode_system_config[0][16];
            g_game_work.cursor[3]++;
            g_game_work.cursor[4] = 0;
            break;
        }
        break;
    case 3:
        g_game_work.cursor[1] = 0;
        g_game_work.cursor[3] = 0;
        g_game_work.cursor[4] = 0;
        g_game_work.cursor[5] = 0;
        break;
    }
}

static void testmode_system_config_screen(void)
{
    switch (g_game_work.cursor[5]) {
    case 0:
        g_game_work.cursor[5]++;
        g_testmode_saved_option = g_testmode_system_config[0][2];
    case 1:
        if (g_testmode_system_config[0][5] == 1) {
            testmode_draw_text_table(&k_testmode_main_labels[7], 1);
            testmode_draw_string_list(4, 7, 9, k_testmode_system_config_items_b);
            testmode_move_config_cursor(2, 7, 9, 6);
            testmode_draw_config_values_b(8, 8, 9);
            if (g_game_work.cursor[6] != 8) {
                testmode_adjust_option_value(g_game_work.cursor[6], k_testmode_option_ranges_b,
                                             &g_testmode_system_config[0][g_game_work.cursor[6]]);
            }
            switch (g_game_work.cursor[6]) {
            case 0:
                if (g_testmode_system_config[0][0] == 17) {
                    g_testmode_system_config[0][2] = 1;
                } else {
                    g_testmode_system_config[0][2] = g_testmode_saved_option;
                }
                testmode_draw_text_table(&k_testmode_main_labels[9], 2);
                break;
            case 8:
                if (g_pad_state[0].trig & 4) {
                    g_game_work.cursor[5]++;
                }
                testmode_draw_text_table(&k_testmode_main_labels[11], 2);
                break;
            default:
                g_testmode_saved_option = g_testmode_system_config[0][2];
                testmode_draw_text_table(&k_testmode_main_labels[9], 2);
                break;
            }
        } else {
            testmode_draw_text_table(&k_testmode_main_labels[7], 1);
            testmode_draw_string_list(4, 7, 8, k_testmode_system_config_items_a);
            testmode_move_config_cursor(2, 7, 8, 6);
            testmode_draw_config_values_a(8, 8, 8);
            if (g_game_work.cursor[6] != 7) {
                testmode_adjust_option_value(g_game_work.cursor[6], k_testmode_option_ranges_a,
                                             &g_testmode_system_config[0][g_game_work.cursor[6]]);
            }
            switch (g_game_work.cursor[6]) {
            case 0:
                if (g_testmode_system_config[0][0] == 17) {
                    g_testmode_system_config[0][2] = 1;
                } else {
                    g_testmode_system_config[0][2] = g_testmode_saved_option;
                }
                testmode_draw_text_table(&k_testmode_main_labels[9], 2);
                break;
            case 7:
                if (g_pad_state[0].trig & 4) {
                    g_game_work.cursor[5]++;
                }
                testmode_draw_text_table(&k_testmode_main_labels[11], 2);
                break;
            default:
                g_testmode_saved_option = g_testmode_system_config[0][2];
                testmode_draw_text_table(&k_testmode_main_labels[9], 2);
                break;
            }
        }
        break;
    case 2:
        g_game_work.cursor[3] = 0;
        g_game_work.cursor[5] = 0;
        g_game_work.cursor[6] = 0;
        break;
    }
}

static void testmode_game_config_submenu(void)
{
    switch (g_game_work.cursor[5]) {
    case 0:
        g_game_work.cursor[5]++;
    case 1:
        testmode_draw_text_table(&k_testmode_main_labels[8], 1);
        testmode_draw_string_list(4, 7, 8, k_testmode_game_config_items);
        testmode_move_cursor(2, 7, 8, 6);
        testmode_draw_game_config_values(8, 8, 8);
        if (g_game_work.cursor[6] != 7) {
            testmode_adjust_option_value(g_game_work.cursor[6], k_testmode_game_option_ranges,
                                         &g_testmode_system_config[1][g_game_work.cursor[6]]);
        }
        switch (g_game_work.cursor[6]) {
        case 5:
            testmode_draw_text_table(&k_testmode_main_labels[9], 2);
            break;
        default:
            testmode_draw_text_table(&k_testmode_main_labels[9], 2);
            break;
        case 7:
            if (g_pad_state[0].trig & 4) {
                g_game_work.cursor[5]++;
            }
            testmode_draw_text_table(&k_testmode_main_labels[11], 2);
            break;
        }
        break;
    case 2:
        if (g_testmode_system_config[1][5] == 1) {
            g_testmode_system_config[0][0] = 0;
            g_testmode_system_config[0][1] = 0;
            g_testmode_system_config[0][2] = 0;
        }
        g_game_work.cursor[3] = 0;
        g_game_work.cursor[5] = 0;
        g_game_work.cursor[6] = 0;
        break;
    }
}

void testmode_memory_check_screen(void)
{
    int n;
    int i;
    int j;
    int k;
    int *p;
    int d;

    testmode_draw_title_and_footer(k_testmode_memory_titles[0]);
    switch (g_game_work.cursor[5]) {
    case 0:
        g_game_work.cursor[5]++;
        for (i = 0, p = g_testmode_rom_sums; i < 20; i++, p++) {
            *p = 0;
        }
        g_game_work.cursor[6] = 0;
        break;
    case 1:
        g_game_work.cursor[5]++;
        break;
    case 2:
        g_game_work.cursor[5]++;
        break;
    case 3:
        p = (int *)&k_rom_check_entries[g_game_work.cursor[6]];
        n = p[1];
        if (0U) {
            g_game_work.coins = 0x10000;
            g_game_work.time = 0x0d000000;
        }
        while (n > 0) {
            for (j = 0; j < 64; j++) {
                for (k = 0, p = (int *)0x0d000000; k < 0x10000; k += 4, p++) {
                    if (0U) {
                        *p = 0;
                        p = 0;
                    }
                    g_testmode_rom_sums[g_game_work.cursor[6]] += *p;
                    n = n - 4;
                    if (n <= 0) {
                        break;
                    }
                }
                if (n <= 0) {
                    break;
                }
            }
        }
        if (g_testmode_rom_sums[g_game_work.cursor[6]] == k_rom_check_entries[g_game_work.cursor[6]].sum) {
            g_testmode_rom_sums[g_game_work.cursor[6]] = 0;
        } else {
            g_testmode_rom_sums[g_game_work.cursor[6]] = -1;
        }
        g_game_work.cursor[6]++;
        if (k_rom_check_entries[g_game_work.cursor[6]].addr == -1 || 20 <= g_game_work.cursor[6]) {
            g_game_work.cursor[5]++;
        }
        break;
    case 4:
        if (testmode_check_exit_combo()) {
            g_game_work.cursor[5] = 0;
            g_game_work.cursor[6] = 0;
        }
        break;
    }
    for (i = 0; i < g_game_work.cursor[6]; i++) {
        sprintf(g_dbg_text_buf, k_fmt_rom_d_s, i,
                g_testmode_rom_sums[i] == 0 ? k_txt_rom_ok : k_txt_rom_ng);
        d = i - 10;
        dbg_print_at(g_dbg_text_buf, (d < 0 ? 9 : 17) * 16.0f, ((d < 0 ? i : d) + 10) * 8.0f, 7,
                     16.0f, 8.0f);
    }
    if (0U) {
        g_game_work.coins = (int)dbg_print_at;
        *(float *)&g_game_work.plays = 16.0f;
    }
}

void testmode_draw_string_list(int x, int y, int n, char **s)
{
    int i;

    for (i = 0; i < n; i++) {
        dbg_print_at(s[i], x * 16.0f, (i * 2 + y) * 8.0f, 7, 16.0f, 8.0f);
    }
}

void testmode_move_cursor(int x, int y, int n, int idx)
{
    if (g_pad_state[0].trig & 16) {
        if (g_game_work.cursor[idx] == 0) {
            g_game_work.cursor[idx] = n - 1;
        } else {
            g_game_work.cursor[idx]--;
        }
    }
    if (g_pad_state[0].trig & 32) {
        if (g_game_work.cursor[idx] == n - 1) {
            g_game_work.cursor[idx] = 0;
        } else {
            g_game_work.cursor[idx]++;
        }
    }
    dbg_print_at(k_txt_cursor_star, x * 16.0f, (g_game_work.cursor[idx] * 2 + y) * 8.0f, 7, 16.0f,
                 8.0f);
}

void testmode_move_config_cursor(int x, int y, int n, int idx)
{
    if (g_pad_state[0].trig & 16) {
        if (g_testmode_system_config[0][0] == 17 && g_game_work.cursor[idx] == 3) {
            g_game_work.cursor[idx] = 2;
        }
        if (g_game_work.cursor[idx] == 0) {
            g_game_work.cursor[idx] = n - 1;
        } else {
            g_game_work.cursor[idx]--;
        }
    }
    if (g_pad_state[0].trig & 32) {
        if (g_testmode_system_config[0][0] == 17 && g_game_work.cursor[idx] == 1) {
            g_game_work.cursor[idx] = 2;
        }
        if (g_game_work.cursor[idx] == n - 1) {
            g_game_work.cursor[idx] = 0;
        } else {
            g_game_work.cursor[idx]++;
        }
    }
    dbg_print_at(k_txt_cursor_star, x * 16.0f, (g_game_work.cursor[idx] * 2 + y) * 8.0f, 7, 16.0f,
                 8.0f);
}

void testmode_draw_config_values_a(int x, int y, int n)
{
    int i;

    for (i = 0; i < n - 1; i++) {
        dbg_print_at(
            g_tbl_testmode_value_strings[k_testmode_option_ranges_a[i][0] + g_testmode_system_config[0][i]],
            x * 16.0f, (i * 2 + y) * 8.0f, 7, 16.0f, 8.0f);
    }
}

void testmode_draw_config_values_b(int x, int y, int n)
{
    int i;

    for (i = 0; i < n - 1; i++) {
        dbg_print_at(
            g_tbl_testmode_value_strings[k_testmode_option_ranges_b[i][0] + g_testmode_system_config[0][i]],
            x * 16.0f, (i * 2 + y) * 8.0f, 7, 16.0f, 8.0f);
    }
}

void testmode_draw_game_config_values(int x, int y, int n)
{
    int i;

    for (i = 0; i < n - 1; i++) {
        dbg_print_at(
            g_tbl_testmode_value_strings[k_testmode_game_option_ranges[i][0] + g_testmode_game_config_view[i]],
            x * 16.0f, (i * 2 + y) * 8.0f, 7, 16.0f, 8.0f);
    }
}

void testmode_adjust_option_value(int i, signed char (*tbl)[2], unsigned char *v)
{
    if ((g_pad_state[0].trig & 0xF0) == 0x40 || (g_pad_state[0].trig & 4)) {
        if (*v == 0) {
            *v = tbl[i][1] - 1;
        } else {
            *v = *v - 1;
        }
    }
    if ((g_pad_state[0].trig & 0xF0) == 0x80 || (g_pad_state[0].trig & 2)) {
        if (*v == tbl[i][1] - 1) {
            *v = 0;
        } else {
            (*v)++;
        }
    }
}

char testmode_check_exit_combo(void)
{
    if (((g_pad_state[0].trig & 8) && (g_pad_state[0].held & 4)) ||
        ((g_pad_state[0].trig & 4) && (g_pad_state[0].held & 8))) {
        g_game_work.cursor[1] = 0;
        g_game_work.cursor[3] = 0;
        g_game_work.cursor[4] = 0;
        return 1;
    }
    return 0;
}

void testmode_draw_title_and_footer(char *title)
{
    dbg_print_at(title, 192.0f, 32.0f, 7, 16.0f, 8.0f);
    testmode_draw_text_table(k_testmode_footer_labels, 1);
}

void testmode_draw_text_table(TextEntry *t, int n)
{
    int i;

    for (i = 0; i < n; i++, t++) {
        dbg_print_at(t->text, t->x * 16.0f, t->y * 8.0f, t->color, 16.0f, 8.0f);
    }
}

void testmode_draw_text_table_8px(TextEntry *t, int n)
{
    int i;

    for (i = 0; i < n; i++, t++) {
        dbg_print_at(t->text, t->x * 8.0f, t->y * 8.0f, t->color, 16.0f, 8.0f);
    }
}

char testmode_check_start_shot1(void)
{
    if (((g_pad_state[0].trig & 8) && (g_pad_state[0].held & 4)) ||
        ((g_pad_state[0].trig & 4) && (g_pad_state[0].held & 8))) {
        return 1;
    }
    return 0;
}

void testmode_draw_game_config_options(char n, OptionEntry *t, char idx, char flag)
{
    int i;
    signed char *p;

    for (i = 0; i < n; i++) {
        dbg_print_at(t[i].text, t[i].x * 8.0f, t[i].y * 8.0f, 7, 16.0f, 8.0f);
        if (i < n - 2) {
            if (!(flag == 0 && i == 3)) {
                p = g_game_config.v;
                p += i;
                dbg_print_at(k_game_config_value_names[t[i].first + *p], 152.0f, t[i].y * 8.0f, 7, 16.0f, 8.0f);
            }
        }
    }
}

void testmode_edit_game_config_option(char n, OptionEntry *t, char idx, char flag)
{
    int c;
    signed char *p;

    if (g_pad_state[0].trig & 16) {
        g_game_work.cursor[idx]--;
        if (flag == 0 && g_game_work.cursor[idx] == 3)
            g_game_work.cursor[idx]--;
        if (g_game_work.cursor[idx] & 0x80)
            g_game_work.cursor[idx] = n - 1;
    } else if (g_pad_state[0].trig & 32) {
        g_game_work.cursor[idx]++;
        if (flag == 0 && g_game_work.cursor[idx] == 3)
            g_game_work.cursor[idx]++;
        if (g_game_work.cursor[idx] > n - 1)
            g_game_work.cursor[idx] = 0;
    }
    c = g_game_work.cursor[idx];
    if (c < n - 2) {
        p = g_game_config.v;
        p += c;
        if ((g_pad_state[0].trig & 0xF0) == 0x40 || (g_pad_state[0].trig & 4)) {
            (*p)--;
            if (*p < 0)
                *p = t[c].count - 1;
        } else if ((g_pad_state[0].trig & 0xF0) == 0x80 || (g_pad_state[0].trig & 2)) {
            (*p)++;
            if (*p > t[c].count - 1)
                *p = 0;
        }
    }
    dbg_print_at(k_txt_cursor_arrow, 16.0f, t[c].y * 8.0f, 7, 16.0f, 8.0f);
}

void testmode_game_config_commit(void)
{
    g_game_config.v[0] = g_game_work.c0;
    g_game_config.v[1] = g_game_work.c1;
    g_game_config.v[2] = g_game_work.c2;
    g_game_config.v[3] = g_game_work.c3;
    g_game_config.v[4] = g_game_work.c4;
    g_game_config.v[5] = g_game_work.c5;
    g_game_config.v[6] = g_game_work.c6;
    g_game_config.v[7] = g_game_work.c7;
    g_game_config.v[8] = g_game_work.c8;
    g_game_config.v[9] = g_game_work.c9;
    g_game_config.v[10] = g_game_work.c10;
}

void testmode_game_config_load(void)
{
    g_game_work.c0 = g_game_config.v[0];
    g_game_work.c1 = g_game_config.v[1];
    g_game_work.c2 = g_game_config.v[2];
    g_game_work.c3 = g_game_config.v[3];
    g_game_work.c4 = g_game_config.v[4];
    g_game_work.c5 = g_game_config.v[5];
    g_game_work.c6 = g_game_config.v[6];
    g_game_work.c7 = g_game_config.v[7];
    g_game_work.c8 = g_game_config.v[8];
    g_game_work.c9 = g_game_config.v[9];
    g_game_work.c10 = g_game_config.v[10];
}

void testmode_game_config_reset(void)
{
    g_game_config = k_game_config_defaults[g_region_variant];
    testmode_game_config_load();
}

void testmode_game_config_screen(void)
{
    switch (g_game_work.cursor[3]) {
    case 0:
        g_game_work.cursor[3]++;
        g_game_work.cursor[4] = 0;
        testmode_game_config_commit();
    case 1:
        testmode_draw_text_table(&k_testmode_game_config_labels[0], 2);
        testmode_edit_game_config_option(13, g_game_work.region != 1 ? k_game_config_options : k_game_config_options_region1, 4,
                     g_game_work.region == 1 ? 1 : 0);
        testmode_draw_game_config_options(13, g_game_work.region != 1 ? k_game_config_options : k_game_config_options_region1, 4,
                     g_game_work.region == 1 ? 1 : 0);
        switch (g_game_work.cursor[4]) {
        default:
            testmode_draw_text_table(&k_testmode_game_config_labels[2], 2);
            if (g_game_config.v[9] == 1)
                g_game_config.v[0] = 0;
            break;
        case 11:
            testmode_draw_text_table(&k_testmode_game_config_labels[4], 1);
            if (((g_pad_state[0].trig & 4) && (g_pad_state[0].held & 2)) ||
                ((g_pad_state[0].trig & 2) && (g_pad_state[0].held & 4)))
                g_game_config = k_game_config_defaults[g_game_work.region];
            break;
        case 12:
            testmode_draw_text_table(&k_testmode_game_config_labels[5], 2);
            if (g_pad_state[0].trig & 4) {
                g_game_work.cursor[3]++;
                g_game_work.cursor[4] = 0;
            }
            break;
        }
        break;
    default:
        testmode_game_config_load();
        g_game_work.cursor[1] = 1;
        g_game_work.cursor[3] = 0;
        g_game_work.cursor[4] = 0;
        g_game_work.cursor[5] = 0;
        break;
    }
}

void testmode_input_test_screen(void)
{
    int i;
    int j;
    int found;
    int test;

    testmode_draw_text_table_8px(k_testmode_input_test_labels, 11);
    for (i = 0; i < 2; i++) {
        found = 0;
        for (j = 0; j < 4; j++) {
            if ((g_pad_state[i].held & k_input_test_buttons[j][i].mask) == k_input_test_buttons[j][i].mask) {
                found = 1;
                dbg_print_at(k_txt_input_pressed, k_input_test_buttons[j][i].x * 8.0f,
                             k_input_test_buttons[j][i].y * 8.0f, 1, 16.0f, 8.0f);
            } else {
                dbg_print_at(k_txt_input_released, k_input_test_buttons[j][i].x * 8.0f,
                             k_input_test_buttons[j][i].y * 8.0f, 7, 16.0f, 8.0f);
            }
        }
        for (j = 4; j < 8; j++) {
            if (found == 0 && (g_pad_state[i].held & k_input_test_buttons[j][i].mask)) {
                dbg_print_at(k_txt_input_pressed, k_input_test_buttons[j][i].x * 8.0f,
                             k_input_test_buttons[j][i].y * 8.0f, 1, 16.0f, 8.0f);
            } else {
                dbg_print_at(k_txt_input_released, k_input_test_buttons[j][i].x * 8.0f,
                             k_input_test_buttons[j][i].y * 8.0f, 7, 16.0f, 8.0f);
            }
        }
        for (j = 8; j < 13; j++) {
            if (g_pad_state[i].held & k_input_test_buttons[j][i].mask) {
                dbg_print_at(k_txt_input_pressed, k_input_test_buttons[j][i].x * 8.0f,
                             k_input_test_buttons[j][i].y * 8.0f, 1, 16.0f, 8.0f);
            } else {
                dbg_print_at(k_txt_input_released, k_input_test_buttons[j][i].x * 8.0f,
                             k_input_test_buttons[j][i].y * 8.0f, 7, 16.0f, 8.0f);
            }
        }
    }
    test = 0;
    if (test) {
        dbg_print_at(k_txt_input_pressed, k_input_test_buttons[13][0].x * 8.0f, k_input_test_buttons[13][0].y * 8.0f, 1,
                     16.0f, 8.0f);
    } else {
        dbg_print_at(k_txt_input_released, k_input_test_buttons[13][0].x * 8.0f, k_input_test_buttons[13][0].y * 8.0f, 7,
                     16.0f, 8.0f);
    }
    if (testmode_check_start_shot1()) {
        g_game_work.cursor[1] = 1;
        g_game_work.cursor[3] = 0;
        g_game_work.cursor[4] = 0;
        g_game_work.cursor[5] = 0;
    }
}

void testmode_game_data_screen(void)
{
    testmode_draw_text_table_8px(k_testmode_game_data_labels, 6);
    sprintf(g_dbg_text_buf, k_fmt_d_d_d, g_game_work.coins, g_game_work.coins, g_game_work.coins);
    dbg_print_at(g_dbg_text_buf, 200.0f, 72.0f, 7, 16.0f, 8.0f);
    sprintf(g_dbg_text_buf, k_fmt_08d, g_game_work.coins);
    dbg_print_at(g_dbg_text_buf, 200.0f, 88.0f, 7, 16.0f, 8.0f);
    sprintf(g_dbg_text_buf, k_fmt_08d, g_game_work.plays);
    dbg_print_at(g_dbg_text_buf, 200.0f, 104.0f, 7, 16.0f, 8.0f);
    sprintf(g_dbg_text_buf, k_fmt_08d, g_game_work.time);
    dbg_print_at(g_dbg_text_buf, 200.0f, 120.0f, 7, 16.0f, 8.0f);
    if (testmode_check_start_shot1()) {
        g_game_work.cursor[1] = 1;
        g_game_work.cursor[3] = 0;
        g_game_work.cursor[4] = 0;
        g_game_work.cursor[5] = 0;
    }
}

void testmode_start_noop_stub(void)
{
}

void testmode_draw_select_menu(int n, int idx, TextEntry *t)
{
    int i;

    if (g_pad_state[0].trig & 16) {
        if (g_game_work.cursor[idx] == 0) {
            g_game_work.cursor[idx] = n - 1;
        } else {
            g_game_work.cursor[idx]--;
        }
    } else if (g_pad_state[0].trig & 32) {
        if (g_game_work.cursor[idx] == n - 1) {
            g_game_work.cursor[idx] = 0;
        } else {
            g_game_work.cursor[idx]++;
        }
    }
    dbg_print_at(k_txt_cursor_star, 72.0f, t[g_game_work.cursor[idx]].y * 8.0f, 7, 16.0f, 8.0f);
    for (i = 0; i < n; i++) {
        dbg_print_at(t[i].text, t[i].x * 8.0f, t[i].y * 8.0f, 7, 16.0f, 8.0f);
    }
}

void testmode_main(void)
{
    switch (g_game_work.cursor[1]) {
    case 0:
        g_game_work.cursor[1]++;
        g_game_work.cursor[2] = 0;
        break;
    case 1:
        g_game_work.cursor[1]++;
    case 2:
        testmode_draw_text_table(k_testmode_game_labels, 3);
        testmode_draw_select_menu(4, 2, k_testmode_select_items);
        if (g_pad_state[0].trig & 4) {
            g_game_work.cursor[1]++;
            g_game_work.cursor[3] = g_game_work.cursor[4] = 0;
        }
        break;
    default:
        switch (g_game_work.cursor[2]) {
        case 0:
            testmode_input_test_screen();
            break;
        case 1:
            testmode_game_data_screen();
            break;
        case 2:
            testmode_game_config_screen();
            break;
        default:
            g_game_work.f22 = 0;
            g_game_work.cursor[1] = 0;
            break;
        }
        break;
    }
}

void testmode_scene_update(void)
{
    switch (g_game_work.cursor[0]) {
    case 0:
        g_game_work.cursor[0]++;
        testmode_start_noop_stub();
    case 1:
        testmode_main();
        break;
    }
}
