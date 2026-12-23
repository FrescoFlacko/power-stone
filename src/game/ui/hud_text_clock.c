/* @unit 0c02d9e0-0c02f328 -macsave=1 -extra=a=400 */

#define OWN_g_game_state
#define OWN_g_game_work
#define OWN_g_player_win_records
#define OWN_g_players
#include "game/globals.h"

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
    signed char f038;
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
    signed char f0a;
    char p0b[0x71ba - 11];
    signed char state_id;
    char p71bb[0x71f3 - 0x71bb];
    signed char f71f3;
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
    signed char f05;
    char p06[15];
    signed char f15;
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

void ui_draw_sprite_string(signed char *text, signed char mode, float x, float y, float scale_x,
                           float scale_y, float z)
{
    UiSprite s;
    signed char c;
    int i;
    int j;
    signed char *p;

    if (0U) {
        s.x = (float)i * 32.0f;
        s.x = (float)i * 16.0f;
        if (c >= 'A')
            c = 0;
        if (c >= '0')
            c = 0;
        if (c >= '0')
            c = 0;
    }
    s.y = y;
    s.z = z;
    s.alpha = 1.0f;
    s.rot = 0;
    s.layer = 5;
    s.scale_x = scale_x;
    s.scale_y = scale_y;
    switch (i = 0, mode) {
    case 0:
        while ((c = text[i]) != 0) {
            if (c == ' ' || c == -1) {
                goto next0;
            }
            j = 0;
            do {
                if (c == k_hud_wide_chars[j]) {
                    c = j;
                    c += 124;
                    break;
                }
                j++;
            } while (j < 4U);
            if (c <= 127) {
                s.x = 16.0f * ((float)i * scale_x) + x;
                ui_sprite_queue_add(&s, &g_res_font_model, 0, c - 32, 0, 0);
            }
        next0:
            i++;
        }
        break;
    case 1:
        while ((c = text[i]) != 0) {
            if (c == ' ' || c == -1) {
                goto next1;
            }
            if (0U) {
                i = 48;
                ui_sprite_queue_add(0, 0, 0, 0, 0, 0);
                ui_sprite_queue_add(0, 0, 0, 0, 0, 0);
            }
            if (c >= '0' && c <= '9') {
                c -= '0';
            } else if (c >= 'A' && c <= 'Z') {
                c -= 55;
            } else if (c >= 'a' && c <= 'z') {
                c -= 61;
            } else {
                c = 0;
                j = 0;
                p = &text[i];
                while (j < 18U) {
                    if (*p == k_hud_half_chars[j]) {
                        c = j;
                        c += 62;
                    }
                    j++;
                }
                if (c == 0) {
                    goto next1;
                }
            }
            s.x = 16.0f * ((float)i * scale_x) + x;
            ui_sprite_queue_add(&s, &g_res_font_model, 1, c, 0, 0);
        next1:
            i++;
        }
        break;
    case 2:
        while ((c = text[i]) != 0) {
            if (c == ' ' || c == -1) {
                goto next2;
            }
            if (c >= '0' && c <= '9') {
                c -= '0';
            } else if (c >= 'A' && c <= 'Z') {
                c -= 55;
            } else if (c >= 'a' && c <= 'z') {
                c -= 61;
            } else {
                c = 0;
                j = 0;
                p = &text[i];
                while (j < 21U) {
                    if (*p == k_hud_narrow_chars[j]) {
                        c = j;
                        c += 36;
                    }
                    j++;
                }
                if (c == 0) {
                    goto next2;
                }
            }
            s.x = 32.0f * ((float)i * scale_x) + x;
            ui_sprite_queue_add(&s, &g_res_font_model, 2, c, 0, 0);
        next2:
            i++;
        }
        break;
    case 3:
        break;
    case 4:
        while ((c = text[i]) != 0) {
            if (c >= '0' && c <= '9') {
                c -= '0';
                s.x = 32.0f * ((float)i * scale_x) + x;
                ui_sprite_queue_add(&s, &g_res_cockpit, 0, c, 0, 0);
            }
        next4:
            i++;
        }
        break;
    }
}

