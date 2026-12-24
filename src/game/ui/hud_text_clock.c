/* @unit 0c02d9e0-0c02f328 -macsave=1 -extra=a=400 */
/* HUD: text strings, the round clock, and the panels of the stones and the power meter */

#define OWN_g_game_state
#define OWN_g_game_work
#define OWN_g_player_win_records
#define OWN_g_players
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    char p00[4];
    signed char rolling;
    char p05[3];
    signed char timer;
    signed char last;
    char p0a[2];
    float roll;
} HudClockView;

typedef struct {
    signed char mode;
    signed char side;
    signed char step;
    signed char step2;
    int angle;
    float alpha;
    signed char timer;
    char p0d;
    signed char blink;
    signed char fade;
} HudStoneFxView;

typedef struct {
    char p00;
    signed char side;
    signed char show_plate;
    signed char show_stones;
    signed char state;
    signed char step;
    short f06;
    float x;
    float y;
    float stones_x;
    float spread;
    float power_x;
    signed char timer;
    signed char plate_kind;
    signed char show_power;
    char p1f;
    short glint_timer[3];
    signed char glint_frame[3];
    char p29[3];
    HudStoneFxView fx;
} HudPanelView;

typedef struct {
    signed char active;
    signed char visible;
    signed char side;
    signed char wins;
    signed char wins_shown;
    signed char step;
    signed char icon;
    signed char busy;
    float x;
    float y;
    float dx;
    float dy;
    int rot;
    float scale;
    short timer;
    char p22[2];
} HudWinsView;

typedef struct {
    signed char f00[4];
    float top;
    float bottom;
    float side_x[2];
    float alpha[2];
    HudClockView clock;
    char p2c[0x5c - 0x2c];
    HudPanelView panel[2];
    char pd4[0x434 - 0xd4];
    HudWinsView wins[2];
} HudStateView;

typedef struct {
    char p000[56];
    signed char round_time;
    char p039[0x148 - 0x39];
    int paused;
} GameWorkView;

typedef struct {
    char p00[33];
    signed char time[2];
} GameStateView;

typedef struct {
    char p00[79];
    signed char wins;
    signed char kind[40];
} WinRecordView;

typedef struct {
    int frame[2];
    float dx;
    float dy;
    float z;
} PlateFrames;

typedef struct {
    int m[3];
} ResModelView;

typedef struct {
    char p00[4];
    signed char chara;
    char p05[5];
    signed char step;
    char p0b[0x71ba - 11];
    signed char state_id;
    char p71bb[0x71f3 - 0x71bb];
    signed char active_form;
    short power_time;
    char p71f6[0x7230 - 0x71f6];
    signed char stones;
    signed char stone_bits;
    char p7232[0x72d0 - 0x7232];
} FighterView;

extern HudStateView g_hud_state;
extern GameWorkView g_game_work;
extern GameStateView g_game_state;
extern FighterView g_players[2];
typedef struct {
    char p00[5];
    signed char unlock5;
    char p06[15];
    signed char option1;
    char p16[10];
} SaveOptionsView;
extern SaveOptionsView g_save_options;
extern PlateFrames k_hud_plate_frames[4];
extern WinRecordView g_player_win_records[2];
extern ResModelView g_res_cockpit_faces[11];
extern float math_sin_angle16(int angle);

extern void ui_sprite_queue_add(UiSprite *s, void *model, int tex, int frame, char flip, char c6);
extern void fx_spawn_hud_popup_marker(signed char);

void ui_draw_sprite_string(signed char *text, signed char mode, float x, float y, float scale_x,
                           float scale_y, float z);

void ui_draw_text_stub(signed char *text, signed char mode, float x, float y, float scale_x,
                       float scale_y)
{
    ui_draw_sprite_string(text, mode, x, y, scale_x, scale_y, 7.0f);
}

/* Draws a string as sprites, one per character. The mode picks the character set: 0 the full ASCII
   font, 1 the letters and digits with both cases, 2 the wider set, and 3 or 4 the HUD digits.
   Spaces and characters the set does not have leave a gap. */
