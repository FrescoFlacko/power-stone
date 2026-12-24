/* @unit 0c02ff18-0c03147c @fill 00 -macsave=1 -extra=a=400 */
/* HUD: faces, hit counter, item labels in the world, the item radar and the frame that draws
 * it all */

#define OWN_g_item_state
#define OWN_g_players
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    signed char zoom; /* 0x08 */
    signed char count; /* 0x09 */
    signed char rating; /* 0x0A */
    signed char fade; /* 0x0B */
} HitState;

typedef struct {
    signed char f0, f1, f2;
    signed char shown; /* 0x03 */
    signed char mode; /* 0x04 */
    signed char step; /* 0x05 */
    signed char f6, f7;
    HitState st; /* 0x08 */
    signed char timer; /* 0x0C */
    signed char restart; /* 0x0D */
    signed char fe, ff;
    float x; /* 0x10 */
    int f14;
} HitCounter;

typedef struct {
    signed char enabled; /* 0x00 */
    signed char f01; /* 0x01 */
    signed char x2; /* 0x02 */
    signed char x3; /* 0x03 */
    float layout[7]; /* 0x04..0x1F */
    char p20[0x2C - 0x20];
    HitCounter hit[2]; /* 0x2C */
} HudStateView;

typedef struct {
    signed char side; /* 0x00 */
    signed char frames; /* 0x01 */
    signed char t; /* 0x02 */
    signed char kind; /* 0x03 */
    float x, y; /* 0x04 */
    char *text; /* 0x0C */
    float width; /* 0x10 */
    float scale_x, scale_y; /* 0x14 */
} HudMessage;

typedef struct {
    int f0;
    float width; /* 0x04 */
    char *text; /* 0x08 */
} HitText;

typedef struct {
    char p0[3];
    signed char slot; /* 0x0003 */
    signed char kind; /* 0x0004 */
    char p5[0x0300 - 5];
    char skel[2][55][64]; /* 0x0300..0x1E7F */
    char p1e80[0x71F1 - 0x1E80];
    signed char power_form; /* 0x71F1 */
    char p71f2[0x720E - 0x71F2];
    signed char combo_count; /* 0x720E */
    char p720f[0x72B1 - 0x720F];
    signed char combo_flag; /* 0x72B1 */
    char p72b2[0x72D0 - 0x72B2];
} Pl;

typedef struct {
    signed char f0;
    signed char uses;
    unsigned short frames;
} ItemKindMax;

typedef struct {
    signed char state; /* 0x00 */
    char p01[3];
    signed char kind[4]; /* 0x04 */
    signed char mask[4]; /* 0x08 */
    signed char count[4]; /* 0x0C */
    signed char timer; /* 0x10 */
    signed char visible; /* 0x11 */
} ItemRadar;

extern Pl g_players[2];
extern HudStateView g_hud_state;
#define HIT(n) ((HitCounter *)(g_hit_counter_slots + (signed char)((n)*SPR_BANK_SIZE)))
#define TEXT(t, n) ((HitText *)((t) + (signed char)((n)*12)))
extern char g_res_cockpit_faces[];
#define FACE(n) (g_res_cockpit_faces + (unsigned char)((n)*12))
extern ItemKindMax k_item_weapon_timers[];
extern SaveOptions g_save_options;
extern char g_item_state[];

extern int sprintf(char *buf, const char *fmt, ...);
extern int strlen(char *s);
extern int game_is_battle_active(void);
extern void ui_sprite_queue_add(UiSprite *s, void *res, int a, int n, int b, int c);
typedef void DtFn(char *text, float x, float y, int kind, float sx, float sy);
extern volatile DtFn ui_draw_text_stub;
#define DRAW_TEXT ui_draw_text_stub
extern void snd_play_se_indexed(int n);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern void nlPushMatrix(int);
extern void nlSelectMatrixStack(int n);
extern void nlCalcPoint(Vec3 *in, Vec3 *out);
extern void nlCalcPoint44(Vec3 *in, Vec4 *out);
extern void nlPopMatrix(int);
extern void ui_draw_sprite_string(char *text, float x, float y, signed char mode, float sx,
                                  float sy, float z);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void ui_draw_hud_gauges(void);