void ui_draw_round_clock(void)
{
    UiSprite s;
    int lo;
    HudClockView *k = &g_hud_state.clock;
    int hi;
    int n;

    s.rot = 0;
    s.z = 8.0f;
    s.x = 320.0f;
    s.y = g_hud_state.top + 68.0f;
    s.layer = 13;
    s.alpha = 1.0f;
    if (g_game_work.f038 == 4) {
        s.x = 320.0f;
        s.y = g_hud_state.top + 41.0f;
        s.z = 8.09999942f;
        s.scale_x = 1.0f;
        s.scale_y = 1.0f;
        s.layer = 10;
        ui_sprite_queue_add(&s, &g_res_cockpit, 1, (s, 11), 0, 0);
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
            lo = g_game_state.time[0] % 10;
            s.x -= 2.0f;
            s.scale_x = s.scale_y = 1.0f;
            ui_sprite_queue_add(&s, &g_res_cockpit, 1, lo, 0, 0);
            if (0U) {
                ui_sprite_queue_add(0, 0, 0, 0, 0, 0);
                n = g_game_state.time[0];
            }
            s.layer = 15;
            s.x += 4.0f;
            n = g_game_state.time[0] / (k->last, 10);
            ui_sprite_queue_add(&s, &g_res_cockpit, 1, n, 0, 0);
            break;
        default:
            if (k->timer) {
                if (g_game_work.paused == 0) {
                    k->timer--;
                }
                k->roll = (float)k->timer / 20.0f;
            }
            lo = g_game_state.time[0] % 10;
            s.scale_x = 1.0f;
            s.scale_y = k->roll;
            s.x -= 2.0f;
            ui_sprite_queue_add(&s, &g_res_cockpit, 1, lo, 0, 0);
            if (lo == 0) {
                lo = 9;
            } else {
                lo--;
            }
            s.y = -(k->roll * 48.0f) + g_hud_state.top + 68.0f;
            s.scale_y = -k->roll + 1.0f;
            ui_sprite_queue_add(&s, &g_res_cockpit, 1, lo, 0, 0);
            s.y = g_hud_state.top + 68.0f;
            s.x += 4.0f;
            s.layer = 15;
            if (lo == 9) {
                hi = g_game_state.time[0] / 10;
                s.scale_y = k->roll;
                ui_sprite_queue_add(&s, &g_res_cockpit, 1, hi, 0, 0);
                if (hi == 0) {
                    n = 9;
                } else {
                    n = hi - 1;
                }
                s.y = -(k->roll * 48.0f) + g_hud_state.top + 68.0f;
                s.scale_y = -k->roll + 1.0f;
            } else {
                n = g_game_state.time[0] / 10;
                s.scale_y = 1.0f;
            }
            ui_sprite_queue_add(&s, &g_res_cockpit, 1, n, 0, 0);
            break;
        }
    }
    s.x = 320.0f;
    s.y = g_hud_state.top + 41.0f;
    s.z = 8.09999942f;
    s.scale_x = 1.0f;
    s.scale_y = 1.0f;
    s.layer = 10;
    ui_sprite_queue_add(&s, &g_res_cockpit, 1, 10, 0, 0);
}

int ui_hud_slide_panel(HudPanelView *p, int dir, float lo, float hi)
{
    float speed;
    int done = 0;

    if (p->side == 0) {
        speed = -10.0f;
    } else {
        speed = 10.0f;
    }
    if (dir == 1) {
        if (g_game_work.paused == 0) {
            p->x += speed;
        }
        if (p->x <= lo || p->x >= hi) {
            done = 1;
        }
    } else {
        if (g_game_work.paused == 0) {
            p->x -= speed;
        }
        if (p->x >= lo && p->x <= hi) {
            done = 1;
        }
    }
    if (done) {
        if (p->side == 0) {
            p->x = lo;
        } else {
            p->x = hi;
        }
    }
    return done;
}