void ui_draw_sprite_string(signed char *text, signed char mode, float x, float y, float scale_x,
                           float scale_y, float z)
{
    UiSprite sprite;
    signed char glyph;
    int i;
    int j;
    signed char *letter;

    /* never runs: steers SHC's register and scheduling choices (README.md) */
    if (0U) {
        sprite.x = (float)i * 32.0f;
        sprite.x = (float)i * 16.0f;
        if (glyph >= 'A')
            glyph = 0;
        if (glyph >= '0')
            glyph = 0;
        if (glyph >= '0')
            glyph = 0;
    }
    sprite.y = y;
    sprite.z = z;
    sprite.alpha = 1.0f;
    sprite.rot = 0;
    sprite.layer = 5;
    sprite.scale_x = scale_x;
    sprite.scale_y = scale_y;
    switch (i = 0, mode) {
    case 0:
        while ((glyph = text[i]) != 0) {
            if (glyph == ' ' || glyph == -1) {
                goto next0;
            }
            j = 0;
            do {
                if (glyph == k_hud_wide_chars[j]) {
                    glyph = j;
                    glyph += 124;
                    break;
                }
                j++;
            } while (j < 4U);
            if (glyph <= 127) {
                sprite.x = 16.0f * ((float)i * scale_x) + x;
                ui_sprite_queue_add(&sprite, &g_res_font_model, 0, glyph - 32, 0, 0);
            }
        next0:
            i++;
        }
        break;
    case 1:
        while ((glyph = text[i]) != 0) {
            if (glyph == ' ' || glyph == -1) {
                goto next1;
            }
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U) {
                i = 48;
                ui_sprite_queue_add(0, 0, 0, 0, 0, 0);
                ui_sprite_queue_add(0, 0, 0, 0, 0, 0);
            }
            if (glyph >= '0' && glyph <= '9') {
                glyph -= '0';
            } else if (glyph >= 'A' && glyph <= 'Z') {
                glyph -= 55;
            } else if (glyph >= 'a' && glyph <= 'z') {
                glyph -= 61;
            } else {
                glyph = 0;
                j = 0;
                letter = &text[i];
                while (j < 18U) {
                    if (*letter == k_hud_half_chars[j]) {
                        glyph = j;
                        glyph += 62;
                    }
                    j++;
                }
                if (glyph == 0) {
                    goto next1;
                }
            }
            sprite.x = 16.0f * ((float)i * scale_x) + x;
            ui_sprite_queue_add(&sprite, &g_res_font_model, 1, glyph, 0, 0);
        next1:
            i++;
        }
        break;
    case 2:
        while ((glyph = text[i]) != 0) {
            if (glyph == ' ' || glyph == -1) {
                goto next2;
            }
            if (glyph >= '0' && glyph <= '9') {
                glyph -= '0';
            } else if (glyph >= 'A' && glyph <= 'Z') {
                glyph -= 55;
            } else if (glyph >= 'a' && glyph <= 'z') {
                glyph -= 61;
            } else {
                glyph = 0;
                j = 0;
                letter = &text[i];
                while (j < 21U) {
                    if (*letter == k_hud_narrow_chars[j]) {
                        glyph = j;
                        glyph += 36;
                    }
                    j++;
                }
                if (glyph == 0) {
                    goto next2;
                }
            }
            sprite.x = 32.0f * ((float)i * scale_x) + x;
            ui_sprite_queue_add(&sprite, &g_res_font_model, 2, glyph, 0, 0);
        next2:
            i++;
        }
        break;
    case 3:
        break;
    case 4:
        while ((glyph = text[i]) != 0) {
            if (glyph >= '0' && glyph <= '9') {
                glyph -= '0';
                sprite.x = 32.0f * ((float)i * scale_x) + x;
                ui_sprite_queue_add(&sprite, &g_res_cockpit, 0, glyph, 0, 0);
            }
        next4:
            i++;
        }
        break;
    }
}

/* The round clock: two digits, the ones rolling over each second; "infinite" without a time
 * limit */