extern void ui_draw_round_clock(void);
extern void ui_draw_hud_cell_pair(void);
extern void ui_update_hud_indicators(void);
extern void ui_draw_hud_panels(void);
extern void ui_draw_hud_noop_stub_a(void);

/* The two faces; Falcon has a second face */
void ui_draw_hud_faces(void)
{
    UiSprite sprite;
    int alt;
    int alt2;

    sprite.rot = 0;
    sprite.z = 7.29999924f;
    sprite.y = g_hud_state.layout[0] + 84.0f;
    sprite.layer = 5;
    sprite.scale_x = 1.0f;
    sprite.scale_y = 1.0f;
    sprite.x = 2.0f;
    sprite.alpha = g_hud_state.layout[4] * 1.0f;
    alt = 0;
    if (g_players[0].kind == 0 && g_region_variant != 0) {
        alt = 1;
    }
    ui_sprite_queue_add(&sprite, FACE(g_players[0].kind), 0, alt + 1, 0, 0);
    sprite.x = 550.0f;
    sprite.alpha = g_hud_state.layout[5] * 1.0f;
    alt2 = 0;
    if (g_players[1].kind == 0 && g_region_variant != 0) {
        alt2 = 1;
    }
    ui_sprite_queue_add(&sprite, FACE(g_players[1].kind), 0, alt2 + 1, 0, 0);
}

/* Draws a message sliding in from its side of the screen */
void ui_hud_slide_text(HudMessage *msg)
{
    float char_width;
    float x;

    if (msg->kind == 2) {
        char_width = 32.0f;
    } else {
        char_width = 16.0f;
    }
    if (msg->side == 0) {
        x = msg->x - (-((float)msg->t / msg->frames) + 1.0f) * (msg->x + char_width * msg->width);
    } else {
        x = -msg->x - char_width * msg->width +
            (-((float)msg->t / msg->frames) + 1.0f) * (char_width * msg->width + msg->x) + 640.0f;
    }
    DRAW_TEXT(msg->text, x, msg->y, msg->kind, msg->scale_x, msg->scale_y);
}

/* "N HIT(S)" for a player, sliding with the pop-in and lifted by y_offset */
void ui_draw_hit_counter(signed char slot, signed char steps, float dy)
{
    HitCounter *counter;
    signed char tens;
    char *buf;

    counter = HIT(slot);
    tens = counter->st.count / 10;
    if (slot == 0) {
        counter->x = counter->st.zoom * 112.0f / steps + -80.0f;
    } else {
        counter->x = -(counter->st.zoom * 112.0f / steps) + 608.0f;
        if (tens == 0) {
            counter->x = counter->x + 32.0f;
        }
    }
    if (tens) {
        buf = g_dbg_text_buf;
        sprintf(buf, g_hit_fmt_2d, counter->st.count);
        DRAW_TEXT(g_dbg_text_buf, counter->x, dy + 208.0f, 4, 1.0f, 1.0f);
        DRAW_TEXT(g_hit_text, counter->x + 64.0f, 224.0f - dy, 1, 1.0f, 1.0f);
    } else {
        buf = g_dbg_text_buf;
        sprintf(buf, g_hit_fmt_d, counter->st.count);
        DRAW_TEXT(g_dbg_text_buf, counter->x, dy + 208.0f, 4, 1.0f, 1.0f);
        DRAW_TEXT(g_hit_text, counter->x + 32.0f, 224.0f - dy, 1, 1.0f, 1.0f);
    }
}

/* The message after a combo */
void ui_hud_combo_message(signed char slot, signed char frames)
{
    HitCounter *counter;
    HudMessage msg;

    counter = HIT(slot);
    msg.side = slot;
    msg.frames = frames;
    msg.t = counter->st.fade;
    msg.kind = 1;
    msg.x = 40.0f;
    msg.y = 224.0f;
    if (counter->shown == 0) {
        msg.text = TEXT(k_hud_combo_messages, counter->st.rating / 2)->text;
        msg.width = TEXT(k_hud_combo_messages, counter->st.rating / 2)->width;
    } else {
        msg.text = TEXT(k_hud_combo_messages_long, counter->st.rating)->text;
        msg.width = TEXT(k_hud_combo_messages_long, counter->st.rating)->width;
    }
    msg.scale_x = 1.0f;
    msg.scale_y = 1.0f;
    ui_hud_slide_text(&msg);
}