void ui_hud_reset_stone_glint(HudPanelView *p)
{
    p->glint_frame[0] = p->glint_frame[1] = p->glint_frame[2] = 0;
    p->glint_timer[0] = 300;
    p->glint_timer[1] = 308;
    p->glint_timer[2] = 316;
}

void ui_hud_close_stone_gap(HudPanelView *p)
{
    float d;
    float old;

    if (!p->spread) {
        return;
    }
    {
        if (p->side == 0) {
            d = -1.0f;
        } else {
            d = 1.0f;
        }
        old = p->spread;
        if (g_game_paused == 0) {
            p->spread += d;
        }
        if (((int)p->spread ^ (int)old) < 0) {
            p->spread = 0.0f;
        }
    }
}

void ui_hud_panel_state_stones(HudPanelView *p)
{
    switch (p->step) {
    case 0:
        p->step++;
        p->x = k_hud_stones_hidden_x[p->side];
        p->y = 416.0f;
        p->stones_x = k_hud_stones_shown_x[p->side];
        p->spread = (float)(1 - p->side * 2) * 44.0f;
        p->show_stones = p->show_plate = 1;
        p->show_power = 0;
        ui_hud_reset_stone_glint(p);
    case 1:
        if (g_players[p->side].state_id == 23 && g_players[p->side].f0a == 0) {
            p->state++;
            p->step = 0;
        }
        break;
    }
}

void ui_hud_panel_state_to_power(HudPanelView *p)
{
    int paused;
    HudStoneFxView *fx = &p->fx;

    switch (paused = g_game_paused, p->step) {
    case 0:
        p->step++;
        p->timer = 1;
        fx->mode = 1;
        *(short *)&fx->step = 0;
        break;
    case 1:
        ui_hud_close_stone_gap(p);
        if (g_game_paused != 0) {
            p->timer++;
        }
        if (--p->timer == 0) {
            fx_spawn_hud_popup_marker(p->side);
            p->step++;
        }
        break;
    case 2:
        ui_hud_close_stone_gap(p);
        if (p->show_plate != 0 && ui_hud_slide_panel(p, 1, -200.0f, 808.0f)) {
            p->show_plate = 0;
            p->plate_kind = 1;
            p->y = 416.0f;
        }
        if ((float)p->show_plate + p->spread == 0.0f) {
            p->step++;
            p->timer = 10;
        }
        break;
    case 3:
        if (paused != 0) {
            p->timer++;
        }
        if (--p->timer == 0) {
            p->step++;
            p->show_stones = 0;
            p->timer = 20;
        }
        break;
    case 4:
        if (paused != 0) {
            p->timer++;
        }
        if (--p->timer == 0) {
            p->step++;
            p->show_plate = 1;
            p->show_power = 1;
            p->power_x = k_hud_power_shown_x[p->side];
            fx->mode = 2;
            *(short *)&fx->step = 0;
        }
        break;
    case 5:
        if (ui_hud_slide_panel(p, 0, 0.0f, 608.0f)) {
            p->state = 3;
            p->step = 0;
        }
        break;
    }
}

void ui_hud_panel_state_power(HudPanelView *p)
{
    if (g_players[p->side].f71f3 == 0) {
        p->state++;
    }
}