void ui_draw_round_clock(void)
{
    UiSprite sprite;
    int ones;
    HudClockView *k = &g_hud_state.clock;
    int tens;
    int digit;

    sprite.rot = 0;
    sprite.z = 8.0f;
    sprite.x = 320.0f;
    sprite.y = g_hud_state.top + 68.0f;
    sprite.layer = 13;
    sprite.alpha = 1.0f;
    if (g_game_work.round_time == 4) {
        sprite.x = 320.0f;
        sprite.y = g_hud_state.top + 41.0f;
        sprite.z = 8.09999942f;
        sprite.scale_x = 1.0f;
        sprite.scale_y = 1.0f;
        sprite.layer = 10;
        ui_sprite_queue_add(&sprite, &g_res_cockpit, 1, (sprite, 11), 0, 0);
    } else {
        if (g_game_state.time[1] > 20 && k->rolling != 0) {
            k->rolling = 0;
        }
        switch (k->rolling) {
        case 0:
            if (g_game_state.time[1] <= 20 && g_game_state.time[0] != 0) {
                k->rolling++;
                k->timer = 20;
                k->last = g_game_state.time[0];
            }
            ones = g_game_state.time[0] % 10;
            sprite.x -= 2.0f;
            sprite.scale_x = sprite.scale_y = 1.0f;
            ui_sprite_queue_add(&sprite, &g_res_cockpit, 1, ones, 0, 0);
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U) {
                ui_sprite_queue_add(0, 0, 0, 0, 0, 0);
                digit = g_game_state.time[0];
            }
            sprite.layer = 15;
            sprite.x += 4.0f;
            digit = g_game_state.time[0] / (k->last, 10);
            ui_sprite_queue_add(&sprite, &g_res_cockpit, 1, digit, 0, 0);
            break;
        default:
            if (k->timer) {
                if (g_game_work.paused == 0) {
                    k->timer--;
                }
                k->roll = (float)k->timer / 20.0f;
            }
            ones = g_game_state.time[0] % 10;
            sprite.scale_x = 1.0f;
            sprite.scale_y = k->roll;
            sprite.x -= 2.0f;
            ui_sprite_queue_add(&sprite, &g_res_cockpit, 1, ones, 0, 0);
            if (ones == 0) {
                ones = 9;
            } else {
                ones--;
            }
            sprite.y = -(k->roll * 48.0f) + g_hud_state.top + 68.0f;
            sprite.scale_y = -k->roll + 1.0f;
            ui_sprite_queue_add(&sprite, &g_res_cockpit, 1, ones, 0, 0);
            sprite.y = g_hud_state.top + 68.0f;
            sprite.x += 4.0f;
            sprite.layer = 15;
            if (ones == 9) {
                tens = g_game_state.time[0] / 10;
                sprite.scale_y = k->roll;
                ui_sprite_queue_add(&sprite, &g_res_cockpit, 1, tens, 0, 0);
                if (tens == 0) {
                    digit = 9;
                } else {
                    digit = tens - 1;
                }
                sprite.y = -(k->roll * 48.0f) + g_hud_state.top + 68.0f;
                sprite.scale_y = -k->roll + 1.0f;
            } else {
                digit = g_game_state.time[0] / 10;
                sprite.scale_y = 1.0f;
            }
            ui_sprite_queue_add(&sprite, &g_res_cockpit, 1, digit, 0, 0);
            break;
        }
    }
    sprite.x = 320.0f;
    sprite.y = g_hud_state.top + 41.0f;
    sprite.z = 8.09999942f;
    sprite.scale_x = 1.0f;
    sprite.scale_y = 1.0f;
    sprite.layer = 10;
    ui_sprite_queue_add(&sprite, &g_res_cockpit, 1, 10, 0, 0);
}

/* Slides a HUD panel in or out and reports when it is done */
int ui_hud_slide_panel(HudPanelView *panel, int dir, float min_x, float max_x)
{
    float speed;
    int done = 0;

    if (panel->side == 0) {
        speed = -10.0f;
    } else {
        speed = 10.0f;
    }
    if (dir == 1) {
        if (g_game_work.paused == 0) {
            panel->x += speed;
        }
        if (panel->x <= min_x || panel->x >= max_x) {
            done = 1;
        }
    } else {
        if (g_game_work.paused == 0) {
            panel->x -= speed;
        }
        if (panel->x >= min_x && panel->x <= max_x) {
            done = 1;
        }
    }
    if (done) {
        if (panel->side == 0) {
            panel->x = min_x;
        } else {
            panel->x = max_x;
        }
    }
    return done;
}

/* Resets the glint timers of the three HUD stones */
void ui_hud_reset_stone_glint(HudPanelView *panel)
{
    panel->glint_frame[0] = panel->glint_frame[1] = panel->glint_frame[2] = 0;
    panel->glint_timer[0] = 300;
    panel->glint_timer[1] = 308;
    panel->glint_timer[2] = 316;
}

