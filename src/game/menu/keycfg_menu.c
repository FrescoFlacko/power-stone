/* @unit 0c017a24-0c0195f0 -extra=a=400 */
/* Key configuration screen: 3D controller models, cursors and button labels
   for both players. */
#define OWN_g_game_work
#define OWN_g_pad_state
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

/* Rows after the six buttons */
#define KEYCFG_ROW_DEFAULTS 6
#define KEYCFG_ROW_DONE 7

typedef unsigned char u8;
typedef struct {
    char state; /* 0x00 */
    char b1; /* 0x01 */
    char cur; /* 0x02 */
    char prev; /* 0x03 */
    char btn[8]; /* 0x04 */
    char turning; /* 0x0c */
    char type; /* 0x0d */
    char f0e; /* 0x0e */
    char lost; /* 0x0f */
} PlayerCfg;
typedef struct {
    char b0, b1; /* 0x00 */
    char opt0, opt1, opt2, opt3, opt4, opt5; /* 0x02 */
    char step[8]; /* 0x08 */
    short mask; /* 0x10 */
    char pad12[2]; /* 0x12 */
    char saved0, saved1, saved2, saved3, saved4, saved5; /* 0x14 */
    char saved_btn[2][8]; /* 0x1a */
    PlayerCfg pl[2]; /* 0x2a */
} KeyCfgFlat;
typedef union {
    KeyCfgFlat f;
    struct {
        char mode;
        char row[3]; /* 0x01 */
        char opt[4]; /* 0x04 */
        char step[8]; /* 0x08 */
    } a;
} KeyCfgWork;
typedef struct {
    short tex; /* 0x00 */
    short f2;
    Vec2 pos; /* 0x04 */
} KeycfgSprite;
typedef struct {
    signed char opt[8];
    signed char keys[2][8];
} KeycfgSave;
typedef struct {
    unsigned short press;
    char p02[18];
} PadPress;
typedef struct {
    signed char b[0x100];
} GameWorkB;
extern KeyCfgWork g_keycfg_work;
extern SaveOptions g_save_options;
extern int g_res_key_cfg;
extern void opt_reset_key_config(int player);
extern GameObject *obj_create(int cls, int kind, int parts, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void obj_tick_class(int cls);
extern void obj_part_change_model(ObjPart *, void *, int);
extern KeycfgSave g_keycfg_saved;
extern PadPress g_keycfg_pad_press[4];
extern PadState g_pad_state[4];
extern KeycfgSprite k_keycfg_sprites[40];
extern void ui_sprite_queue_add(UiSprite *, void *, int, int, int, int);
extern GameWorkB g_game_work;
extern void snd_play_side_se(int side, int id);
extern void opt_reset_system_settings(void);
char keycfg_obj_in_mask(GameObject *o);
void keycfg_edit_button_value(char n, char row);
void keycfg_reset_player_keys(char player);
extern int vib_is_any_active(void);
extern int pad_get_type(int);
extern void menu_option_return_to_title(void);
void keycfg_step_cursor_row(char n);
void keycfg_queue_table_sprite(char n);
void keycfg_queue_table_sprite_scaled(char n, float scale, float alpha);
void keycfg_load_settings_to_screen(void);
void keycfg_commit_screen_to_settings(void);
void keycfg_reset_system_settings(void);
void keycfg_spawn_background(short mask);
void keycfg_spawn_pad_model_type_a(char player, short mask);
void keycfg_spawn_pad_model_type_b(char player, short mask);
void keycfg_spawn_action_labels(char player, short mask);
void keycfg_spawn_cursor(char player, short mask);
void keycfg_spawn_type_panel(char player, short mask);
void keycfg_run_objects_in_mask(short mask);

void keycfg_menu_init(void)
{
    *(char *)&g_keycfg_work = 0;
}

/* Runs the system settings screen. Mode 0 loads the settings. Mode 1 is the settings page: up/down
   picks one of eight rows (vibration is skipped when no pad can vibrate), left/right changes the
   value with wrap-around, A opens the key configuration or restores the defaults, and START saves
   and returns to the title. Mode 2 is the key configuration: each player edits their own pad, pads
   can be unplugged and plugged back in, and the page returns when neither player is still editing.
   */
void keycfg_menu_main(void)
{
    int i;

    switch (g_keycfg_work.a.mode) {
    case 0:
        g_keycfg_work.a.mode++;
        g_keycfg_work.a.row[0] = SYSCFG_DIFFICULTY;
        g_keycfg_work.a.step[4] = 0;
        g_keycfg_work.a.step[5] = 0;
        g_keycfg_work.a.step[6] = 0;
        g_keycfg_work.a.step[7] = 0;
        keycfg_load_settings_to_screen();
    case 1:
        if ((g_pad_state[0].trig & BTN_UP) || (g_pad_state[1].trig & BTN_UP)) {
            snd_play_side_se(0, SE_MENU_MOVE);
            g_keycfg_work.a.row[0]--;
            if (!vib_is_any_active()) {
                if (g_keycfg_work.a.row[0] == SYSCFG_VIBRATION) {
                    g_keycfg_work.a.row[0]--;
                }
            }
        }
        if ((g_pad_state[0].trig & BTN_DOWN) || (g_pad_state[1].trig & BTN_DOWN)) {
            snd_play_side_se(0, SE_MENU_MOVE);
            g_keycfg_work.a.row[0]++;
            if (!vib_is_any_active()) {
                if (g_keycfg_work.a.row[0] == SYSCFG_VIBRATION) {
                    g_keycfg_work.a.row[0]++;
                }
            }
        }
        /* never runs: steers SHC's register and scheduling choices (README.md) */
        if (0U) {
            vib_is_any_active();
        }
        if (g_keycfg_work.a.row[0] < 0) {
            g_keycfg_work.a.row[0] = SYSCFG_DEFAULTS;
        }
        if (g_keycfg_work.a.row[0] > SYSCFG_DEFAULTS) {
            g_keycfg_work.a.row[0] = SYSCFG_DIFFICULTY;
        }
        switch (g_keycfg_work.a.row[0]) {
        case SYSCFG_DIFFICULTY:
            if ((g_pad_state[0].trig & BTN_LEFT) || (g_pad_state[1].trig & BTN_LEFT)) {
                g_keycfg_work.a.row[1]--;
                snd_play_side_se(0, SE_MENU_CHANGE);
            }
            if ((g_pad_state[0].trig & BTN_RIGHT) || (g_pad_state[1].trig & BTN_RIGHT)) {
                g_keycfg_work.a.row[1]++;
                snd_play_side_se(0, SE_MENU_CHANGE);
            }
            if (g_keycfg_work.a.row[1] < 0) {
                g_keycfg_work.a.row[1] = 7;
            }
            if (g_keycfg_work.a.row[1] > 7) {
                g_keycfg_work.a.row[1] = 0;
            }
            break;
        case SYSCFG_ROUND_TIME:
            if ((g_pad_state[0].trig & BTN_LEFT) || (g_pad_state[1].trig & BTN_LEFT)) {
                g_keycfg_work.a.row[2]--;
                snd_play_side_se(0, SE_MENU_CHANGE);
            }
            if ((g_pad_state[0].trig & BTN_RIGHT) || (g_pad_state[1].trig & BTN_RIGHT)) {
                g_keycfg_work.a.row[2]++;
                snd_play_side_se(0, SE_MENU_CHANGE);
            }
            if (g_keycfg_work.a.row[2] < 0) {
                g_keycfg_work.a.row[2] = 4;
            }
            if (g_keycfg_work.a.row[2] > 4) {
                g_keycfg_work.a.row[2] = 0;
            }
            break;
        case SYSCFG_ROUNDS:
            if ((g_pad_state[0].trig & BTN_LEFT) || (g_pad_state[1].trig & BTN_LEFT)) {
                g_keycfg_work.a.opt[0]--;
                snd_play_side_se(0, SE_MENU_CHANGE);
            }
            if ((g_pad_state[0].trig & BTN_RIGHT) || (g_pad_state[1].trig & BTN_RIGHT)) {
                g_keycfg_work.a.opt[0]++;
                snd_play_side_se(0, SE_MENU_CHANGE);
            }
            if (g_keycfg_work.a.opt[0] < 0) {
                g_keycfg_work.a.opt[0] = 3;
            }
            if (g_keycfg_work.a.opt[0] > 3) {
                g_keycfg_work.a.opt[0] = 0;
            }
            break;
        case SYSCFG_DAMAGE_LEVEL:
            if ((g_pad_state[0].trig & BTN_LEFT) || (g_pad_state[1].trig & BTN_LEFT)) {
                g_keycfg_work.a.opt[1]--;
                snd_play_side_se(0, SE_MENU_CHANGE);
            }
            if ((g_pad_state[0].trig & BTN_RIGHT) || (g_pad_state[1].trig & BTN_RIGHT)) {
                g_keycfg_work.a.opt[1]++;
                snd_play_side_se(0, SE_MENU_CHANGE);
            }
            if (g_keycfg_work.a.opt[1] < 0) {
                g_keycfg_work.a.opt[1] = 3;
            }
            if (g_keycfg_work.a.opt[1] > 3) {
                g_keycfg_work.a.opt[1] = 0;
            }
            break;
        case SYSCFG_SOUND_MODE:
            if ((g_pad_state[0].trig & BTN_LEFT) || (g_pad_state[1].trig & BTN_LEFT)) {
                g_keycfg_work.a.opt[2]--;
                snd_play_side_se(0, SE_MENU_CHANGE);
            }
            if ((g_pad_state[0].trig & BTN_RIGHT) || (g_pad_state[1].trig & BTN_RIGHT)) {
                g_keycfg_work.a.opt[2]++;
                snd_play_side_se(0, SE_MENU_CHANGE);
            }
            if (g_keycfg_work.a.opt[2] < 0) {
                g_keycfg_work.a.opt[2] = 1;
            }
            if (g_keycfg_work.a.opt[2] > 1) {
                g_keycfg_work.a.opt[2] = 0;
            }
            break;
        case SYSCFG_VIBRATION:
            if (vib_is_any_active()) {
                if ((g_pad_state[0].trig & BTN_LEFT) || (g_pad_state[1].trig & BTN_LEFT)) {
                    g_keycfg_work.a.opt[3]--;
                    snd_play_side_se(0, SE_MENU_CHANGE);
                }
                if ((g_pad_state[0].trig & BTN_RIGHT) || (g_pad_state[1].trig & BTN_RIGHT)) {
                    g_keycfg_work.a.opt[3]++;
                    snd_play_side_se(0, SE_MENU_CHANGE);
                }
                if (g_keycfg_work.a.opt[3] < 0) {
                    g_keycfg_work.a.opt[3] = 1;
                }
                if (g_keycfg_work.a.opt[3] > 1) {
                    g_keycfg_work.a.opt[3] = 0;
                }
            } else {
                g_keycfg_work.a.row[0]++;
            }
            break;
        case SYSCFG_KEY_CONFIG:
            if ((g_pad_state[0].trig & BTN_A) || (g_pad_state[1].trig & BTN_A)) {
                snd_play_side_se(0, SE_MENU_CONFIRM);
                g_keycfg_work.a.mode++;
                g_keycfg_work.a.step[0] = (g_keycfg_work.a.mode, 0);
            }
            break;
        case SYSCFG_DEFAULTS:
            if ((g_pad_state[0].trig & BTN_A) || (g_pad_state[1].trig & BTN_A)) {
                snd_play_side_se(0, SE_MENU_CONFIRM);
                keycfg_reset_system_settings();
            }
            break;
        }
        keycfg_queue_table_sprite(0);
        keycfg_queue_table_sprite(1);
        keycfg_queue_table_sprite(2);
        keycfg_queue_table_sprite(3);
        keycfg_queue_table_sprite(4);
        keycfg_queue_table_sprite(5);
        keycfg_queue_table_sprite(6);
        keycfg_queue_table_sprite(7);
        keycfg_queue_table_sprite(8);
        if (vib_is_any_active()) {
            keycfg_queue_table_sprite(9);
        }
        keycfg_queue_table_sprite(10);
        keycfg_queue_table_sprite(11);
        keycfg_queue_table_sprite(12);
        keycfg_queue_table_sprite(13);
        keycfg_queue_table_sprite(14);
        keycfg_queue_table_sprite(15);
        keycfg_queue_table_sprite(61);
        keycfg_queue_table_sprite(62);
        keycfg_queue_table_sprite_scaled(g_keycfg_work.a.row[0] + 53,
                                         k_keycfg_cursor_scale_x[g_keycfg_work.a.row[0]],
                                         k_keycfg_cursor_scale_y[g_keycfg_work.a.step[4]]);
        g_keycfg_work.a.step[5]++;
        g_keycfg_work.a.step[5] &= 1;
        if (!g_keycfg_work.a.step[5]) {
            g_keycfg_work.a.step[4]++;
            g_keycfg_work.a.step[4] &= 15;
        }
        if (g_keycfg_work.a.row[1] >= 0) {
            keycfg_queue_table_sprite(29);
        } else {
            keycfg_queue_table_sprite(37);
        }
        if (g_keycfg_work.a.row[1] >= 1) {
            keycfg_queue_table_sprite(30);
        } else {
            keycfg_queue_table_sprite(38);
        }
        if (g_keycfg_work.a.row[1] >= 2) {
            keycfg_queue_table_sprite(31);
        } else {
            keycfg_queue_table_sprite(39);
        }
        if (g_keycfg_work.a.row[1] >= 3) {
            keycfg_queue_table_sprite(32);
        } else {
            keycfg_queue_table_sprite(40);
        }
        if (g_keycfg_work.a.row[1] >= 4) {
            keycfg_queue_table_sprite(33);
        } else {
            keycfg_queue_table_sprite(41);
        }
        if (g_keycfg_work.a.row[1] >= 5) {
            keycfg_queue_table_sprite(34);
        } else {
            keycfg_queue_table_sprite(42);
        }
        if (g_keycfg_work.a.row[1] >= 6) {
            keycfg_queue_table_sprite(35);
        } else {
            keycfg_queue_table_sprite(43);
        }
        if (g_keycfg_work.a.row[1] >= 7) {
            keycfg_queue_table_sprite(36);
        } else {
            keycfg_queue_table_sprite(44);
        }
        keycfg_queue_table_sprite(g_keycfg_work.a.row[2] + 16);
        keycfg_queue_table_sprite(g_keycfg_work.a.opt[0] + 21);
        if (g_keycfg_work.a.opt[1] >= 0) {
            keycfg_queue_table_sprite(45);
        } else {
            keycfg_queue_table_sprite(49);
        }
        if (g_keycfg_work.a.opt[1] >= 1) {
            keycfg_queue_table_sprite(46);
        } else {
            keycfg_queue_table_sprite(50);
        }
        if (g_keycfg_work.a.opt[1] >= 2) {
            keycfg_queue_table_sprite(47);
        } else {
            keycfg_queue_table_sprite(51);
        }
        if (g_keycfg_work.a.opt[1] >= 3) {
            keycfg_queue_table_sprite(48);
        } else {
            keycfg_queue_table_sprite(52);
        }
        keycfg_queue_table_sprite(g_keycfg_work.a.opt[2] + 25);
        if (vib_is_any_active()) {
            keycfg_queue_table_sprite(g_keycfg_work.a.opt[3] + 27);
        }
        if ((g_pad_state[0].trig & BTN_START) || (g_pad_state[1].trig & BTN_START)) {
            snd_play_side_se(0, SE_MENU_CONFIRM);
            g_keycfg_work.a.mode = -1;
        }
        break;
    case 2:
        switch (g_keycfg_work.a.step[0]) {
        case 0:
            g_keycfg_work.a.step[0]++;
            g_keycfg_work.f.pl[0].state = 0;
            g_keycfg_work.f.pl[1].state = 0;
            g_keycfg_work.f.pl[0].lost = 0;
            g_keycfg_work.f.pl[1].lost = 0;
            g_keycfg_work.f.pl[0].cur = 7;
            g_keycfg_work.f.pl[1].cur = 7;
            keycfg_spawn_background(4);
        case 1:
            g_keycfg_work.a.step[0]++;
            for (i = 0; i < 2; i++) {
                if (g_keycfg_work.f.pl[i].state == 0) {
                    switch (pad_get_type(i)) {
                    case PAD_TYPE_NONE:
                        g_keycfg_work.f.pl[i].state = 0;
                        g_keycfg_work.f.pl[i].type = 0;
                        g_keycfg_work.f.pl[i].lost = 1;
                        keycfg_spawn_pad_model_type_a(i, i + 1);
                        break;
                    case PAD_TYPE_A:
                        g_keycfg_work.f.pl[i].state = 1;
                        g_keycfg_work.f.pl[i].type = 0;
                        keycfg_spawn_pad_model_type_a(i, i + 1);
                        break;
                    case PAD_TYPE_B:
                        g_keycfg_work.f.pl[i].state = 1;
                        g_keycfg_work.f.pl[i].type = 1;
                        keycfg_spawn_pad_model_type_b(i, i + 1);
                        break;
                    }
                    g_keycfg_work.f.pl[i].b1 = i;
                    keycfg_spawn_action_labels(i, i + 1);
                    keycfg_spawn_cursor(i, i + 1);
                    keycfg_spawn_type_panel(i, i + 1);
                }
            }
        case 2:
            for (i = 0; i < 2; i++) {
                if (g_keycfg_work.f.pl[i].state == 1) {
                    keycfg_step_cursor_row(i);
                } else if (g_pad_state[i].trig & BTN_B) {
                    g_keycfg_work.f.pl[i].state = 1;
                    snd_play_side_se(0, SE_MENU_CANCEL);
                }
                if (!pad_get_type(i)) {
                    g_keycfg_work.f.pl[i].lost = 1;
                    g_keycfg_work.f.pl[i].state = 0;
                    g_keycfg_work.f.pl[i].cur = 7;
                }
                if (g_keycfg_work.f.pl[i].lost == 1 && pad_get_type(i)) {
                    g_keycfg_work.f.pl[i].lost = 0;
                    g_keycfg_work.a.step[0] = 1;
                    keycfg_run_objects_in_mask(i + 1);
                }
            }
            if (g_keycfg_work.f.pl[0].state == 0 && g_keycfg_work.f.pl[1].state == 0) {
                g_keycfg_work.a.mode--;
                keycfg_run_objects_in_mask(4);
                keycfg_run_objects_in_mask(1);
                keycfg_run_objects_in_mask(2);
            }
            break;
        }
        break;
    default:
        keycfg_commit_screen_to_settings();
        menu_option_return_to_title();
        break;
    }
}

/* Moves one player's cursor through the eight rows of the key configuration. Rows 0 to 5 change a
   button, and which one depends on the pad type; row 6 restores the defaults and row 7 finishes. */
void keycfg_step_cursor_row(char side)
{
    g_keycfg_work.f.pl[side].prev = g_keycfg_work.f.pl[side].cur;
    if (g_pad_state[g_keycfg_work.f.pl[side].b1].trig & BTN_UP) {
        g_keycfg_work.f.pl[side].cur--;
        snd_play_side_se(0, SE_MENU_MOVE);
    }
    if (g_pad_state[g_keycfg_work.f.pl[side].b1].trig & BTN_DOWN) {
        g_keycfg_work.f.pl[side].cur++;
        snd_play_side_se(0, SE_MENU_MOVE);
    }
    if (g_keycfg_work.f.pl[side].cur < 0) {
        g_keycfg_work.f.pl[side].cur = KEYCFG_ROW_DONE;
    }
    if (g_keycfg_work.f.pl[side].cur > KEYCFG_ROW_DONE) {
        g_keycfg_work.f.pl[side].cur = 0;
    }
    switch (g_keycfg_work.f.pl[side].cur) {
    case 0:
        keycfg_edit_button_value(side, 0);
        break;
    case 1:
        keycfg_edit_button_value(side, 1);
        break;
    case 2:
        if (!g_keycfg_work.f.pl[side].type) {
            keycfg_edit_button_value(side, 2);
        } else {
            keycfg_edit_button_value(side, 6);
        }
        return;
    case 3:
        if (!g_keycfg_work.f.pl[side].type) {
            keycfg_edit_button_value(side, 3);
        } else {
            keycfg_edit_button_value(side, 2);
        }
        return;
    case 4:
        if (!g_keycfg_work.f.pl[side].type) {
            keycfg_edit_button_value(side, 4);
        } else {
            keycfg_edit_button_value(side, 3);
        }
        return;
    case 5:
        if (!g_keycfg_work.f.pl[side].type) {
            keycfg_edit_button_value(side, 5);
        } else {
            keycfg_edit_button_value(side, 7);
        }
        break;
    case KEYCFG_ROW_DEFAULTS:
        if (g_pad_state[side].trig & BTN_A) {
            snd_play_side_se(0, SE_MENU_CONFIRM);
            keycfg_reset_player_keys(side);
        }
        break;
    default:
        if (g_pad_state[side].trig & BTN_A) {
            snd_play_side_se(0, SE_MENU_CONFIRM);
            g_keycfg_work.f.pl[side].state = 0;
        }
        break;
    }
}

void keycfg_edit_button_value(char side, char row)
{
    if (g_keycfg_pad_press[g_keycfg_work.f.pl[side].b1].press & BTN_LEFT) {
        g_keycfg_work.f.pl[side].btn[row]--;
        snd_play_side_se(0, SE_MENU_CHANGE);
    }
    if (g_keycfg_pad_press[g_keycfg_work.f.pl[side].b1].press & BTN_RIGHT) {
        g_keycfg_work.f.pl[side].btn[row]++;
        snd_play_side_se(0, SE_MENU_CHANGE);
    }
    if (g_keycfg_work.f.pl[side].btn[row] < 0) {
        g_keycfg_work.f.pl[side].btn[row] = 8;
    }
    if (g_keycfg_work.f.pl[side].btn[row] > 8) {
        g_keycfg_work.f.pl[side].btn[row] = 0;
    }
}

void keycfg_queue_table_sprite(char index)
{
    UiSprite sprite;

    *(Vec2 *)&sprite.x = k_keycfg_sprites[index].pos;
    *(Vec2 *)&sprite.y = *(Vec2 *)&k_keycfg_sprites[index].pos.y;
    sprite.z = 7.0f;
    sprite.rot = 0;
    sprite.alpha = 1.0f;
    sprite.layer = 5;
    sprite.scale_x = 1.0f;
    sprite.scale_y = 1.0f;
    ui_sprite_queue_add(&sprite, &g_res_option, 0, k_keycfg_sprites[index].tex, 0, 0);
}

void keycfg_queue_table_sprite_scaled(char index, float scale, float alpha)
{
    UiSprite sprite;

    *(Vec2 *)&sprite.x = k_keycfg_sprites[index].pos;
    *(Vec2 *)&sprite.y = *(Vec2 *)&k_keycfg_sprites[index].pos.y;
    sprite.z = 7.0f;
    sprite.rot = 0;
    sprite.alpha = alpha;
    sprite.layer = 5;
    sprite.scale_x = scale;
    sprite.scale_y = 1.0f;
    ui_sprite_queue_add(&sprite, &g_res_option, 0, k_keycfg_sprites[index].tex, 0, 0);
}

void keycfg_load_settings_to_screen(void)
{
    int i;
    int j;

    g_keycfg_work.f.saved0 = g_keycfg_work.f.opt0 = g_keycfg_saved.opt[0];
    g_keycfg_work.f.saved1 = g_keycfg_work.f.opt1 = g_keycfg_saved.opt[1];
    g_keycfg_work.f.saved2 = g_keycfg_work.f.opt2 = g_keycfg_saved.opt[2];
    g_keycfg_work.f.saved3 = g_keycfg_work.f.opt3 = g_keycfg_saved.opt[3];
    g_keycfg_work.f.saved4 = g_keycfg_work.f.opt4 = g_keycfg_saved.opt[4];
    g_keycfg_work.f.saved5 = g_keycfg_work.f.opt5 = g_keycfg_saved.opt[5];
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 8; j++) {
            g_keycfg_work.f.saved_btn[i][j] = g_keycfg_work.f.pl[i].btn[j] =
                g_keycfg_saved.keys[i][j];
        }
    }
}