void ui_hud_panel_state_to_stones(HudPanelView *p)
{
    HudStoneFxView *fx = &p->fx;

    switch (p->step) {
    case 0:
        if (ui_hud_slide_panel(p, 1, -200.0f, 808.0f)) {
            p->step++;
            p->timer = 20;
            p->show_plate = 0;
            p->show_power = 0;
            p->plate_kind = 0;
            p->y = 416.0f;
            p->stones_x = p->x + k_hud_stones_shown_x[p->side] - k_hud_stones_hidden_x[p->side];
            p->spread = (float)(1 - p->side * 2) * 44.0f;
        }
        p->power_x = p->x + k_hud_power_shown_x[p->side] - k_hud_power_hidden_x[p->side];
        break;
    case 1:
        if (g_game_paused != 0) {
            p->timer++;
        }
        if (--p->timer == 0) {
            p->step++;
            p->show_plate = 1;
            p->show_stones = 1;
            fx->mode = 0;
            *(short *)&fx->step = 0;
        }
        break;
    case 2:
        if (ui_hud_slide_panel(p, 0, 0.0f, 608.0f)) {
            p->state = 1;
            p->step = 0;
            p->timer = 20;
        }
        p->stones_x = p->x + k_hud_stones_shown_x[p->side] - k_hud_stones_hidden_x[p->side];
        break;
    }
}

void ui_hud_panel_update(HudPanelView *p, signed char side)
{
    HudStoneFxView *fx;

    switch (p->state) {
    case 0:
        p->state++;
        p->step = 0;
        p->f06 = 0;
        p->side = side;
        p->plate_kind = 0;
        ui_hud_reset_stone_glint(p);
        fx = &p->fx;
        fx->side = side;
        fx->mode = 0;
        *(short *)&fx->step = 0;
    case 1:
        ui_hud_panel_state_stones(p);
        break;
    case 2:
        ui_hud_panel_state_to_power(p);
        break;
    case 3:
        ui_hud_panel_state_power(p);
        break;
    case 4:
        ui_hud_panel_state_to_stones(p);
        break;
    }
}

