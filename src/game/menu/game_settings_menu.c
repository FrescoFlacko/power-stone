/* @unit 0c0195f0-0c019bf4 -extra=a=400 */
/* The unlockable game options screen of the title menu */

#define OWN_g_pad_state
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    signed char bytes[11];
} OptBlock;

typedef struct {
    signed char phase;
    signed char sel;
    char _02[2];
    signed char row;
    signed char max_row;
    short angle;
    OptBlock saved;
} OptMenu;

typedef struct {
    short id;
    char pad[2];
    Vec2 pos;
} BgEntry;

typedef struct {
    Vec2 pos;
    float dx, scale_x;
} RowEntry;

typedef struct {
    char _00[20];
    signed char option0, option1, option2, option3;
    char _18[2];
    signed char option6, option7, option8;
} SaveOptionsView;

extern OptMenu g_opt_game_settings_work;
extern OptBlock g_opt_unlock_flags;
extern PadButtons g_pad_state;
extern SaveOptionsView g_save_options;
extern BgEntry k_opt_game_panel_sprites[];
extern RowEntry k_opt_game_rows[];

extern void *memset(void *, int, unsigned int);
extern void snd_play_side_se(int, int);
extern void opt_reset_game_options(void);
extern void menu_option_return_to_title(void);
extern float math_sin_angle16(int);
extern void ui_sprite_queue_add(UiSprite *src, void *model, int tex, int frame, int flip, int c6);

void opt_game_settings_move_cursor(OptMenu *obj, signed char dir);
void opt_game_settings_draw(OptMenu *menu, OptBlock *opts);

#define OPT_SAVED (&g_opt_game_settings_work.saved)
#define W1 (*(unsigned short *)&g_pad_state.release)
#define W2 g_pad_state.angle

void opt_game_settings_init(void)
{
    memset(&g_opt_game_settings_work, 0, 8);
}

int opt_game_settings_changed(void)
{
    register OptBlock *current = &g_opt_unlock_flags;
    OptBlock *saved = OPT_SAVED;
    if (saved->bytes[4] != current->bytes[4])
        return 1;
    if (saved->bytes[5] != current->bytes[5])
        return 1;
    if (saved->bytes[6] != current->bytes[6])
        return 1;
    if (saved->bytes[7] != current->bytes[7])
        return 1;
    if (saved->bytes[8] != current->bytes[8])
        return 1;
    if (saved->bytes[9] != current->bytes[9])
        return 1;
    if (saved->bytes[10] != current->bytes[10])
        return 1;
    return 0;
}

/* Runs the game settings page. Rows 0 to 3 are shown only when unlocked. Up/down moves, left/right
   changes a value with wrap-around, A on the last row restores the defaults, and START keeps the
   changes and returns to the title, where a save prompt follows if something changed. */
void opt_game_settings_main(void)
{
    OptMenu *menu;
    OptBlock *options;
    signed char *option_ptr;
    signed char option_max;

    menu = &g_opt_game_settings_work;
    options = &g_opt_unlock_flags;
    switch (menu->phase) {
    case 0:
        menu->phase++;
        *OPT_SAVED = *options;
        menu->sel = 7;
        opt_game_settings_move_cursor(menu, 1);
        menu->angle = 0;
        menu->row = 0;
        menu->max_row = 7;
        if (options->bytes[0] == 0)
            menu->max_row--;
        if (options->bytes[1] == 0)
            menu->max_row--;
        if (options->bytes[2] == 0)
            menu->max_row--;
        if (options->bytes[3] == 0)
            menu->max_row--;
    case 1:
        if ((W1 & BTN_UP) || (W2 & BTN_UP)) {
            snd_play_side_se(0, SE_MENU_MOVE);
            opt_game_settings_move_cursor(menu, 0);
            if (--menu->row < 0)
                menu->row = menu->max_row;
        } else if ((W1 & BTN_DOWN) || (W2 & BTN_DOWN)) {
            snd_play_side_se(0, SE_MENU_MOVE);
            opt_game_settings_move_cursor(menu, 1);
            if (++menu->row > menu->max_row)
                menu->row = 0;
        }
        switch (menu->sel) {
        case 0:
            option_ptr = &options->bytes[4];
            option_max = 2;
            break;
        case 1:
            option_ptr = &options->bytes[5];
            option_max = 1;
            break;
        case 2:
            option_ptr = &options->bytes[6];
            option_max = 1;
            break;
        case 3:
            option_ptr = &options->bytes[7];
            option_max = 1;
            break;
        case 4:
            option_ptr = &options->bytes[8];
            option_max = 1;
            break;
        case 5:
            option_ptr = &options->bytes[9];
            option_max = 3;
            break;
        case 6:
            option_ptr = &options->bytes[10];
            option_max = 3;
            break;
        case 7:
            option_ptr = 0;
            break;
        }
        if (menu->sel == 7) {
            if ((W1 & BTN_A) || (W2 & BTN_A)) {
                snd_play_side_se(0, SE_MENU_CONFIRM);
                opt_reset_game_options();
                options->bytes[4] = g_save_options.option1;
                options->bytes[5] = g_save_options.option2;
                options->bytes[6] = g_save_options.option0;
                options->bytes[7] = g_save_options.option3;
                options->bytes[8] = g_save_options.option6;
                options->bytes[9] = g_save_options.option7;
                options->bytes[10] = g_save_options.option8;
            }
        } else {
            if ((W1 & BTN_RIGHT) || (W2 & BTN_RIGHT)) {
                snd_play_side_se(0, SE_MENU_CHANGE);
                *option_ptr = *option_ptr + 1;
                if (*option_ptr > option_max)
                    *option_ptr = 0;
            } else if ((W1 & BTN_LEFT) || (W2 & BTN_LEFT)) {
                snd_play_side_se(0, SE_MENU_CHANGE);
                *option_ptr = *option_ptr - 1;
                if (*option_ptr < 0)
                    *option_ptr = option_max;
            }
        }
        menu->angle += 1456;
        opt_game_settings_draw(menu, options);
        if ((W1 & BTN_START) || (W2 & BTN_START)) {
            menu->phase++;
            snd_play_side_se(0, SE_MENU_CONFIRM);
        }
        break;
    default:
        menu_option_return_to_title();
        break;
    }
}

