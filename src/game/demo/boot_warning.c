/* @unit 0c0d54c0-0c0d57a4 @fill 00 -extra=a=400 -macsave=1 */
/* Power-on screens: the version screen, then the warning screen */

#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    float x;
    float y;
    char *text;
} TextLine;

typedef struct {
    int color;
    TextLine *lines;
    int count;
} TextPage;

extern TextPage k_warning_pages_by_language[7];
extern void gfx_set_background_color(int r, int g, int b);
extern void stage_clear_lights(void);
extern void ui_sprite_queue_reset(void);
extern void res_switch_scene(int scene);
extern void game_clear_win_records(void);
extern int sprintf(char *buf, char *fmt, ...);
extern void dbg_print_at(char *text, float x, float y, float w, float h, int layer);
extern void dbg_set_text_color(int color);

void boot_screens_init(void);

void boot_screens_update(void)
{
    char *step;

    switch (g_game_work.scene) {
    case 0:
        gfx_set_background_color(0xff000000, 0xff000000, 0xff000000);
        g_game_work.scene = 1;
        step = (char *)g_game_work.step;
        step[0] = step[1] = step[2] = step[3] = step[4] = step[5] = step[6] = step[7] = step[8] =
            step[9] = 0;
        stage_clear_lights();
        ui_sprite_queue_reset();
    case 1:
        boot_screens_init();
        break;
    }
}

void boot_screens_init(void)
{
    switch ((*(unsigned char *)g_boot_screen_step)) {
    case 0:
        (*(unsigned char *)g_boot_screen_step)++;
        res_switch_scene(RES_SCENE_BOOT);
        game_clear_win_records();
    }
    g_boot_screen_done = 0;
}

void boot_advance_to_version_screen(void)
{
    g_game_work.step[1]++;
    g_game_work.wait = 180;
}

void version_screen_draw(void)
{
    if ((g_pad_state[0].trig & BTN_AXY) || (g_pad_state[1].trig & BTN_AXY)) {
        g_game_work.wait = 1;
    }
    g_game_work.wait--;
    if (g_game_work.wait == 0) {
        g_game_work.step[0]++;
        g_game_work.step[1] = 0;
    } else {
        sprintf(g_dbg_text_buf, k_txt_power_stone);
        dbg_print_at(g_dbg_text_buf, 240.0f, 160.0f, DBG_CHAR_W, DBG_CHAR_H, DBG_COLOR_TEXT);
        sprintf(g_dbg_text_buf, k_fmt_s, k_txt_aug_05_1999);
        dbg_print_at(g_dbg_text_buf, 256.0f, 192.0f, DBG_CHAR_W, DBG_CHAR_H, DBG_COLOR_TEXT);
        sprintf(g_dbg_text_buf, k_fmt_s, k_txt_09_55_56);
        dbg_print_at(g_dbg_text_buf, 256.0f, 224.0f, DBG_CHAR_W, DBG_CHAR_H, DBG_COLOR_TEXT);
        sprintf(g_dbg_text_buf, k_txt_debugger_version);
        dbg_print_at(g_dbg_text_buf, 224.0f, 256.0f, DBG_CHAR_W, DBG_CHAR_H, DBG_COLOR_TEXT);
    }
}

void boot_advance_to_warning_screen(void)
{
    g_game_work.step[1]++;
    g_game_work.wait = 180;
}

void warning_screen_draw(void)
{
    int lang;
    int i;

    if ((g_pad_state[0].trig & BTN_AXY) || (g_pad_state[1].trig & BTN_AXY)) {
        g_game_work.wait = 1;
    }
    g_game_work.wait--;
    if (g_game_work.wait == 0) {
        g_game_work.step[0]++;
        g_game_work.step[1] = 0;
        return;
    }
    switch (g_game_work.region) {
    case 0:
        lang = 0;
        break;
    case 1:
        lang = 1;
        break;
    case 2:
        lang = 2;
        break;
    case 3:
        lang = 3;
        break;
    case 4:
        lang = 4;
        break;
    case 5:
        lang = 5;
        break;
    case 6:
        lang = 6;
        break;
    }
    dbg_set_text_color(k_warning_pages_by_language[lang].color);
    for (i = 0; i < k_warning_pages_by_language[lang].count; i++) {
        dbg_print_at(k_warning_pages_by_language[lang].lines[i].text,
                     k_warning_pages_by_language[lang].lines[i].x,
                     k_warning_pages_by_language[lang].lines[i].y, DBG_CHAR_W, DBG_CHAR_H,
                     DBG_COLOR_TEXT);
    }
    dbg_set_text_color(-1);
}