void keycfg_commit_screen_to_settings(void)
{
    int i;
    int j;

    g_keycfg_saved.opt[0] = g_keycfg_work.f.opt0;
    g_keycfg_saved.opt[1] = g_keycfg_work.f.opt1;
    g_keycfg_saved.opt[2] = g_keycfg_work.f.opt2;
    g_keycfg_saved.opt[3] = g_keycfg_work.f.opt3;
    g_keycfg_saved.opt[4] = g_keycfg_work.f.opt4;
    g_keycfg_saved.opt[5] = g_keycfg_work.f.opt5;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 8; j++) {
            g_keycfg_saved.keys[i][j] = g_keycfg_work.f.pl[i].btn[j];
        }
    }
}

void keycfg_reset_system_settings(void)
{
    opt_reset_system_settings();
    g_keycfg_work.f.opt0 = g_game_work.b[49];
    g_keycfg_work.f.opt1 = g_game_work.b[56];
    g_keycfg_work.f.opt2 = g_game_work.b[52];
    g_keycfg_work.f.opt3 = g_game_work.b[50];
    g_keycfg_work.f.opt4 = g_game_work.b[46];
    g_keycfg_work.f.opt5 = g_game_work.b[57];
}

void keycfg_reset_player_keys(char player)
{
    int i;

    opt_reset_key_config(player);
    for (i = 0; i < 8; i++) {
        g_keycfg_work.f.pl[player].btn[i] = g_save_options.key_config[player][i];
    }
}