void opt_game_settings_move_cursor(OptMenu *obj, signed char dir)
{
    if (dir) {
        if (++obj->sel > 7)
            obj->sel = 0;
        if (obj->sel == 0 && g_opt_game_item0_unlocked == 0)
            obj->sel++;
        if (obj->sel == 1 && g_opt_game_item1_unlocked == 0)
            obj->sel++;
        if (obj->sel == 2 && g_opt_game_item2_unlocked == 0)
            obj->sel++;
        if (obj->sel == 3 && g_opt_game_item3_unlocked == 0)
            obj->sel++;
    } else {
        if (--obj->sel < 0)
            obj->sel = 7;
        if (obj->sel == 3 && g_opt_game_item3_unlocked == 0)
            obj->sel--;
        if (obj->sel == 2 && g_opt_game_item2_unlocked == 0)
            obj->sel--;
        if (obj->sel == 1 && g_opt_game_item1_unlocked == 0)
            obj->sel--;
        if (obj->sel == 0 && g_opt_game_item0_unlocked == 0)
            obj->sel = 7;
    }
}

void opt_game_settings_queue_row(OptMenu *obj, signed char idx, signed char step, float y)
{
    UiSprite sprite;

    sprite.x = k_opt_game_rows[idx].dx * (float)step + k_opt_game_rows[idx].pos.x;
    sprite.y = k_opt_game_rows[idx].pos.y;
    sprite.z = 7.1f;
    sprite.rot = 0;
    sprite.layer = 5;
    if (obj->row == idx)
        sprite.alpha = 1.0f;
    else
        sprite.alpha = 0.5f;
    sprite.scale_x = k_opt_game_rows[idx].scale_x;
    sprite.scale_y = 1.0f;
    ui_sprite_queue_add(&sprite, &g_res_option, 1, 24, 0, 0);
}

/* Queues one background panel sprite of the game settings screen */
void opt_game_settings_queue_panel(short idx)
{
    UiSprite sprite;

    *(Vec2 *)&sprite.x = ((BgEntry *)((char *)k_opt_game_panel_sprites + (short)(idx * 12)))->pos;
    sprite.z = 7.0f;
    sprite.rot = 0;
    sprite.alpha = 1.0f;
    sprite.layer = 5;
    sprite.scale_x = 1.0f;
    sprite.scale_y = 1.0f;
    ui_sprite_queue_add(&sprite, &g_res_option, 1,
                        ((BgEntry *)((char *)k_opt_game_panel_sprites + (short)(idx * 12)))->id, 0,
                        0);
}

void opt_game_settings_queue_cursor(OptMenu *obj, signed char slot)
{
    UiSprite sprite;

    sprite.x = 32.0f;
    sprite.y = 80.0f + 40.0f * (float)slot;
    sprite.z = 7.1f;
    sprite.rot = 0;
    sprite.layer = 5;
    sprite.alpha = 0.75f + 0.25f * math_sin_angle16(obj->angle);
    sprite.scale_x = k_opt_game_cursor_widths[slot];
    sprite.scale_y = 1.0f;
    ui_sprite_queue_add(&sprite, &g_res_option, 1, 24, 0, 0);
}

void opt_game_settings_draw(OptMenu *menu, OptBlock *opts)
{
    unsigned int i;

    for (i = 0; i < 44; i++)
        opt_game_settings_queue_panel(i);
    opt_game_settings_queue_cursor(menu, menu->row);
    if (opts->bytes[0] != 0)
        opt_game_settings_queue_row(menu, 0, opts->bytes[4], 80.0f);
    if (opts->bytes[1] != 0)
        opt_game_settings_queue_row(menu, 1, opts->bytes[5], 120.0f);
    if (opts->bytes[2] != 0)
        opt_game_settings_queue_row(menu, 2, opts->bytes[6], 160.0f);
    if (opts->bytes[3] != 0)
        opt_game_settings_queue_row(menu, 3, opts->bytes[7], 200.0f);
    opt_game_settings_queue_row(menu, 4, opts->bytes[8], 240.0f);
    opt_game_settings_queue_row(menu, 5, opts->bytes[9], 280.0f);
    opt_game_settings_queue_row(menu, 6, opts->bytes[10], 320.0f);
}