/* Moves the HUD stones back together */
void ui_hud_close_stone_gap(HudPanelView *panel)
{
    float step;
    float old;

    if (!panel->spread) {
        return;
    }
    {
        if (panel->side == 0) {
            step = -1.0f;
        } else {
            step = 1.0f;
        }
        old = panel->spread;
        if (g_game_paused == 0) {
            panel->spread += step;
        }
        if (((int)panel->spread ^ (int)old) < 0) {
            panel->spread = 0.0f;
        }
    }
}

/* HUD panel state that shows the power stones */
void ui_hud_panel_state_stones(HudPanelView *panel)
{
    switch (panel->step) {
    case 0:
        panel->step++;
        panel->x = k_hud_stones_hidden_x[panel->side];
        panel->y = 416.0f;
        panel->stones_x = k_hud_stones_shown_x[panel->side];
        panel->spread = (float)(1 - panel->side * 2) * 44.0f;
        panel->show_stones = panel->show_plate = 1;
        panel->show_power = 0;
        ui_hud_reset_stone_glint(panel);
    case 1:
        if (g_players[panel->side].state_id == PL_STATE_POWER_CHANGE &&
            g_players[panel->side].step == 0) {
            panel->state++;
            panel->step = 0;
        }
        break;
    }
}

/* HUD panel state that swaps the stones for the power gauge */
void ui_hud_panel_state_to_power(HudPanelView *panel)
{
    int paused;
    HudStoneFxView *stone_fx = &panel->fx;

    switch (paused = g_game_paused, panel->step) {
    case 0:
        panel->step++;
        panel->timer = 1;
        stone_fx->mode = 1;
        *(short *)&stone_fx->step = 0;
        break;
    case 1:
        ui_hud_close_stone_gap(panel);
        if (g_game_paused != 0) {
            panel->timer++;
        }
        if (--panel->timer == 0) {
            fx_spawn_hud_popup_marker(panel->side);
            panel->step++;
        }
        break;
    case 2:
        ui_hud_close_stone_gap(panel);
        if (panel->show_plate != 0 && ui_hud_slide_panel(panel, 1, -200.0f, 808.0f)) {
            panel->show_plate = 0;
            panel->plate_kind = 1;
            panel->y = 416.0f;
        }
        if ((float)panel->show_plate + panel->spread == 0.0f) {
            panel->step++;
            panel->timer = 10;
        }
        break;
    case 3:
        if (paused != 0) {
            panel->timer++;
        }
        if (--panel->timer == 0) {
            panel->step++;
            panel->show_stones = 0;
            panel->timer = 20;
        }
        break;
    case 4:
        if (paused != 0) {
            panel->timer++;
        }
        if (--panel->timer == 0) {
            panel->step++;
            panel->show_plate = 1;
            panel->show_power = 1;
            panel->power_x = k_hud_power_shown_x[panel->side];
            stone_fx->mode = 2;
            *(short *)&stone_fx->step = 0;
        }
        break;
    case 5:
        if (ui_hud_slide_panel(panel, 0, 0.0f, 608.0f)) {
            panel->state = 3;
            panel->step = 0;
        }
        break;
    }
}

/* HUD panel state that waits for the end of the power form */
void ui_hud_panel_state_power(HudPanelView *panel)
{
    if (g_players[panel->side].active_form == 0) {
        panel->state++;
    }
}

/* HUD panel state that swaps the power gauge for the stones */
void ui_hud_panel_state_to_stones(HudPanelView *panel)
{
    HudStoneFxView *stone_fx = &panel->fx;

    switch (panel->step) {
    case 0:
        if (ui_hud_slide_panel(panel, 1, -200.0f, 808.0f)) {
            panel->step++;
            panel->timer = 20;
            panel->show_plate = 0;
            panel->show_power = 0;
            panel->plate_kind = 0;
            panel->y = 416.0f;
            panel->stones_x =
                panel->x + k_hud_stones_shown_x[panel->side] - k_hud_stones_hidden_x[panel->side];
            panel->spread = (float)(1 - panel->side * 2) * 44.0f;
        }
        panel->power_x =
            panel->x + k_hud_power_shown_x[panel->side] - k_hud_power_hidden_x[panel->side];
        break;
    case 1:
        if (g_game_paused != 0) {
            panel->timer++;
        }
        if (--panel->timer == 0) {
            panel->step++;
            panel->show_plate = 1;
            panel->show_stones = 1;
            stone_fx->mode = 0;
            *(short *)&stone_fx->step = 0;
        }
        break;
    case 2:
        if (ui_hud_slide_panel(panel, 0, 0.0f, 608.0f)) {
            panel->state = 1;
            panel->step = 0;
            panel->timer = 20;
        }
        panel->stones_x =
            panel->x + k_hud_stones_shown_x[panel->side] - k_hud_stones_hidden_x[panel->side];
        break;
    }
}