int keycfg_settings_changed(void)
{
    int side, i;

    if (g_keycfg_work.f.saved0 != g_keycfg_work.f.opt0) {
        return 1;
    }
    if (g_keycfg_work.f.saved1 != g_keycfg_work.f.opt1) {
        return 1;
    }
    if (g_keycfg_work.f.saved2 != g_keycfg_work.f.opt2) {
        return 1;
    }
    if (g_keycfg_work.f.saved3 != g_keycfg_work.f.opt3) {
        return 1;
    }
    if (g_keycfg_work.f.saved4 != g_keycfg_work.f.opt4) {
        return 1;
    }
    if (g_keycfg_work.f.saved5 != g_keycfg_work.f.opt5) {
        return 1;
    }
    for (side = 0; side < 2; side++) {
        for (i = 0; i < 8; i++) {
            if (g_keycfg_work.f.saved_btn[side][i] != g_keycfg_work.f.pl[side].btn[i]) {
                return 1;
            }
        }
    }
    return 0;
}

void keycfg_tick_destroy_if_masked(GameObject *obj)
{
    if (keycfg_obj_in_mask(obj)) {
        obj_destroy(obj);
    }
}

/* Spawns the background panel of the key config screen */
void keycfg_spawn_background(short mask)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->update = keycfg_tick_destroy_if_masked;
        obj->active = 1;
        obj->slot = 2;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = 0;
        obj->pos.x = obj->pos.y = obj->pos.z = 0.0f;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->count_c = mask;
        obj->part[0]->active = 1;
        obj->part[0]->timer = 0;
        obj->part[0]->flags = DRAW_POS_ROT;
        obj_part_set_model(obj->part[0], &g_res_key_cfg, 26);
    }
}