void ui_update_stone_effects(HudPanelView *p)
{
    UiSprite s;
    int i;
    HudStoneFxView *fx = &p->fx;

    if (g_players[fx->side].chara == 10) {
        return;
    }
    switch (fx->mode) {
    case 0:
        switch (fx->step) {
        case 0:
            if (g_players[p->side].stones < 2) {
                break;
            }
            fx->step++;
            fx->timer = 1;
        case 1:
            if (g_players[p->side].stones >= 2) {
                if (--fx->timer == 0) {
                    fx->step++;
                    fx->alpha = 0.0f;
                    fx->angle = 0;
                }
            } else {
                fx->step = 0;
            }
            break;
        case 2:
            if (g_players[p->side].stones < 2) {
                fx->step = 0;
                break;
            }
            if (g_game_work.paused == 0) {
                fx->angle += 1024;
            }
            s.scale_x = s.scale_y = 1.0f;
            s.z = 7.699999f;
            s.y = g_hud_state.bottom + 436.0f;
            s.x = k_hud_stones_shown_x[fx->side] - p->spread + g_hud_state.side_x[p->side] + 16.0f;
            s.rot = 0;
            s.layer = 10;
            if ((s.alpha = math_sin_angle16(fx->angle)) <= 0.0f) {
                fx->step = 1;
                fx->timer = 30;
            }
            if (g_save_options.f05 && g_save_options.f15) {
                for (i = 2; i; i--) {
                    ui_sprite_queue_add(&s, &g_res_cockpit, 4, 1, fx->side, 0);
                    s.x += p->spread;
                }
            } else {
                for (i = 0; i < 3; i++) {
                    if (g_players[p->side].stone_bits & (1 << i)) {
                        ui_sprite_queue_add(&s, &g_res_cockpit, 4, 1, fx->side, 0);
                    }
                    s.x += p->spread;
                }
            }
            break;
        }
        break;
    case 1:
        switch (fx->step) {
        case 0:
            fx->step++;
            fx->timer = 2;
            fx->alpha = 1.0f;
            fx->angle = 0;
            fx->blink = 0;
            fx->fade = 80;
        case 1:
            if (g_game_work.paused == 0) {
                fx->angle += 2048;
            }
            if (g_game_work.paused != 0) {
                fx->timer++;
            }
            if (--fx->timer == 0) {
                fx->timer = 2;
                fx->blink ^= 1;
            }
            s.scale_x = s.scale_y = 1.0f;
            s.alpha = fx->alpha;
            s.z = 7.699999f;
            s.y = g_hud_state.bottom + 436.0f;
            s.x = k_hud_stones_shown_x[fx->side] - p->spread + g_hud_state.side_x[fx->side] + 16.0f;
            s.rot = 0;
            if (fx->blink) {
                s.rot = fx->angle;
            }
            s.layer = 10;
            for (i = 3; i; i--) {
                ui_sprite_queue_add(&s, &g_res_cockpit, 4, fx->blink, fx->side, 0);
                s.x += p->spread;
            }
            if (g_game_work.paused != 0) {
                fx->fade++;
            }
            if (--fx->fade <= 20) {
                fx->alpha = (float)fx->fade / 20.0f;
            }
            if (fx->alpha == 0.0f) {
                fx->step++;
            }
            break;
        case 2:
            break;
        }
        break;
    case 2:
        if (p->show_power == 0) {
            fx->step = 3;
        }
        switch (fx->step) {
        case 0:
            fx->step++;
            fx->timer = 40;
        case 1:
            if (g_game_work.paused != 0) {
                fx->timer++;
            }
            if (--fx->timer == 0) {
                fx->step++;
                fx->alpha = 0.0f;
                fx->angle = 0;
            }
            break;
        case 2:
            s.rot = 0;
            s.layer = 5;
            s.scale_x = s.scale_y = 1.0f;
            s.x = p->power_x + g_hud_state.side_x[p->side] + -16.0f;
            s.y = g_hud_state.bottom + 424.0f;
            s.z = 8.199999f;
            i = g_players[p->side].power_time / 600;
            if (g_game_work.paused == 0) {
                fx->angle += k_hud_stone_spin_speeds[i];
            }
            if ((s.alpha = math_sin_angle16(fx->angle)) <= 0.0f) {
                fx->step = 1;
                fx->timer = k_hud_stone_effect_times[i];
                break;
            }
            ui_sprite_queue_add(&s, &g_res_cockpit, 4, 4, p->side, 0);
            break;
        case 3:
            break;
        }
        break;
    case 3:
        switch (fx->step) {
        case 0:
            fx->step++;
            *(short *)&fx->blink = 600;
        case 1:
            if (g_game_work.paused != 0) {
                (*(short *)&fx->blink)++;
            }
            if (--*(short *)&fx->blink == 0) {
                fx->step++;
            }
            break;
        }
        break;
    }
}