/* Works out the rating level from the hit count */
void ui_hit_counter_calc_rating(signed char slot)
{
    HitCounter *counter;
    HitState *state;

    counter = HIT(slot);
    state = &counter->st;
    state->rating = state->count - 4;
    if (counter->st.rating < 0) {
        counter->st.rating = 99;
    } else if (counter->st.rating > 12) {
        counter->st.rating = 12;
    }
}

/* Plays the announcer voice of a hit rating */
void ui_hit_counter_play_voice(signed char slot)
{
    HitCounter *counter;

    counter = HIT(slot);
    if (counter->st.rating == 99) {
        return;
    }
    if (slot == 0) {
        snd_play_se_indexed(counter->st.rating / 2 + 11);
    } else {
        snd_play_se_indexed(counter->st.rating / 2 + 33);
    }
}

/* Shows a fixed rating message for a number of frames */
void ui_hit_counter_show_message(signed char slot, signed char frames)
{
    HitCounter *counter;

    counter = HIT(slot);
    counter->st.rating = 14;
    ui_hud_combo_message(slot, frames);
}

/* Per frame: starts, counts, rates and fades the hit counter of each player */
void ui_update_hit_counter(void)
{
    signed char i;
    HitCounter *counter;
    HitState *state;

    if (game_is_battle_active() == 0) {
        return;
    }
    for (i = 0; i < 2; i++) {
        counter = &g_hud_state.hit[i];

        switch (counter->mode) {
        case 0:
            if (g_players[i].combo_count >= 2) {
                counter->mode = 2;
                counter->step = 0;
                counter->shown = 0;
                counter->st.count = g_players[i].combo_count;
                counter->restart = 0;
                break;
            } else if (g_players[i].combo_flag) {
                counter->mode = 3;
                counter->step = 0;
                break;
            }
            break;
        case 2:
            if (g_players[i].combo_count < 2) {
                counter->restart = 1;
            }
            if (g_players[i].combo_count && counter->restart) {
                if (g_players[i].combo_count <= 1) {
                    counter->mode = 0;
                    return;
                }
                counter->step = 0;
                counter->st.count = g_players[i].combo_count;
                counter->restart = 0;
            }
            switch (counter->step) {
            case 0:
                counter->step++;
                counter->st.zoom = 0;
                counter->timer = 30;
            case 1:
                if (!g_game_work.paused) {
                    counter->st.zoom++;
                }
                if (counter->st.zoom >= 10) {
                    counter->step++;
                    counter->timer = 30;
                }
                if (!g_players[i].combo_count) {
                    if (g_game_work.paused) {
                        counter->timer++;
                    }
                    if (--counter->timer == 0) {
                        ui_hit_counter_calc_rating(i);
                        if (counter->st.rating != 99) {
                            counter->step = 5;
                            counter->st.fade = 0;
                        } else {
                            counter->step = 9;
                        }
                    }
                } else {
                    counter->st.count = g_players[i].combo_count;
                }
                ui_draw_hit_counter(i, 8, 0.0f);
                break;
            case 2:
                if (!g_game_work.paused) {
                    counter->st.zoom--;
                }
                if (counter->st.zoom <= 8) {
                    counter->step++;
                    counter->timer = 30;
                }
                if (!g_players[i].combo_count) {
                    if (g_game_work.paused) {
                        counter->timer++;
                    }
                    if (--counter->timer == 0) {
                        ui_hit_counter_calc_rating(i);
                        if (counter->st.rating != 99) {
                            counter->step = 5;
                            counter->st.fade = 0;
                        } else {
                            counter->step = 9;
                        }
                    }
                } else {
                    counter->st.count = g_players[i].combo_count;
                }
                ui_draw_hit_counter(i, 8, 0.0f);
                break;
            case 3:
                if (!g_players[i].combo_count) {
                    if (g_game_work.paused) {
                        counter->timer++;
                    }
                    if (--counter->timer == 0) {
                        ui_hit_counter_calc_rating(i);
                        if (counter->st.rating != 99) {
                            counter->step = 5;
                            counter->st.fade = 0;
                        } else {
                            counter->step = 9;
                            counter->st.zoom = 8;
                        }
                    }
                } else if (counter->st.count != g_players[i].combo_count) {
                    counter->st.count = g_players[i].combo_count;
                    counter->st.rating = 11;
                    counter->step = 4;
                }
                ui_draw_hit_counter(i, 8, 0.0f);
                break;
            case 4:
                if (!g_game_work.paused) {
                    counter->st.rating--;
                }
                if (counter->st.rating == 0) {
                    counter->step = 3;
                    counter->timer = 30;
                }
                ui_draw_hit_counter(i, 8, k_hud_hit_counter_offsets[counter->st.rating]);
                break;
            case 5:
                if (!g_game_work.paused) {
                    counter->st.fade++;
                }
                if (counter->st.fade >= 10) {
                    counter->step++;
                    ui_hit_counter_play_voice(i);
                }
                ui_hud_combo_message(i, 8);
                break;
            case 6:
                if (!g_game_work.paused) {
                    counter->st.fade--;
                }
                if (counter->st.fade <= 8) {
                    counter->step++;
                    counter->timer = 30;
                }
                ui_hud_combo_message(i, 8);
                break;
            case 7:
                ui_hud_combo_message(i, 8);
                if (!g_game_work.paused) {
                    counter->timer--;
                }
                if (counter->timer == 0) {
                    counter->step++;
                    counter->st.zoom = 0;
                    counter->st.fade = 8;
                }
                break;
            case 8:
                if (counter->st.fade) {
                    if (!g_game_work.paused) {
                        counter->st.fade--;
                    }
                }
                state = &counter->st;
                if (state->zoom == 0 && state->fade == 0) {
                    counter->mode = 0;
                    counter->step = 0;
                }
                ui_hud_combo_message(i, 8);
                break;
            default:
                if (!g_game_work.paused) {
                    counter->st.zoom--;
                }
                if (counter->st.zoom != 0) {
                    counter->mode = 0;
                    counter->step = 0;
                }
                ui_draw_hit_counter(i, 8, 0.0f);
                break;
            }
            break;
        case 3:
            if (g_players[i].combo_count) {
                counter->mode = 0;
                g_players[i].combo_flag = 0;
                return;
            }
            switch (counter->step) {
            case 0:
                counter->step++;
                counter->st.fade = 0;
                break;
            case 1:
                if (!g_game_work.paused) {
                    counter->st.fade++;
                }
                if (counter->st.fade >= 10) {
                    counter->step++;
                }
                ui_hit_counter_show_message(i, 8);
                break;
            case 2:
                if (!g_game_work.paused) {
                    counter->st.fade--;
                }
                if (counter->st.fade <= 8) {
                    counter->step++;
                    counter->timer = 30;
                }
                ui_hit_counter_show_message(i, 8);
                break;
            case 3:
                if (!g_game_work.paused) {
                    counter->timer--;
                }
                if (counter->timer == 0) {
                    counter->step++;
                    counter->st.fade = 8;
                }
                ui_hit_counter_show_message(i, 8);
                break;
            case 4:
                if (!g_game_work.paused) {
                    counter->st.fade--;
                }
                if (counter->st.fade == 0) {
                    counter->mode = 0;
                    counter->step = 0;
                    g_players[i].combo_flag = 0;
                }
                ui_hit_counter_show_message(i, 8);
                break;
            }
            break;
        default:
            counter->mode = 0;
            counter->step = 0;
            break;
        }
    }
}