/* Blinks the selected button of the first controller model and turns it to show the triggers */
void keycfg_tick_pad_model_type_a(GameObject *obj)
{
    int i;
    char prev_row, cur_row;
    char side = obj->slot;

    if (g_keycfg_work.f.pl[side].cur != g_keycfg_work.f.pl[side].prev) {
        obj_part_change_model(
            obj->part[prev_row], &g_res_key_cfg,
            k_keycfg_pad_models_a[(prev_row = g_keycfg_work.f.pl[side].prev) * 2]);
        obj->part[g_keycfg_work.f.pl[side].prev]->color.a = 1.0f;
        obj->state = 0;
        obj->sub = 0;
    }
    switch (obj->state) {
    case 0:
        if (g_keycfg_work.f.pl[side].cur >= 6) {
            obj->state = -1;
            obj->part[g_keycfg_work.f.pl[side].cur]->color.a = 1.0f;
            break;
        } else {
            obj->part[g_keycfg_work.f.pl[side].cur]->color.a = 0.0f;
            obj->timer = 0;
            obj->state++;
        }
    case 1:
        obj->part[g_keycfg_work.f.pl[side].cur]->color.a =
            k_keycfg_tick_pad_model_type_a_color[obj->timer];
        obj->timer++;
        obj->timer &= 15;
        if (obj->timer == 0) {
            obj->state++;
        }
        break;
    case 2:
        obj->work_d = 1 - obj->work_d;
        obj_part_change_model(
            obj->part[cur_row], &g_res_key_cfg,
            k_keycfg_pad_models_a[(cur_row = g_keycfg_work.f.pl[side].cur) * 2 + obj->work_d]);
        obj->state = 0;
        break;
    }
    g_keycfg_work.f.pl[side].turning = 0;
    switch (g_keycfg_work.f.pl[side].cur) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 6:
    case 7:
        switch (obj->sub) {
        case 0:
            if (obj->rot.y == 0) {
                obj->sub = -1;
            } else if (obj->rot.y < 0) {
                obj->sub = 1;
            } else {
                obj->sub = 2;
            }
            break;
        case 1:
            g_keycfg_work.f.pl[side].turning = 1;
            obj->rot.y += 0x400;
            if (obj->rot.y >= 0) {
                obj->sub = -1;
            }
            break;
        case 2:
            g_keycfg_work.f.pl[side].turning = 1;
            obj->rot.y -= 0x400;
            if (obj->rot.y <= 0) {
                obj->sub = -1;
            }
            break;
        default:
            obj->rot.y = 0;
            break;
        }
        break;
    case 4:
        switch (obj->sub) {
        case 0:
            obj->sub++;
        case 1:
            g_keycfg_work.f.pl[side].turning = 1;
            obj->rot.y += 0x400;
            if (obj->rot.y >= 0x3800) {
                obj->rot.y = 0x3800;
                obj->sub++;
            }
            break;
        }
        break;
    case 5:
        switch (obj->sub) {
        case 0:
            obj->sub++;
        case 1:
            g_keycfg_work.f.pl[side].turning = 1;
            obj->rot.y -= 0x400;
            if (obj->rot.y <= -0x3800) {
                obj->rot.y = -0x3800;
                obj->sub++;
            }
            break;
        }
    }
    if (g_keycfg_work.f.pl[side].state == 0) {
        for (i = 0; i < 7; i++) {
            obj->part[i]->color.a = 0.5f;
        }
    }
    if (g_keycfg_work.f.pl[side].state - obj->work_c == 1) {
        for (i = 0; i < 7; i++) {
            obj->part[i]->color.a = 1.0f;
        }
    }
    obj->work_c = g_keycfg_work.f.pl[side].state;
    if (keycfg_obj_in_mask(obj)) {
        obj_destroy(obj);
    }
}