void ui_draw_hud_panels(void)
{
    UiSprite s;
    HudPanelView *p;
    PlateFrames *pf;
    int i;
    int j;

    ui_hud_panel_update(&g_hud_state.panel[0], 0);
    ui_hud_panel_update(&g_hud_state.panel[1], 1);
    for (i = 0; i < 2; i++) {
        if (g_players[i].chara == 10) {
            continue;
        }
        p = &g_hud_state.panel[i];
        if (p->show_plate != 0) {
            pf = &k_hud_plate_frames[p->plate_kind * 2 + i];
            s.rot = 0;
            s.alpha = 1.0f;
            s.layer = 5;
            s.scale_x = 1.0f;
            s.scale_y = 1.0f;
            s.x = p->x + g_hud_state.side_x[i];
            s.y = p->y + g_hud_state.bottom;
            s.z = pf->z;
            ui_sprite_queue_add(&s, &g_res_cockpit, 2, pf->frame[0], i, 0);
            s.x += pf->dx;
            s.y += pf->dy;
            ui_sprite_queue_add(&s, &g_res_cockpit, 2, pf->frame[1], i, 0);
        }
        if (p->show_stones != 0) {
            s.rot = 0;
            s.alpha = 1.0f;
            s.layer = 5;
            s.scale_x = 1.0f;
            s.scale_y = 1.0f;
            s.x = p->stones_x - p->spread + g_hud_state.side_x[p->side];
            s.y = g_hud_state.bottom + 424.0f;
            for (j = 0; j < 3; j++) {
                s.z = 7.799999f;
                if (g_game_work.paused != 0) {
                    p->glint_timer[j]++;
                }
                if (--p->glint_timer[j] == 0) {
                    if ((p->glint_frame[j] = (p->glint_frame[j] + 1) % 5) != 0) {
                        p->glint_timer[j] = 4;
                    } else {
                        p->glint_timer[j] = 300;
                    }
                }
                if (g_save_options.f05 && g_save_options.f15) {
                    if (g_players[p->side].stones > j) {
                        ui_sprite_queue_add(&s, &g_res_cockpit, 2, 13, p->side, 0);
                        if (p->glint_frame[j]) {
                            s.z -= 0.099999994f;
                            ui_sprite_queue_add(&s, &g_res_cockpit, 2, p->glint_frame[j] + 7,
                                                p->side, 0);
                        }
                    } else {
                        ui_sprite_queue_add(&s, &g_res_cockpit, 2, 12, p->side, 0);
                    }
                    s.x += p->spread;
                } else {
                    if (!(g_players[p->side].stone_bits & (1 << j))) {
                        ui_sprite_queue_add(&s, &g_res_cockpit, 2, 12, p->side, 0);
                    } else {
                        ui_sprite_queue_add(&s, &g_res_cockpit, 2, j + 13, p->side, 0);
                        if (p->glint_frame[j]) {
                            s.z -= 0.099999994f;
                            ui_sprite_queue_add(&s, &g_res_cockpit, 2, p->glint_frame[j] + 7,
                                                p->side, 0);
                        }
                    }
                    s.x += p->spread;
                }
            }
        }
        if (p->show_power != 0) {
            s.rot = 0;
            s.alpha = 1.0f;
            s.layer = 5;
            s.scale_x = 1.0f;
            s.scale_y = 1.0f;
            s.x = p->power_x + g_hud_state.side_x[p->side];
            s.y = g_hud_state.bottom + 432.0f;
            s.z = 8.299999f;
            ui_sprite_queue_add(&s, &g_res_cockpit, 2, 7, p->side, 0);
            s.rot = 0;
            s.alpha = 1.0f;
            if (p->side == 0) {
                s.layer = 5;
                s.x = p->power_x + 16.0f;
            } else {
                s.layer = 7;
                s.x = p->power_x + 144.0f;
            }
            s.x += g_hud_state.side_x[p->side];
            s.y = g_hud_state.bottom + 441.0f;
            s.z = 8.3999996f;
            s.scale_x = (float)g_players[p->side].power_time * 0.05333333f / 8.0f;
            s.scale_y = 14.0f;
            ui_sprite_queue_add(&s, &g_res_cockpit, 6, g_players[p->side].power_time / 600, p->side,
                                0);
            if (p->side == 0) {
                s.x += s.scale_x * 8.0f;
            } else {
                s.x -= s.scale_x * 8.0f;
            }
            s.scale_x = (128.0f - s.scale_x * 8.0f) / 8.0f;
            s.y = g_hud_state.bottom + 441.0f;
            s.z = 8.5f;
            ui_sprite_queue_add(&s, &g_res_cockpit, 6, 5, p->side, 0);
        }
    }
    ui_update_stone_effects(&g_hud_state.panel[0]);
    ui_update_stone_effects(&g_hud_state.panel[1]);
}

void ui_draw_hud_noop_stub_a(void)
{
}