/* Second empty function called by ui_draw_hud */
void ui_draw_hud_noop_stub_b(void)
{
}

#ifdef PS1_DC_PORT
extern int dc_port_wide; /* dc/port/dc_port.c */
extern float dc_port_unsqueeze_x(float x, int wide);
extern float dc_port_unsqueeze_width(float width, int wide);
#endif

/* The screen position of a fighter's joint 11 */
void ui_project_fighter_to_screen(signed char slot, Vec2 *out)
{
    Vec3 pos;
    Vec4 clip_pos;

    thunk_math_mat_get_translate((Joint *)g_players[slot].skel[g_players[slot].power_form][11],
                                 &pos);
    nlPushMatrix(0);
    nlSelectMatrixStack(2);
    nlCalcPoint(&pos, &pos);
    nlSelectMatrixStack(3);
    nlCalcPoint44(&pos, &clip_pos);
    nlSelectMatrixStack(1);
    nlPopMatrix(1);
    out->x = (clip_pos.x / clip_pos.w + 1.0f) / 2.0f * SCREEN_W;
    out->y = -((clip_pos.y / clip_pos.w + 1.0f) / 2.0f * SCREEN_H) + SCREEN_H;
#ifdef PS1_DC_PORT
    out->x = dc_port_unsqueeze_x(out->x, dc_port_wide); /* compared with HUD layout columns */
#endif
}

