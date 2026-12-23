/* @unit 0c017a24-0c0195f0 -extra=a=400 */
/* Key configuration screen: 3D controller models, cursors and button labels
   for both players. */
#define OWN_g_game_work
#define OWN_g_pad_state
#include "game/globals.h"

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

void keycfg_menu_main(void)
{
    int i;

    switch (g_keycfg_work.a.mode) {
    case 0:
        g_keycfg_work.a.mode++;
        g_keycfg_work.a.row[0] = 0;
        g_keycfg_work.a.step[4] = 0;
        g_keycfg_work.a.step[5] = 0;
        g_keycfg_work.a.step[6] = 0;
        g_keycfg_work.a.step[7] = 0;
        keycfg_load_settings_to_screen();
    case 1:
        if ((g_pad_state[0].trig & 16) || (g_pad_state[1].trig & 16)) {
            snd_play_side_se(0, 75);
            g_keycfg_work.a.row[0]--;
            if (!vib_is_any_active()) {
                if (g_keycfg_work.a.row[0] == 5) {
                    g_keycfg_work.a.row[0]--;
                }
            }
        }
        if ((g_pad_state[0].trig & 32) || (g_pad_state[1].trig & 32)) {
            snd_play_side_se(0, 75);
            g_keycfg_work.a.row[0]++;
            if (!vib_is_any_active()) {
                if (g_keycfg_work.a.row[0] == 5) {
                    g_keycfg_work.a.row[0]++;
                }
            }
        }
        if (0U) {
            vib_is_any_active();
        }
        if (g_keycfg_work.a.row[0] < 0) {
            g_keycfg_work.a.row[0] = 7;
        }
        if (g_keycfg_work.a.row[0] > 7) {
            g_keycfg_work.a.row[0] = 0;
        }
        switch (g_keycfg_work.a.row[0]) {
        case 0:
            if ((g_pad_state[0].trig & 64) || (g_pad_state[1].trig & 64)) {
                g_keycfg_work.a.row[1]--;
                snd_play_side_se(0, 76);
            }
            if ((g_pad_state[0].trig & 128) || (g_pad_state[1].trig & 128)) {
                g_keycfg_work.a.row[1]++;
                snd_play_side_se(0, 76);
            }
            if (g_keycfg_work.a.row[1] < 0) {
                g_keycfg_work.a.row[1] = 7;
            }
            if (g_keycfg_work.a.row[1] > 7) {
                g_keycfg_work.a.row[1] = 0;
            }
            break;
        case 1:
            if ((g_pad_state[0].trig & 64) || (g_pad_state[1].trig & 64)) {
                g_keycfg_work.a.row[2]--;
                snd_play_side_se(0, 76);
            }
            if ((g_pad_state[0].trig & 128) || (g_pad_state[1].trig & 128)) {
                g_keycfg_work.a.row[2]++;
                snd_play_side_se(0, 76);
            }
            if (g_keycfg_work.a.row[2] < 0) {
                g_keycfg_work.a.row[2] = 4;
            }
            if (g_keycfg_work.a.row[2] > 4) {
                g_keycfg_work.a.row[2] = 0;
            }
            break;
        case 2:
            if ((g_pad_state[0].trig & 64) || (g_pad_state[1].trig & 64)) {
                g_keycfg_work.a.opt[0]--;
                snd_play_side_se(0, 76);
            }
            if ((g_pad_state[0].trig & 128) || (g_pad_state[1].trig & 128)) {
                g_keycfg_work.a.opt[0]++;
                snd_play_side_se(0, 76);
            }
            if (g_keycfg_work.a.opt[0] < 0) {
                g_keycfg_work.a.opt[0] = 3;
            }
            if (g_keycfg_work.a.opt[0] > 3) {
                g_keycfg_work.a.opt[0] = 0;
            }
            break;
        case 3:
            if ((g_pad_state[0].trig & 64) || (g_pad_state[1].trig & 64)) {
                g_keycfg_work.a.opt[1]--;
                snd_play_side_se(0, 76);
            }
            if ((g_pad_state[0].trig & 128) || (g_pad_state[1].trig & 128)) {
                g_keycfg_work.a.opt[1]++;
                snd_play_side_se(0, 76);
            }
            if (g_keycfg_work.a.opt[1] < 0) {
                g_keycfg_work.a.opt[1] = 3;
            }
            if (g_keycfg_work.a.opt[1] > 3) {
                g_keycfg_work.a.opt[1] = 0;
            }
            break;
        case 4:
            if ((g_pad_state[0].trig & 64) || (g_pad_state[1].trig & 64)) {
                g_keycfg_work.a.opt[2]--;
                snd_play_side_se(0, 76);
            }
            if ((g_pad_state[0].trig & 128) || (g_pad_state[1].trig & 128)) {
                g_keycfg_work.a.opt[2]++;
                snd_play_side_se(0, 76);
            }
            if (g_keycfg_work.a.opt[2] < 0) {
                g_keycfg_work.a.opt[2] = 1;
            }
            if (g_keycfg_work.a.opt[2] > 1) {
                g_keycfg_work.a.opt[2] = 0;
            }
            break;
        case 5:
            if (vib_is_any_active()) {
                if ((g_pad_state[0].trig & 64) || (g_pad_state[1].trig & 64)) {
                    g_keycfg_work.a.opt[3]--;
                    snd_play_side_se(0, 76);
                }
                if ((g_pad_state[0].trig & 128) || (g_pad_state[1].trig & 128)) {
                    g_keycfg_work.a.opt[3]++;
                    snd_play_side_se(0, 76);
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
        case 6:
            if ((g_pad_state[0].trig & 4) || (g_pad_state[1].trig & 4)) {
                snd_play_side_se(0, 77);
                g_keycfg_work.a.mode++;
                g_keycfg_work.a.step[0] = (g_keycfg_work.a.mode, 0);
            }
            break;
        case 7:
            if ((g_pad_state[0].trig & 4) || (g_pad_state[1].trig & 4)) {
                snd_play_side_se(0, 77);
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
        if ((g_pad_state[0].trig & 8) || (g_pad_state[1].trig & 8)) {
            snd_play_side_se(0, 77);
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
                    case 0:
                        g_keycfg_work.f.pl[i].state = 0;
                        g_keycfg_work.f.pl[i].type = 0;
                        g_keycfg_work.f.pl[i].lost = 1;
                        keycfg_spawn_pad_model_type_a(i, i + 1);
                        break;
                    case 1:
                        g_keycfg_work.f.pl[i].state = 1;
                        g_keycfg_work.f.pl[i].type = 0;
                        keycfg_spawn_pad_model_type_a(i, i + 1);
                        break;
                    case 2:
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
                } else if (g_pad_state[i].trig & 2) {
                    g_keycfg_work.f.pl[i].state = 1;
                    snd_play_side_se(0, 78);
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

void keycfg_step_cursor_row(char n)
{
    g_keycfg_work.f.pl[n].prev = g_keycfg_work.f.pl[n].cur;
    if (g_pad_state[g_keycfg_work.f.pl[n].b1].trig & 0x10) {
        g_keycfg_work.f.pl[n].cur--;
        snd_play_side_se(0, 75);
    }
    if (g_pad_state[g_keycfg_work.f.pl[n].b1].trig & 0x20) {
        g_keycfg_work.f.pl[n].cur++;
        snd_play_side_se(0, 75);
    }
    if (g_keycfg_work.f.pl[n].cur < 0) {
        g_keycfg_work.f.pl[n].cur = 7;
    }
    if (g_keycfg_work.f.pl[n].cur > 7) {
        g_keycfg_work.f.pl[n].cur = 0;
    }
    switch (g_keycfg_work.f.pl[n].cur) {
    case 0:
        keycfg_edit_button_value(n, 0);
        break;
    case 1:
        keycfg_edit_button_value(n, 1);
        break;
    case 2:
        if (!g_keycfg_work.f.pl[n].type) {
            keycfg_edit_button_value(n, 2);
        } else {
            keycfg_edit_button_value(n, 6);
        }
        return;
    case 3:
        if (!g_keycfg_work.f.pl[n].type) {
            keycfg_edit_button_value(n, 3);
        } else {
            keycfg_edit_button_value(n, 2);
        }
        return;
    case 4:
        if (!g_keycfg_work.f.pl[n].type) {
            keycfg_edit_button_value(n, 4);
        } else {
            keycfg_edit_button_value(n, 3);
        }
        return;
    case 5:
        if (!g_keycfg_work.f.pl[n].type) {
            keycfg_edit_button_value(n, 5);
        } else {
            keycfg_edit_button_value(n, 7);
        }
        break;
    case 6:
        if (g_pad_state[n].trig & 4) {
            snd_play_side_se(0, 77);
            keycfg_reset_player_keys(n);
        }
        break;
    default:
        if (g_pad_state[n].trig & 4) {
            snd_play_side_se(0, 77);
            g_keycfg_work.f.pl[n].state = 0;
        }
        break;
    }
}

void keycfg_edit_button_value(char n, char row)
{
    if (g_keycfg_pad_press[g_keycfg_work.f.pl[n].b1].press & 0x40) {
        g_keycfg_work.f.pl[n].btn[row]--;
        snd_play_side_se(0, 76);
    }
    if (g_keycfg_pad_press[g_keycfg_work.f.pl[n].b1].press & 0x80) {
        g_keycfg_work.f.pl[n].btn[row]++;
        snd_play_side_se(0, 76);
    }
    if (g_keycfg_work.f.pl[n].btn[row] < 0) {
        g_keycfg_work.f.pl[n].btn[row] = 8;
    }
    if (g_keycfg_work.f.pl[n].btn[row] > 8) {
        g_keycfg_work.f.pl[n].btn[row] = 0;
    }
}

void keycfg_queue_table_sprite(char n)
{
    UiSprite spr;

    *(Vec2 *)&spr.x = k_keycfg_sprites[n].pos;
    *(Vec2 *)&spr.y = *(Vec2 *)&k_keycfg_sprites[n].pos.y;
    spr.z = 7.0f;
    spr.rot = 0;
    spr.alpha = 1.0f;
    spr.layer = 5;
    spr.scale_x = 1.0f;
    spr.scale_y = 1.0f;
    ui_sprite_queue_add(&spr, &g_res_option, 0, k_keycfg_sprites[n].tex, 0, 0);
}

void keycfg_queue_table_sprite_scaled(char n, float scale, float alpha)
{
    UiSprite spr;

    *(Vec2 *)&spr.x = k_keycfg_sprites[n].pos;
    *(Vec2 *)&spr.y = *(Vec2 *)&k_keycfg_sprites[n].pos.y;
    spr.z = 7.0f;
    spr.rot = 0;
    spr.alpha = alpha;
    spr.layer = 5;
    spr.scale_x = scale;
    spr.scale_y = 1.0f;
    ui_sprite_queue_add(&spr, &g_res_option, 0, k_keycfg_sprites[n].tex, 0, 0);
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
    int p, i;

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
    for (p = 0; p < 2; p++) {
        for (i = 0; i < 8; i++) {
            if (g_keycfg_work.f.saved_btn[p][i] != g_keycfg_work.f.pl[p].btn[i]) {
                return 1;
            }
        }
    }
    return 0;
}

void keycfg_tick_destroy_if_masked(GameObject *o)
{
    if (keycfg_obj_in_mask(o)) {
        obj_destroy(o);
    }
}

void keycfg_spawn_background(short mask)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->update = keycfg_tick_destroy_if_masked;
        o->active = 1;
        o->slot = 2;
        o->visible = 1;
        o->flags = 15;
        o->prio = 0;
        o->pos.x = o->pos.y = o->pos.z = 0.0f;
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->count_c = mask;
        o->part[0]->active = 1;
        o->part[0]->f01 = 0;
        o->part[0]->flags = 15;
        obj_part_set_model(o->part[0], &g_res_key_cfg, 26);
    }
}

void keycfg_tick_pad_model_type_a(GameObject *o)
{
    int i;
    char n, m;
    char p = o->slot;

    if (g_keycfg_work.f.pl[p].cur != g_keycfg_work.f.pl[p].prev) {
        obj_part_change_model(o->part[n], &g_res_key_cfg,
                     k_keycfg_pad_models_a[(n = g_keycfg_work.f.pl[p].prev) * 2]);
        o->part[g_keycfg_work.f.pl[p].prev]->color.a = 1.0f;
        o->state = 0;
        o->sub = 0;
    }
    switch (o->state) {
    case 0:
        if (g_keycfg_work.f.pl[p].cur >= 6) {
            o->state = -1;
            o->part[g_keycfg_work.f.pl[p].cur]->color.a = 1.0f;
            break;
        } else {
            o->part[g_keycfg_work.f.pl[p].cur]->color.a = 0.0f;
            o->timer = 0;
            o->state++;
        }
    case 1:
        o->part[g_keycfg_work.f.pl[p].cur]->color.a = k_keycfg_tick_pad_model_type_a_color[o->timer];
        o->timer++;
        o->timer &= 15;
        if (o->timer == 0) {
            o->state++;
        }
        break;
    case 2:
        o->f0f = 1 - o->f0f;
        obj_part_change_model(o->part[m], &g_res_key_cfg,
                     k_keycfg_pad_models_a[(m = g_keycfg_work.f.pl[p].cur) * 2 + o->f0f]);
        o->state = 0;
        break;
    }
    g_keycfg_work.f.pl[p].turning = 0;
    switch (g_keycfg_work.f.pl[p].cur) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 6:
    case 7:
        switch (o->sub) {
        case 0:
            if (o->rot.y == 0) {
                o->sub = -1;
            } else if (o->rot.y < 0) {
                o->sub = 1;
            } else {
                o->sub = 2;
            }
            break;
        case 1:
            g_keycfg_work.f.pl[p].turning = 1;
            o->rot.y += 0x400;
            if (o->rot.y >= 0) {
                o->sub = -1;
            }
            break;
        case 2:
            g_keycfg_work.f.pl[p].turning = 1;
            o->rot.y -= 0x400;
            if (o->rot.y <= 0) {
                o->sub = -1;
            }
            break;
        default:
            o->rot.y = 0;
            break;
        }
        break;
    case 4:
        switch (o->sub) {
        case 0:
            o->sub++;
        case 1:
            g_keycfg_work.f.pl[p].turning = 1;
            o->rot.y += 0x400;
            if (o->rot.y >= 0x3800) {
                o->rot.y = 0x3800;
                o->sub++;
            }
            break;
        }
        break;
    case 5:
        switch (o->sub) {
        case 0:
            o->sub++;
        case 1:
            g_keycfg_work.f.pl[p].turning = 1;
            o->rot.y -= 0x400;
            if (o->rot.y <= -0x3800) {
                o->rot.y = -0x3800;
                o->sub++;
            }
            break;
        }
    }
    if (g_keycfg_work.f.pl[p].state == 0) {
        for (i = 0; i < 7; i++) {
            o->part[i]->color.a = 0.5f;
        }
    }
    if (g_keycfg_work.f.pl[p].state - o->f0e == 1) {
        for (i = 0; i < 7; i++) {
            o->part[i]->color.a = 1.0f;
        }
    }
    o->f0e = g_keycfg_work.f.pl[p].state;
    if (keycfg_obj_in_mask(o)) {
        obj_destroy(o);
    }
}

void keycfg_spawn_pad_model_type_a(char player, short mask)
{
    int i;
    GameObject *o;

    if ((o = obj_create(5, 1, 8, 0)) != 0) {
        o->update = keycfg_tick_pad_model_type_a;
        o->active = 1;
        o->slot = player;
        o->visible = 1;
        o->flags = 15;
        o->prio = 0;
        o->pos.x = o->pos.y = o->pos.z = 0.0f;
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->alpha = 1.0f;
        o->count_c = mask;
        o->pos.x = player == 0 ? -160.0f : 160.0f;
        for (i = 0; i < 8; i++) {
            o->part[i]->active = 1;
            o->part[i]->f01 = 0;
            o->part[i]->flags = 0x40F;
            o->part[i]->color.a = 1.0f;
        }
        obj_part_set_model(o->part[0], &g_res_key_cfg, 1);
        obj_part_set_model(o->part[1], &g_res_key_cfg, 2);
        obj_part_set_model(o->part[2], &g_res_key_cfg, 3);
        obj_part_set_model(o->part[3], &g_res_key_cfg, 4);
        obj_part_set_model(o->part[4], &g_res_key_cfg, 5);
        obj_part_set_model(o->part[5], &g_res_key_cfg, 6);
        obj_part_set_model(o->part[6], &g_res_key_cfg, 0);
        obj_part_set_model(o->part[7], &g_res_key_cfg, 0);
        o->part[7]->active = (o->active, 0);
    }
}

void keycfg_tick_pad_model_type_b(GameObject *o)
{
    int i;
    char n, m;
    char p = o->slot;

    if (g_keycfg_work.f.pl[p].cur != g_keycfg_work.f.pl[p].prev) {
        obj_part_change_model(o->part[n], &g_res_key_cfg,
                     k_keycfg_pad_models_b[(n = g_keycfg_work.f.pl[p].prev) * 2]);
        o->part[g_keycfg_work.f.pl[p].prev]->color.a = 1.0f;
        o->state = 0;
    }
    switch (o->state) {
    case 0:
        if (g_keycfg_work.f.pl[p].cur >= 6) {
            o->state = -1;
            o->part[g_keycfg_work.f.pl[p].cur]->color.a = 1.0f;
            break;
        } else {
            o->part[g_keycfg_work.f.pl[p].cur]->color.a = 0.0f;
            o->timer = 0;
            o->state++;
        }
    case 1:
        o->part[g_keycfg_work.f.pl[p].cur]->color.a = k_keycfg_tick_pad_model_type_a_color[o->timer];
        o->timer++;
        o->timer &= 15;
        if (o->timer == 0) {
            o->state++;
        }
        break;
    case 2:
        o->f0f = 1 - o->f0f;
        obj_part_change_model(o->part[m], &g_res_key_cfg,
                     k_keycfg_pad_models_b[(m = g_keycfg_work.f.pl[p].cur) * 2 + o->f0f]);
        o->state = 0;
        break;
    }
    if (0U) {
        o = 0;
    }
    if (g_keycfg_work.f.pl[p].state == 0) {
        for (i = 0; i < 7; i++) {
            o->part[i]->color.a = 0.5f;
        }
    }
    if (g_keycfg_work.f.pl[p].state - o->f0e == 1) {
        for (i = 0; i < 7; i++) {
            o->part[i]->color.a = 1.0f;
        }
    }
    o->f0e = g_keycfg_work.f.pl[p].state;
    if (keycfg_obj_in_mask(o)) {
        obj_destroy(o);
    }
}

void keycfg_spawn_pad_model_type_b(char player, short mask)
{
    int i;
    GameObject *o;

    if ((o = obj_create(5, 1, 8, 0)) != 0) {
        o->update = keycfg_tick_pad_model_type_b;
        o->active = 1;
        o->slot = player;
        o->visible = 1;
        o->flags = 15;
        o->prio = 0;
        o->pos.x = o->pos.y = o->pos.z = 0.0f;
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->alpha = 1.0f;
        o->count_c = mask;
        o->pos.x = player == 0 ? -160.0f : 160.0f;
        for (i = 0; i < 8; i++) {
            o->part[i]->active = 1;
            o->part[i]->f01 = 0;
            o->part[i]->flags = 0x40F;
            o->part[i]->color.a = 1.0f;
        }
        obj_part_set_model(o->part[0], &g_res_key_cfg, 14);
        obj_part_set_model(o->part[1], &g_res_key_cfg, 15);
        obj_part_set_model(o->part[2], &g_res_key_cfg, 16);
        obj_part_set_model(o->part[3], &g_res_key_cfg, 17);
        obj_part_set_model(o->part[4], &g_res_key_cfg, 18);
        obj_part_set_model(o->part[5], &g_res_key_cfg, 19);
        obj_part_set_model(o->part[6], &g_res_key_cfg, 13);
        obj_part_set_model(o->part[7], &g_res_key_cfg, 13);
        o->part[7]->active = 0;
    }
}

void keycfg_tick_action_labels(GameObject *o)
{
    if (g_keycfg_work.f.pl[o->slot].type == 0) {
        obj_part_change_model(o->part[0], &g_res_key_cfg, g_keycfg_work.f.pl[o->slot].btn[0] + 30);
        obj_part_change_model(o->part[1], &g_res_key_cfg, g_keycfg_work.f.pl[o->slot].btn[1] + 30);
        obj_part_change_model(o->part[2], &g_res_key_cfg, g_keycfg_work.f.pl[o->slot].btn[2] + 30);
        obj_part_change_model(o->part[3], &g_res_key_cfg, g_keycfg_work.f.pl[o->slot].btn[3] + 30);
        obj_part_change_model(o->part[4], &g_res_key_cfg, g_keycfg_work.f.pl[o->slot].btn[4] + 30);
        obj_part_change_model(o->part[5], &g_res_key_cfg, g_keycfg_work.f.pl[o->slot].btn[5] + 30);
    } else {
        obj_part_change_model(o->part[0], &g_res_key_cfg, g_keycfg_work.f.pl[o->slot].btn[0] + 30);
        obj_part_change_model(o->part[1], &g_res_key_cfg, g_keycfg_work.f.pl[o->slot].btn[1] + 30);
        obj_part_change_model(o->part[2], &g_res_key_cfg, g_keycfg_work.f.pl[o->slot].btn[6] + 30);
        obj_part_change_model(o->part[3], &g_res_key_cfg, g_keycfg_work.f.pl[o->slot].btn[2] + 30);
        obj_part_change_model(o->part[4], &g_res_key_cfg, g_keycfg_work.f.pl[o->slot].btn[3] + 30);
        obj_part_change_model(o->part[5], &g_res_key_cfg, g_keycfg_work.f.pl[o->slot].btn[7] + 30);
    }
    if (g_keycfg_work.f.pl[o->slot].state == 0) {
        o->alpha = 0.5f;
    }
    if (g_keycfg_work.f.pl[o->slot].state == 1) {
        o->alpha = 1.0f;
    }
    if (keycfg_obj_in_mask(o)) {
        obj_destroy(o);
    }
}

void keycfg_spawn_action_labels(char player, short mask)
{
    int i;
    GameObject *o;

    if ((o = obj_create(5, 1, 6, 0)) != 0) {
        o->update = keycfg_tick_action_labels;
        o->active = 1;
        o->slot = player;
        o->visible = 1;
        o->flags = 0x40F;
        o->prio = 0;
        o->pos.x = o->pos.y = o->pos.z = 0.0f;
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->count_c = mask;
        o->alpha = 1.0f;
        for (i = 0; i < 6; i++) {
            obj_part_set_model(o->part[i], &g_res_key_cfg, 30);
            o->part[i]->active = 1;
            o->part[i]->f01 = 0;
            o->part[i]->flags = 15;
            o->part[i]->pos.x = k_keycfg_spawn_action_labels_pos[i * 2];
            o->part[i]->pos.y = k_keycfg_spawn_action_labels_pos[i * 2 + 1];
            o->part[i]->pos.z = 0.0f;
            if (player == 1) {
                o->part[i]->pos.x += 320.0f;
            }
        }
    }
}

void keycfg_tick_cursor(GameObject *o)
{
    char n = g_keycfg_work.f.pl[o->slot].cur;

    o->pos.x = k_keycfg_spawn_action_labels_pos[n * 2];
    o->pos.y = k_keycfg_spawn_action_labels_pos[n * 2 + 1];
    if (g_keycfg_work.f.pl[o->slot].state == 0) {
        o->alpha = 0.5f;
    }
    if (g_keycfg_work.f.pl[o->slot].state == 1) {
        o->alpha = 1.0f;
    }
    if (keycfg_obj_in_mask(o)) {
        obj_destroy(o);
    }
}

void keycfg_spawn_cursor(char player, short mask)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->update = keycfg_tick_cursor;
        o->active = 1;
        o->slot = player;
        o->visible = 1;
        o->flags = 0x40F;
        o->prio = 0;
        o->pos.x = o->pos.y = o->pos.z = 0.0f;
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->count_c = mask;
        o->alpha = 1.0f;
        obj_part_set_model(o->part[0], &g_res_key_cfg, 29);
        o->part[0]->active = 1;
        o->part[0]->f01 = 0;
        o->part[0]->flags = 15;
        if (player == 1) {
            o->part[0]->pos.x += 320.0f;
        }
    }
}

void keycfg_tick_type_panel(GameObject *o)
{
    if (g_keycfg_work.f.pl[o->slot].state == 0) {
        o->alpha = 0.5f;
    }
    if (g_keycfg_work.f.pl[o->slot].state == 1) {
        o->alpha = 1.0f;
    }
    if (keycfg_obj_in_mask(o)) {
        obj_destroy(o);
    }
}

void keycfg_spawn_type_panel(char player, short mask)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->update = keycfg_tick_type_panel;
        o->active = 1;
        o->slot = player;
        o->visible = 1;
        o->flags = 0x40F;
        o->prio = 0;
        o->pos.x = o->pos.y = o->pos.z = 0.0f;
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->count_c = mask;
        o->alpha = 1.0f;
        o->pos.x = player == 0 ? -160.0f : 160.0f;
        obj_part_set_model(o->part[0], &g_res_key_cfg, g_keycfg_work.f.pl[player].type + 27);
        o->part[0]->active = 1;
        o->part[0]->f01 = 0;
        o->part[0]->flags = 15;
    }
}

void keycfg_run_objects_in_mask(short mask)
{
    g_keycfg_work.f.mask = mask;
    obj_tick_class(5);
    g_keycfg_work.f.mask = 0;
}

char keycfg_obj_in_mask(GameObject *o)
{
    if (o->count_c & g_keycfg_work.f.mask) {
        return 1;
    }
    return 0;
}