void ui_update_hud_indicators(void)
{
    UiSprite s;
    HudWinsView *w;
    float step;
    int i;
    int j;
    unsigned int k;

    for (i = 0; i < 2; i++) {
        w = &g_hud_state.wins[i];
        if ((w->wins = g_player_win_records[i].wins) != w->wins_shown && w->busy == 0) {
            w->busy = 1;
            w->side = i;
            w->step = 0;
            w->active = 1;
            for (k = 0; k < 5; k++) {
                if (g_player_win_records[i].kind[g_player_win_records[i].wins - 1] ==
                    k_hud_win_mark_kinds[k]) {
                    break;
                }
            }
            w->icon = k;
        }
    }
    for (i = 0; i < 2; i++) {
        w = &g_hud_state.wins[i];
        if (w->active != 0) {
            switch (w->step) {
            case 0:
                w->step++;
                w->scale = 10.0f;
                w->y = 120.0f;
                w->timer = k_hud_win_mark_times[w->icon];
                if (w->side == 0) {
                    w->x = 100.0f;
                    w->dx = ((float)w->wins_shown * 40.0f - w->x + 28.0f) / 20.0f;
                } else {
                    w->x = 540.0f;
                    w->dx = (-((float)w->wins_shown * 40.0f) - w->x + 612.0f) / 20.0f;
                }
                w->dy = (120.0f - w->y) / 20.0f;
                break;
            case 1:
                if (g_game_work.paused == 0 && --w->timer == 0) {
                    w->step++;
                    w->timer = 1;
                    w->visible = 1;
                }
                break;
            case 2:
                if (g_game_work.paused == 0 && --w->timer == 0) {
                    w->step++;
                    w->timer = 20;
                }
                break;
            case 3:
                if (g_game_work.paused == 0) {
                    w->x += w->dx;
                    w->scale -= 0.45f;
                    if (--w->timer == 0) {
                        w->timer = 12;
                        w->step++;
                    }
                }
                break;
            case 4:
                if (g_game_work.paused == 0) {
                    w->scale += k_hud_win_mark_scales[12 - w->timer];
                    if (--w->timer == 0) {
                        w->step++;
                    }
                }
                break;
            case 5:
                w->wins_shown = w->wins;
                w->visible = 0;
                break;
            }
        }
        if (w->visible) {
            s.rot = w->rot;
            s.alpha = 1.0f;
            s.scale_x = s.scale_y = w->scale * 1.0f;
            s.layer = 10;
            s.x = w->x;
            s.y = w->y + g_hud_state.top;
            s.z = (float)w->side * 0.00099999993f + 1.0f;
            ui_sprite_queue_add(&s, &g_res_cockpit, 5, w->icon, 0, 0);
        }
    }
    s.rot = 0;
    s.alpha = 1.0f;
    step = 40.0f;
    s.scale_x = 1.0f;
    s.scale_y = 1.0f;
    s.layer = 10;
    s.y = g_hud_state.top + 120.0f;
    s.z = 8.0f;
    s.x = 28.0f;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < g_hud_state.wins[i].wins_shown; j++) {
            for (k = 0; k < 5; k++) {
                if (g_player_win_records[i].kind[j] == k_hud_win_mark_kinds[k]) {
                    ui_sprite_queue_add(&s, &g_res_cockpit, 5, k, 0, 0);
                    s.x += step;
                }
            }
        }
        step = -step;
        s.x = 612.0f;
    }
}

void ui_draw_hud_cell_pair(void)
{
    UiSprite s;

    s.x = 0.0f;
    s.y = g_hud_state.top + -6.0f;
    s.z = 7.7999997f;
    s.layer = 5;
    s.scale_x = 1.0f;
    s.scale_y = 1.0f;
    s.rot = 0;
    s.alpha = g_hud_state.alpha[0];
    ui_sprite_queue_add(&s, &g_res_cockpit_faces[g_players[0].chara], 0, 0, 0, 0);
    s.x = 544.0f;
    s.alpha = g_hud_state.alpha[1];
    ui_sprite_queue_add(&s, &g_res_cockpit_faces[g_players[1].chara], 0, 0, 1, 0);
}