/* Makes the gauges translucent while a fighter stands behind them */
void ui_update_hud_transparency(void)
{
    Vec2 screen_p1, screen_p2;
    HudStateView *hud = &g_hud_state;

    ui_project_fighter_to_screen(g_players[0].slot, &screen_p1);
    ui_project_fighter_to_screen(g_players[1].slot, &screen_p2);
    if ((screen_p1.x <= 200.0f && screen_p1.y <= hud->layout[0] + 100.0f) ||
        (screen_p2.x <= 200.0f && screen_p2.y <= hud->layout[0] + 100.0f)) {
        if (hud->x2 > 0) {
            hud->x2--;
        }
    } else if ((float)hud->x2 < 40.0f) {
        hud->x2++;
    }
    hud->layout[4] = (float)hud->x2 / 80.0f + 0.5f;
    if ((screen_p1.x >= 440.0f && screen_p1.y <= hud->layout[0] + 100.0f) ||
        (screen_p2.x >= 440.0f && screen_p2.y <= hud->layout[0] + 100.0f)) {
        if (hud->x3 > 0) {
            hud->x3--;
        }
    } else if ((float)hud->x3 < 40.0f) {
        hud->x3++;
    }
    hud->layout[5] = (float)hud->x3 / 80.0f + 0.5f;
}

/* Projects a world point, and measures how many pixels one unit spans there */
void ui_project_world_to_screen(Vec3 *out, Vec3 *world, float *scale, float height)
{
    Vec4 clip_pos;
    Vec4 q_up;
    Vec3 view_pos;
    Vec3 top;

    nlPushMatrix(0);
    nlSelectMatrixStack(2);
    nlCalcPoint(world, &view_pos);
    top = view_pos;
    top.x += 1.0f * height;
    nlSelectMatrixStack(3);
    nlCalcPoint44(&view_pos, &clip_pos);
    nlCalcPoint44(&top, &q_up);
    nlSelectMatrixStack(1);
    nlPopMatrix(1);
    out->x = (clip_pos.x / clip_pos.w + 1.0f) / 2.0f * SCREEN_W;
    out->y = -((clip_pos.y / clip_pos.w + 1.0f) / 2.0f * SCREEN_H) + SCREEN_H;
    out->z = 3.0f;
    *scale = (q_up.x / q_up.w + 1.0f) / 2.0f * SCREEN_W - out->x;
#ifdef PS1_DC_PORT
    out->x = dc_port_unsqueeze_x(out->x, dc_port_wide); /* drawn as a 2D sprite, which narrows it */
    *scale = dc_port_unsqueeze_width(*scale, dc_port_wide);
#endif
}

/* Text centred over a world point (the item pick-ups) */
void ui_draw_world_text(Vec3 *world, char *text, float height, signed char mode)
{
    Vec3 pos;
    float scale;
    int len;

    if (game_is_battle_active() == 0) {
        return;
    }
    pos = *world;
    ui_project_world_to_screen(&pos, &pos, &scale, height);
    len = strlen(text);
    switch (mode) {
    case 0:
    case 1:
        pos.x -= (float)len / 2.0f * scale * 16.0f;
        break;
    case 2:
        pos.x -= (float)len / 2.0f * scale * 32.0f;
        break;
    }
    ui_draw_sprite_string(text, pos.x, pos.y, mode, scale, scale, 9.0f);
}

/* A string of digits in the big font */
void ui_draw_digit_string(Vec3 *pos, float scale, char *text)
{
    UiSprite sprite;
    float k = 1.0f;
    char digit;

    sprite.rot = 0;
    sprite.alpha = k;
    sprite.scale_x = scale * k;
    sprite.scale_y = scale * k;
    sprite.layer = 10;
    (*(Vec3 *)&sprite.x) = *pos;
    sprite.z = 9.0f;
    while ((digit = *text++) != 0) {
        if (digit >= '0' && digit <= '3') {
            digit -= '0';
            ui_sprite_queue_add(&sprite, &g_res_font_model, 2, digit, 0, 0);
            sprite.x += scale * 32.0f;
        }
        if (digit >= '4' && digit <= '9') {
            digit -= '0';
            ui_sprite_queue_add(&sprite, &g_res_font_model, 3, digit, 0, 0);
            sprite.x += scale * 16.0f;
        }
    }
}