/* Runs the HUD panel state machine of one side */
void ui_hud_panel_update(HudPanelView *panel, signed char side)
{
    HudStoneFxView *stone_fx;

    switch (panel->state) {
    case 0:
        panel->state++;
        panel->step = 0;
        panel->f06 = 0;
        panel->side = side;
        panel->plate_kind = 0;
        ui_hud_reset_stone_glint(panel);
        stone_fx = &panel->fx;
        stone_fx->side = side;
        stone_fx->mode = 0;
        *(short *)&stone_fx->step = 0;
    case 1:
        ui_hud_panel_state_stones(panel);
        break;
    case 2:
        ui_hud_panel_state_to_power(panel);
        break;
    case 3:
        ui_hud_panel_state_power(panel);
        break;
    case 4:
        ui_hud_panel_state_to_stones(panel);
        break;
    }
}

/* The effect under a panel's stones: pulse, blink and fade at the power change, then the power
 * meter's mark */
void ui_update_stone_effects(HudPanelView *panel)
{
    UiSprite sprite;
    int i;
    HudStoneFxView *stone_fx = &panel->fx;

    if (g_players[stone_fx->side].chara == CHARA_VALGAS_BOSS) {
        return;
    }
    switch (stone_fx->mode) {
    case 0:
        switch (stone_fx->step) {
        case 0:
            if (g_players[panel->side].stones < 2) {
                break;
            }
            stone_fx->step++;
            stone_fx->timer = 1;
        case 1:
            if (g_players[panel->side].stones >= 2) {
                if (--stone_fx->timer == 0) {
                    stone_fx->step++;
                    stone_fx->alpha = 0.0f;
                    stone_fx->angle = 0;
                }
            } else {
                stone_fx->step = 0;
            }
            break;
        case 2:
            if (g_players[panel->side].stones < 2) {
                stone_fx->step = 0;
                break;
            }
            if (g_game_work.paused == 0) {
                stone_fx->angle += 1024;
            }
            sprite.scale_x = sprite.scale_y = 1.0f;
            sprite.z = 7.699999f;
            sprite.y = g_hud_state.bottom + 436.0f;
            sprite.x = k_hud_stones_shown_x[stone_fx->side] - panel->spread +
                       g_hud_state.side_x[panel->side] + 16.0f;
            sprite.rot = 0;
            sprite.layer = 10;
            if ((sprite.alpha = math_sin_angle16(stone_fx->angle)) <= 0.0f) {
                stone_fx->step = 1;
                stone_fx->timer = 30;
            }
            if (g_save_options.unlock5 && g_save_options.option1) {
                for (i = 2; i; i--) {
                    ui_sprite_queue_add(&sprite, &g_res_cockpit, 4, 1, stone_fx->side, 0);
                    sprite.x += panel->spread;
                }
            } else {
                for (i = 0; i < 3; i++) {
                    if (g_players[panel->side].stone_bits & (1 << i)) {
                        ui_sprite_queue_add(&sprite, &g_res_cockpit, 4, 1, stone_fx->side, 0);
                    }
                    sprite.x += panel->spread;
                }
            }
            break;
        }
        break;
    case 1:
        switch (stone_fx->step) {
        case 0:
            stone_fx->step++;
            stone_fx->timer = 2;
            stone_fx->alpha = 1.0f;
            stone_fx->angle = 0;
            stone_fx->blink = 0;
            stone_fx->fade = 80;
        case 1:
            if (g_game_work.paused == 0) {
                stone_fx->angle += 2048;
            }
            if (g_game_work.paused != 0) {
                stone_fx->timer++;
            }
            if (--stone_fx->timer == 0) {
                stone_fx->timer = 2;
                stone_fx->blink ^= 1;
            }
            sprite.scale_x = sprite.scale_y = 1.0f;
            sprite.alpha = stone_fx->alpha;
            sprite.z = 7.699999f;
            sprite.y = g_hud_state.bottom + 436.0f;
            sprite.x = k_hud_stones_shown_x[stone_fx->side] - panel->spread +
                       g_hud_state.side_x[stone_fx->side] + 16.0f;
            sprite.rot = 0;
            if (stone_fx->blink) {
                sprite.rot = stone_fx->angle;
            }
            sprite.layer = 10;
            for (i = 3; i; i--) {
                ui_sprite_queue_add(&sprite, &g_res_cockpit, 4, stone_fx->blink, stone_fx->side, 0);
                sprite.x += panel->spread;
            }
            if (g_game_work.paused != 0) {
                stone_fx->fade++;
            }
            if (--stone_fx->fade <= 20) {
                stone_fx->alpha = (float)stone_fx->fade / 20.0f;
            }
            if (stone_fx->alpha == 0.0f) {
                stone_fx->step++;
            }
            break;
        case 2:
            break;
        }
        break;
    case 2:
        if (panel->show_power == 0) {
            stone_fx->step = 3;
        }
        switch (stone_fx->step) {
        case 0:
            stone_fx->step++;
            stone_fx->timer = 40;
        case 1:
            if (g_game_work.paused != 0) {
                stone_fx->timer++;
            }
            if (--stone_fx->timer == 0) {
                stone_fx->step++;
                stone_fx->alpha = 0.0f;
                stone_fx->angle = 0;
            }
            break;
        case 2:
            sprite.rot = 0;
            sprite.layer = 5;
            sprite.scale_x = sprite.scale_y = 1.0f;
            sprite.x = panel->power_x + g_hud_state.side_x[panel->side] + -16.0f;
            sprite.y = g_hud_state.bottom + 424.0f;
            sprite.z = 8.199999f;
            i = g_players[panel->side].power_time / 600;
            if (g_game_work.paused == 0) {
                stone_fx->angle += k_hud_stone_spin_speeds[i];
            }
            if ((sprite.alpha = math_sin_angle16(stone_fx->angle)) <= 0.0f) {
                stone_fx->step = 1;
                stone_fx->timer = k_hud_stone_effect_times[i];
                break;
            }
            ui_sprite_queue_add(&sprite, &g_res_cockpit, 4, 4, panel->side, 0);
            break;
        case 3:
            break;
        }
        break;
    case 3:
        switch (stone_fx->step) {
        case 0:
            stone_fx->step++;
            *(short *)&stone_fx->blink = 600;
        case 1:
            if (g_game_work.paused != 0) {
                (*(short *)&stone_fx->blink)++;
            }
            if (--*(short *)&stone_fx->blink == 0) {
                stone_fx->step++;
            }
            break;
        }
        break;
    }
}