/* Spawns the eight-part model of the first controller type */
void keycfg_spawn_pad_model_type_a(char player, short mask)
{
    int i;
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 8, 0)) != 0) {
        obj->update = keycfg_tick_pad_model_type_a;
        obj->active = 1;
        obj->slot = player;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = 0;
        obj->pos.x = obj->pos.y = obj->pos.z = 0.0f;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->alpha = 1.0f;
        obj->count_c = mask;
        obj->pos.x = player == 0 ? -160.0f : 160.0f;
        for (i = 0; i < 8; i++) {
            obj->part[i]->active = 1;
            obj->part[i]->timer = 0;
            obj->part[i]->flags = DRAW_POS_ROT | DRAW_ALPHA;
            obj->part[i]->color.a = 1.0f;
        }
        obj_part_set_model(obj->part[0], &g_res_key_cfg, 1);
        obj_part_set_model(obj->part[1], &g_res_key_cfg, 2);
        obj_part_set_model(obj->part[2], &g_res_key_cfg, 3);
        obj_part_set_model(obj->part[3], &g_res_key_cfg, 4);
        obj_part_set_model(obj->part[4], &g_res_key_cfg, 5);
        obj_part_set_model(obj->part[5], &g_res_key_cfg, 6);
        obj_part_set_model(obj->part[6], &g_res_key_cfg, 0);
        obj_part_set_model(obj->part[7], &g_res_key_cfg, 0);
        obj->part[7]->active = (obj->active, 0);
    }
}