/* What an item holds, drawn over it: marks, seconds or a bar */
void ui_draw_world_number(Vec3 *pos, unsigned short kind, unsigned short count)
{
    Vec3 screen;
    UiSprite sprite;
    char text[8];
    float scale;
    float unused_c, ratio;
    int i, secs;

    if (game_is_battle_active() == 0) {
        return;
    }
    screen = *pos;
    ui_project_world_to_screen(&screen, &screen, &scale, 1.0f);
    sprite.scale_x = sprite.scale_y = scale;
    (*(Vec3 *)&sprite.x) = screen;
    sprite.alpha = 1.0f;
    sprite.layer = 10;
    sprite.rot = 0;
    sprite.z = 9.0f;
    switch (kind) {
    case 0:
        sprite.rot += ANGLE_90;
        sprite.x -= scale * 30.0f;
        for (i = 0; i < count; i++) {
            ui_sprite_queue_add(&sprite, &g_res_cockpit, 9, 1, 0, 0);
            sprite.x += 12.0f * scale;
        }
        break;
    case 2:
        sprite.x -= scale * 40.0f;
        sprite.rot += ANGLE_90;
        for (i = 0; i < count; i++) {
            ui_sprite_queue_add(&sprite, &g_res_cockpit, 9, 0, 0, 0);
            sprite.x += 8.0f * scale;
        }
        break;
    case 13:
        sprite.x -= scale * 40.0f;
        sprite.rot += ANGLE_90;
        for (i = 0; i < (count - 1) / 5 + 1; i++) {
            ui_sprite_queue_add(&sprite, &g_res_cockpit, 9, 0, 0, 0);
            sprite.x += 8.0f * scale;
        }
        break;
    case 7:
    case 8:
    case 9:
        secs = count / 60;
        sprintf(text, g_hit_fmt_d, secs);
        ui_draw_digit_string(&screen, scale, text);
        break;
    default:
        sprite.x -= scale * 26.0f;
        sprite.layer = 9;
        ui_sprite_queue_add(&sprite, &g_res_cockpit, 9, 2, 1, 0);
        sprite.layer = 11;
        sprite.x += 52.0f * scale;
        ui_sprite_queue_add(&sprite, &g_res_cockpit, 9, 2, 0, 0);
        sprite.layer = 9;
        sprite.x -= scale * 50.0f;
        sprite.y += scale;
        sprite.z += 0.01f;
        if (kind == 14) {
            ratio = (float)count / (float)k_item_weapon_timers[kind].uses;
        } else {
            ratio = (float)count / (float)k_item_weapon_timers[kind].frames;
        }
        sprite.scale_x = scale * ratio * 12.0f;
        ui_sprite_queue_add(&sprite, &g_res_cockpit, 9,
                            k_hud_world_number_sprites[kind] % 4 * 2 + 3, 0, 0);
        sprite.z += 0.01f;
        sprite.scale_x = scale * 12.0f;
        ui_sprite_queue_add(&sprite, &g_res_cockpit, 9,
                            k_hud_world_number_sprites[kind] % 4 * 2 + 4, 0, 0);
        break;
    }
}

/* Draws the small logo sprite in the lower right corner */
void ui_draw_corner_logo(void)
{
    UiSprite sprite;

    sprite.x = 556.0f;
    sprite.y = 416.0f;
    sprite.z = 7.0f;
    sprite.rot = 0;
    sprite.alpha = 1.0f;
    sprite.scale_y = 1.0f;
    sprite.scale_x = 1.0f;
    sprite.layer = 0x100A;
    ui_sprite_queue_add(&sprite, &g_res_eyecatch, 1, 0, 0, 0);
}

/* Draws the item radar: one blinking icon for each quarter of the stage that holds a visible item,
   turned with the camera. The quarter comes from the item's X and Z signs and a table for the
   stage. When a quarter holds several items, its icon changes to another kind at each blink. */