/* Both panels: their state machines, then the plate, the stones and the power meter */
void ui_draw_hud_panels(void)
{
    UiSprite sprite;
    HudPanelView *panel;
    PlateFrames *plate;
    int i;
    int j;

    ui_hud_panel_update(&g_hud_state.panel[0], 0);
    ui_hud_panel_update(&g_hud_state.panel[1], 1);
    for (i = 0; i < 2; i++) {
        if (g_players[i].chara == CHARA_VALGAS_BOSS) {
            continue;
        }
        panel = &g_hud_state.panel[i];
        if (panel->show_plate != 0) {
            plate = &k_hud_plate_frames[panel->plate_kind * 2 + i];
            sprite.rot = 0;
            sprite.alpha = 1.0f;
            sprite.layer = 5;
            sprite.scale_x = 1.0f;
            sprite.scale_y = 1.0f;
            sprite.x = panel->x + g_hud_state.side_x[i];
            sprite.y = panel->y + g_hud_state.bottom;
            sprite.z = plate->z;
            ui_sprite_queue_add(&sprite, &g_res_cockpit, 2, plate->frame[0], i, 0);
            sprite.x += plate->dx;
            sprite.y += plate->dy;
            ui_sprite_queue_add(&sprite, &g_res_cockpit, 2, plate->frame[1], i, 0);
        }
        if (panel->show_stones != 0) {
            sprite.rot = 0;
            sprite.alpha = 1.0f;
            sprite.layer = 5;
            sprite.scale_x = 1.0f;
            sprite.scale_y = 1.0f;
            sprite.x = panel->stones_x - panel->spread + g_hud_state.side_x[panel->side];
            sprite.y = g_hud_state.bottom + 424.0f;
            for (j = 0; j < 3; j++) {
                sprite.z = 7.799999f;
                if (g_game_work.paused != 0) {
                    panel->glint_timer[j]++;
                }
                if (--panel->glint_timer[j] == 0) {
                    if ((panel->glint_frame[j] = (panel->glint_frame[j] + 1) % 5) != 0) {
                        panel->glint_timer[j] = 4;
                    } else {
                        panel->glint_timer[j] = 300;
                    }
                }
                if (g_save_options.unlock5 && g_save_options.option1) {
                    if (g_players[panel->side].stones > j) {
                        ui_sprite_queue_add(&sprite, &g_res_cockpit, 2, 13, panel->side, 0);
                        if (panel->glint_frame[j]) {
                            sprite.z -= 0.099999994f;
                            ui_sprite_queue_add(&sprite, &g_res_cockpit, 2,
                                                panel->glint_frame[j] + 7, panel->side, 0);
                        }
                    } else {
                        ui_sprite_queue_add(&sprite, &g_res_cockpit, 2, 12, panel->side, 0);
                    }
                    sprite.x += panel->spread;
                } else {
                    if (!(g_players[panel->side].stone_bits & (1 << j))) {
                        ui_sprite_queue_add(&sprite, &g_res_cockpit, 2, 12, panel->side, 0);
                    } else {
                        ui_sprite_queue_add(&sprite, &g_res_cockpit, 2, j + 13, panel->side, 0);
                        if (panel->glint_frame[j]) {
                            sprite.z -= 0.099999994f;
                            ui_sprite_queue_add(&sprite, &g_res_cockpit, 2,
                                                panel->glint_frame[j] + 7, panel->side, 0);
                        }
                    }
                    sprite.x += panel->spread;
                }
            }
        }
        if (panel->show_power != 0) {
            sprite.rot = 0;
            sprite.alpha = 1.0f;
            sprite.layer = 5;
            sprite.scale_x = 1.0f;
            sprite.scale_y = 1.0f;
            sprite.x = panel->power_x + g_hud_state.side_x[panel->side];
            sprite.y = g_hud_state.bottom + 432.0f;
            sprite.z = 8.299999f;
            ui_sprite_queue_add(&sprite, &g_res_cockpit, 2, 7, panel->side, 0);
            sprite.rot = 0;
            sprite.alpha = 1.0f;
            if (panel->side == 0) {
                sprite.layer = 5;
                sprite.x = panel->power_x + 16.0f;
            } else {
                sprite.layer = 7;
                sprite.x = panel->power_x + 144.0f;
            }
            sprite.x += g_hud_state.side_x[panel->side];
            sprite.y = g_hud_state.bottom + 441.0f;
            sprite.z = 8.3999996f;
            sprite.scale_x = (float)g_players[panel->side].power_time * 0.05333333f / 8.0f;
            sprite.scale_y = 14.0f;
            ui_sprite_queue_add(&sprite, &g_res_cockpit, 6, g_players[panel->side].power_time / 600,
                                panel->side, 0);
            if (panel->side == 0) {
                sprite.x += sprite.scale_x * 8.0f;
            } else {
                sprite.x -= sprite.scale_x * 8.0f;
            }
            sprite.scale_x = (128.0f - sprite.scale_x * 8.0f) / 8.0f;
            sprite.y = g_hud_state.bottom + 441.0f;
            sprite.z = 8.5f;
            ui_sprite_queue_add(&sprite, &g_res_cockpit, 6, 5, panel->side, 0);
        }
    }
    ui_update_stone_effects(&g_hud_state.panel[0]);
    ui_update_stone_effects(&g_hud_state.panel[1]);
}