/* Blinks the selected button of the second controller model */
void keycfg_tick_pad_model_type_b(GameObject *obj)
{
    int i;
    char prev_row, cur_row;
    char side = obj->slot;

    if (g_keycfg_work.f.pl[side].cur != g_keycfg_work.f.pl[side].prev) {
        obj_part_change_model(
            obj->part[prev_row], &g_res_key_cfg,
            k_keycfg_pad_models_b[(prev_row = g_keycfg_work.f.pl[side].prev) * 2]);
        obj->part[g_keycfg_work.f.pl[side].prev]->color.a = 1.0f;
        obj->state = 0;
    }
    switch (obj->state) {
    case 0:
        if (g_keycfg_work.f.pl[side].cur >= 6) {
            obj->state = -1;
            obj->part[g_keycfg_work.f.pl[side].cur]->color.a = 1.0f;
            break;
        } else {
            obj->part[g_keycfg_work.f.pl[side].cur]->color.a = 0.0f;
            obj->timer = 0;
            obj->state++;
        }
    case 1:
        obj->part[g_keycfg_work.f.pl[side].cur]->color.a =
            k_keycfg_tick_pad_model_type_a_color[obj->timer];
        obj->timer++;
        obj->timer &= 15;
        if (obj->timer == 0) {
            obj->state++;
        }
        break;
    case 2:
        obj->work_d = 1 - obj->work_d;
        obj_part_change_model(
            obj->part[cur_row], &g_res_key_cfg,
            k_keycfg_pad_models_b[(cur_row = g_keycfg_work.f.pl[side].cur) * 2 + obj->work_d]);
        obj->state = 0;
        break;
    }
    /* never runs: steers SHC's register and scheduling choices (README.md) */
    if (0U) {
        obj = 0;
    }
    if (g_keycfg_work.f.pl[side].state == 0) {
        for (i = 0; i < 7; i++) {
            obj->part[i]->color.a = 0.5f;
        }
    }
    if (g_keycfg_work.f.pl[side].state - obj->work_c == 1) {
        for (i = 0; i < 7; i++) {
            obj->part[i]->color.a = 1.0f;
        }
    }
    obj->work_c = g_keycfg_work.f.pl[side].state;
    if (keycfg_obj_in_mask(obj)) {
        obj_destroy(obj);
    }
}