void ui_update_item_radar(void)
{
    ItemRadar *radar;
    UiSprite sprite;
    GameObject *obj;
    int i, k, quadrant, slot;
    signed char first;

    radar = (ItemRadar *)&g_item_radar;
    switch (radar->state) {
    case 0:
        radar->state++;
        radar->timer = 20;
        radar->visible = 1;
    case 1:
        if (g_game_paused != 0) {
            radar->timer++;
        }
        if (--radar->timer == 0) {
            if ((radar->visible ^= 1) == 0) {
                radar->timer = 10;
            } else {
                radar->timer = 20;
                for (i = 0; i < 4; i++) {
                    if (radar->count[i] > 1) {
                        if (g_save_options.unlock[5] && g_save_options.option[1]) {
                            radar->kind[i] = 0;
                        } else {
                            for (k = 0; k < 3; k++) {
                                radar->kind[i] = (radar->kind[i] + 1) % 3;
                                if (radar->mask[i] & (1 << radar->kind[i])) {
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }
        *(int *)radar->mask = 0;
        *(int *)radar->count = 0;
        for (i = 0; i < g_save_options.option[1] + 3; i++) {
            if ((obj = ((ItemState *)g_item_state)->items[i]) != 0 && obj->visible != 0) {
                quadrant = 0;
                if (obj->pos.x < 0.0f) {
                    quadrant = 2;
                }
                if (obj->pos.z < 0.0f) {
                    quadrant++;
                }
                slot = k_item_radar_slots_by_stage[g_stage_id][quadrant];
                radar->mask[slot] |= 1 << i;
                radar->count[slot]++;
            }
        }
        if (g_save_options.unlock[5] && g_save_options.option[1]) {
            radar->kind[0] = radar->kind[1] = radar->kind[2] = radar->kind[3] = 0;
        } else {
            for (i = 0; i < 4; i++) {
                first = radar->kind[i];
                for (k = 0; k < 3; k++) {
                    if ((radar->mask[i] >> k) & 1) {
                        radar->kind[i] = k;
                    }
                }
                if (radar->count[i] > 1) {
                    radar->kind[i] = first;
                }
            }
        }
        if (radar->visible != 0) {
            for (i = 0; i < 4; i++) {
                if (radar->mask[i] != 0) {
                    sprite.x =
                        math_cos_angle16(g_cam_records[0].yaw[1]) * k_item_radar_corners[i][0] -
                        math_sin_angle16(g_cam_records[0].yaw[1]) * k_item_radar_corners[i][1] +
                        320.0f;
                    sprite.y =
                        math_sin_angle16(g_cam_records[0].yaw[1]) * k_item_radar_corners[i][0] +
                        math_cos_angle16(g_cam_records[0].yaw[1]) * k_item_radar_corners[i][1] +
                        g_item_radar_x + 430.0f;
                    sprite.z = 8.0f;
                    sprite.layer = 10;
                    sprite.alpha = 1.0f;
                    sprite.rot = 0;
                    sprite.scale_x = 0.75f;
                    sprite.scale_y = 0.75f;
                    ui_sprite_queue_add(&sprite, &g_res_cockpit, 2, radar->kind[i] + 13, 0, 0);
                }
            }
        }
        break;
    }
}

/* A bar across the top of the screen when the intro is off */
void ui_draw_no_intro_bar(void)
{
    UiSprite sprite;

    if (g_hud_full_on == 0) {
        return;
    }
    sprite.x = 320.0f;
    sprite.y = 0.0f;
    sprite.z = 8.19999886f;
    sprite.rot = 0;
    sprite.alpha = 1.0f;
    sprite.scale_x = 0.5f;
    sprite.scale_y = 15.0f;
    sprite.layer = 6;
    ui_sprite_queue_add(&sprite, &g_res_cockpit, 13, 0, 0, 0);
}

/* The fight HUD, every frame while it is enabled */
void ui_draw_hud(void)
{
    if (g_hud_state.enabled) {
        ui_update_hud_transparency();
        ui_draw_hud_gauges();
        ui_draw_round_clock();
        ui_draw_hud_cell_pair();
        ui_update_hud_indicators();
        ui_draw_hud_panels();
        ui_draw_hud_noop_stub_a();
        ui_update_hit_counter();
        ui_draw_hud_noop_stub_b();
        ui_draw_hud_faces();
        if (!g_hud_full_on) {
            ui_update_item_radar();
        }
    }
}