/* First empty function called by ui_draw_hud */
void ui_draw_hud_noop_stub_a(void)
{
}

/* Draws the round-win marks at the top of the screen. A new mark (its icon shows how the round was
   won) appears large, flies to its place in the row while it shrinks, bounces, and then joins the
   marks already there. The movement stops while the game is paused. */
void ui_update_hud_indicators(void)
{
    UiSprite sprite;
    HudWinsView *wins;
    float step;
    int i;
    int j;
    unsigned int k;

    for (i = 0; i < 2; i++) {
        wins = &g_hud_state.wins[i];
        if ((wins->wins = g_player_win_records[i].wins) != wins->wins_shown && wins->busy == 0) {
            wins->busy = 1;
            wins->side = i;
            wins->step = 0;
            wins->active = 1;
            for (k = 0; k < 5; k++) {
                if (g_player_win_records[i].kind[g_player_win_records[i].wins - 1] ==
                    k_hud_win_mark_kinds[k]) {
                    break;
                }
            }
            wins->icon = k;
        }
    }
    for (i = 0; i < 2; i++) {
        wins = &g_hud_state.wins[i];
        if (wins->active != 0) {
            switch (wins->step) {
            case 0:
                wins->step++;
                wins->scale = 10.0f;
                wins->y = 120.0f;
                wins->timer = k_hud_win_mark_times[wins->icon];
                if (wins->side == 0) {
                    wins->x = 100.0f;
                    wins->dx = ((float)wins->wins_shown * 40.0f - wins->x + 28.0f) / 20.0f;
                } else {
                    wins->x = 540.0f;
                    wins->dx = (-((float)wins->wins_shown * 40.0f) - wins->x + 612.0f) / 20.0f;
                }
                wins->dy = (120.0f - wins->y) / 20.0f;
                break;
            case 1:
                if (g_game_work.paused == 0 && --wins->timer == 0) {
                    wins->step++;
                    wins->timer = 1;
                    wins->visible = 1;
                }
                break;
            case 2:
                if (g_game_work.paused == 0 && --wins->timer == 0) {
                    wins->step++;
                    wins->timer = 20;
                }
                break;
            case 3:
                if (g_game_work.paused == 0) {
                    wins->x += wins->dx;
                    wins->scale -= 0.45f;
                    if (--wins->timer == 0) {
                        wins->timer = 12;
                        wins->step++;
                    }
                }
                break;
            case 4:
                if (g_game_work.paused == 0) {
                    wins->scale += k_hud_win_mark_scales[12 - wins->timer];
                    if (--wins->timer == 0) {
                        wins->step++;
                    }
                }
                break;
            case 5:
                wins->wins_shown = wins->wins;
                wins->visible = 0;
                break;
            }
        }
        if (wins->visible) {
            sprite.rot = wins->rot;
            sprite.alpha = 1.0f;
            sprite.scale_x = sprite.scale_y = wins->scale * 1.0f;
            sprite.layer = 10;
            sprite.x = wins->x;
            sprite.y = wins->y + g_hud_state.top;
            sprite.z = (float)wins->side * 0.00099999993f + 1.0f;
            ui_sprite_queue_add(&sprite, &g_res_cockpit, 5, wins->icon, 0, 0);
        }
    }
    sprite.rot = 0;
    sprite.alpha = 1.0f;
    step = 40.0f;
    sprite.scale_x = 1.0f;
    sprite.scale_y = 1.0f;
    sprite.layer = 10;
    sprite.y = g_hud_state.top + 120.0f;
    sprite.z = 8.0f;
    sprite.x = 28.0f;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < g_hud_state.wins[i].wins_shown; j++) {
            for (k = 0; k < 5; k++) {
                if (g_player_win_records[i].kind[j] == k_hud_win_mark_kinds[k]) {
                    ui_sprite_queue_add(&sprite, &g_res_cockpit, 5, k, 0, 0);
                    sprite.x += step;
                }
            }
        }
        step = -step;
        sprite.x = 612.0f;
    }
}

/* The two fighters' faces at the ends of the gauges */
void ui_draw_hud_cell_pair(void)
{
    UiSprite sprite;

    sprite.x = 0.0f;
    sprite.y = g_hud_state.top + -6.0f;
    sprite.z = 7.7999997f;
    sprite.layer = 5;
    sprite.scale_x = 1.0f;
    sprite.scale_y = 1.0f;
    sprite.rot = 0;
    sprite.alpha = g_hud_state.alpha[0];
    ui_sprite_queue_add(&sprite, &g_res_cockpit_faces[g_players[0].chara], 0, 0, 0, 0);
    sprite.x = 544.0f;
    sprite.alpha = g_hud_state.alpha[1];
    ui_sprite_queue_add(&sprite, &g_res_cockpit_faces[g_players[1].chara], 0, 0, 1, 0);
}