/* Spawns the eight-part model of the second controller type */
void keycfg_spawn_pad_model_type_b(char player, short mask)
{
    int i;
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 8, 0)) != 0) {
        obj->update = keycfg_tick_pad_model_type_b;
        obj->active = 1;
        obj->slot = player;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = 0;
        obj->pos.x = obj->pos.y = obj->pos.z = 0.0f;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->alpha = 1.0f;
        obj->count_c = mask;
        obj->pos.x = player == 0 ? -160.0f : 160.0f;
        for (i = 0; i < 8; i++) {
            obj->part[i]->active = 1;
            obj->part[i]->timer = 0;
            obj->part[i]->flags = DRAW_POS_ROT | DRAW_ALPHA;
            obj->part[i]->color.a = 1.0f;
        }
        obj_part_set_model(obj->part[0], &g_res_key_cfg, 14);
        obj_part_set_model(obj->part[1], &g_res_key_cfg, 15);
        obj_part_set_model(obj->part[2], &g_res_key_cfg, 16);
        obj_part_set_model(obj->part[3], &g_res_key_cfg, 17);
        obj_part_set_model(obj->part[4], &g_res_key_cfg, 18);
        obj_part_set_model(obj->part[5], &g_res_key_cfg, 19);
        obj_part_set_model(obj->part[6], &g_res_key_cfg, 13);
        obj_part_set_model(obj->part[7], &g_res_key_cfg, 13);
        obj->part[7]->active = 0;
    }
}

/* Shows the action label assigned to each of the six buttons */
void keycfg_tick_action_labels(GameObject *obj)
{
    if (g_keycfg_work.f.pl[obj->slot].type == 0) {
        obj_part_change_model(obj->part[0], &g_res_key_cfg,
                              g_keycfg_work.f.pl[obj->slot].btn[0] + 30);
        obj_part_change_model(obj->part[1], &g_res_key_cfg,
                              g_keycfg_work.f.pl[obj->slot].btn[1] + 30);
        obj_part_change_model(obj->part[2], &g_res_key_cfg,
                              g_keycfg_work.f.pl[obj->slot].btn[2] + 30);
        obj_part_change_model(obj->part[3], &g_res_key_cfg,
                              g_keycfg_work.f.pl[obj->slot].btn[3] + 30);
        obj_part_change_model(obj->part[4], &g_res_key_cfg,
                              g_keycfg_work.f.pl[obj->slot].btn[4] + 30);
        obj_part_change_model(obj->part[5], &g_res_key_cfg,
                              g_keycfg_work.f.pl[obj->slot].btn[5] + 30);
    } else {
        obj_part_change_model(obj->part[0], &g_res_key_cfg,
                              g_keycfg_work.f.pl[obj->slot].btn[0] + 30);
        obj_part_change_model(obj->part[1], &g_res_key_cfg,
                              g_keycfg_work.f.pl[obj->slot].btn[1] + 30);
        obj_part_change_model(obj->part[2], &g_res_key_cfg,
                              g_keycfg_work.f.pl[obj->slot].btn[6] + 30);
        obj_part_change_model(obj->part[3], &g_res_key_cfg,
                              g_keycfg_work.f.pl[obj->slot].btn[2] + 30);
        obj_part_change_model(obj->part[4], &g_res_key_cfg,
                              g_keycfg_work.f.pl[obj->slot].btn[3] + 30);
        obj_part_change_model(obj->part[5], &g_res_key_cfg,
                              g_keycfg_work.f.pl[obj->slot].btn[7] + 30);
    }
    if (g_keycfg_work.f.pl[obj->slot].state == 0) {
        obj->alpha = 0.5f;
    }
    if (g_keycfg_work.f.pl[obj->slot].state == 1) {
        obj->alpha = 1.0f;
    }
    if (keycfg_obj_in_mask(obj)) {
        obj_destroy(obj);
    }
}

/* Spawns the six action labels of a player column */
void keycfg_spawn_action_labels(char player, short mask)
{
    int i;
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 6, 0)) != 0) {
        obj->update = keycfg_tick_action_labels;
        obj->active = 1;
        obj->slot = player;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT | DRAW_ALPHA;
        obj->prio = 0;
        obj->pos.x = obj->pos.y = obj->pos.z = 0.0f;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->count_c = mask;
        obj->alpha = 1.0f;
        for (i = 0; i < 6; i++) {
            obj_part_set_model(obj->part[i], &g_res_key_cfg, 30);
            obj->part[i]->active = 1;
            obj->part[i]->timer = 0;
            obj->part[i]->flags = DRAW_POS_ROT;
            obj->part[i]->pos.x = k_keycfg_spawn_action_labels_pos[i * 2];
            obj->part[i]->pos.y = k_keycfg_spawn_action_labels_pos[i * 2 + 1];
            obj->part[i]->pos.z = 0.0f;
            if (player == 1) {
                obj->part[i]->pos.x += 320.0f;
            }
        }
    }
}

/* Places the cursor on the selected button row */
void keycfg_tick_cursor(GameObject *obj)
{
    char row = g_keycfg_work.f.pl[obj->slot].cur;

    obj->pos.x = k_keycfg_spawn_action_labels_pos[row * 2];
    obj->pos.y = k_keycfg_spawn_action_labels_pos[row * 2 + 1];
    if (g_keycfg_work.f.pl[obj->slot].state == 0) {
        obj->alpha = 0.5f;
    }
    if (g_keycfg_work.f.pl[obj->slot].state == 1) {
        obj->alpha = 1.0f;
    }
    if (keycfg_obj_in_mask(obj)) {
        obj_destroy(obj);
    }
}

/* Spawns the row cursor of a player column */
void keycfg_spawn_cursor(char player, short mask)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->update = keycfg_tick_cursor;
        obj->active = 1;
        obj->slot = player;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT | DRAW_ALPHA;
        obj->prio = 0;
        obj->pos.x = obj->pos.y = obj->pos.z = 0.0f;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->count_c = mask;
        obj->alpha = 1.0f;
        obj_part_set_model(obj->part[0], &g_res_key_cfg, 29);
        obj->part[0]->active = 1;
        obj->part[0]->timer = 0;
        obj->part[0]->flags = DRAW_POS_ROT;
        if (player == 1) {
            obj->part[0]->pos.x += 320.0f;
        }
    }
}

/* Dims the controller type panel while its player is inactive */
void keycfg_tick_type_panel(GameObject *obj)
{
    if (g_keycfg_work.f.pl[obj->slot].state == 0) {
        obj->alpha = 0.5f;
    }
    if (g_keycfg_work.f.pl[obj->slot].state == 1) {
        obj->alpha = 1.0f;
    }
    if (keycfg_obj_in_mask(obj)) {
        obj_destroy(obj);
    }
}

/* Spawns the controller type panel of a player column */
void keycfg_spawn_type_panel(char player, short mask)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->update = keycfg_tick_type_panel;
        obj->active = 1;
        obj->slot = player;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT | DRAW_ALPHA;
        obj->prio = 0;
        obj->pos.x = obj->pos.y = obj->pos.z = 0.0f;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->count_c = mask;
        obj->alpha = 1.0f;
        obj->pos.x = player == 0 ? -160.0f : 160.0f;
        obj_part_set_model(obj->part[0], &g_res_key_cfg, g_keycfg_work.f.pl[player].type + 27);
        obj->part[0]->active = 1;
        obj->part[0]->timer = 0;
        obj->part[0]->flags = DRAW_POS_ROT;
    }
}

void keycfg_run_objects_in_mask(short mask)
{
    g_keycfg_work.f.mask = mask;
    obj_tick_class(OBJ_CLASS_FX);
    g_keycfg_work.f.mask = 0;
}

char keycfg_obj_in_mask(GameObject *obj)
{
    if (obj->count_c & g_keycfg_work.f.mask) {
        return 1;
    }
    return 0;
}
