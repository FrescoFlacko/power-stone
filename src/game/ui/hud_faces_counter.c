/* @unit 0c02ff18-0c03147c @fill 00 -macsave=1 -extra=a=400 */

#define OWN_g_item_state
#define OWN_g_players
#include "game/globals.h"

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
    signed char f1;
    unsigned short f2;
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
#define HIT(n) ((HitCounter *)(g_hit_counter_slots + (signed char)((n)*24)))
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

void ui_draw_hud_faces(void)
{
    UiSprite s;
    int alt;
    int alt2;

    s.rot = 0;
    s.z = 7.29999924f;
    s.y = g_hud_state.layout[0] + 84.0f;
    s.layer = 5;
    s.scale_x = 1.0f;
    s.scale_y = 1.0f;
    s.x = 2.0f;
    s.alpha = g_hud_state.layout[4] * 1.0f;
    alt = 0;
    if (g_players[0].kind == 0 && g_region_variant != 0) {
        alt = 1;
    }
    ui_sprite_queue_add(&s, FACE(g_players[0].kind), 0, alt + 1, 0, 0);
    s.x = 550.0f;
    s.alpha = g_hud_state.layout[5] * 1.0f;
    alt2 = 0;
    if (g_players[1].kind == 0 && g_region_variant != 0) {
        alt2 = 1;
    }
    ui_sprite_queue_add(&s, FACE(g_players[1].kind), 0, alt2 + 1, 0, 0);
}

void ui_hud_slide_text(HudMessage *m)
{
    float cw;
    float x;

    if (m->kind == 2) {
        cw = 32.0f;
    } else {
        cw = 16.0f;
    }
    if (m->side == 0) {
        x = m->x - (-((float)m->t / m->frames) + 1.0f) * (m->x + cw * m->width);
    } else {
        x = -m->x - cw * m->width + (-((float)m->t / m->frames) + 1.0f) * (cw * m->width + m->x) +
            640.0f;
    }
    DRAW_TEXT(m->text, x, m->y, m->kind, m->scale_x, m->scale_y);
}

void ui_draw_hit_counter(signed char slot, signed char steps, float dy)
{
    HitCounter *h;
    signed char tens;
    char *buf;

    h = HIT(slot);
    tens = h->st.count / 10;
    if (slot == 0) {
        h->x = h->st.zoom * 112.0f / steps + -80.0f;
    } else {
        h->x = -(h->st.zoom * 112.0f / steps) + 608.0f;
        if (tens == 0) {
            h->x = h->x + 32.0f;
        }
    }
    if (tens) {
        buf = g_dbg_text_buf;
        sprintf(buf, g_hit_fmt_2d, h->st.count);
        DRAW_TEXT(g_dbg_text_buf, h->x, dy + 208.0f, 4, 1.0f, 1.0f);
        DRAW_TEXT(g_hit_text, h->x + 64.0f, 224.0f - dy, 1, 1.0f, 1.0f);
    } else {
        buf = g_dbg_text_buf;
        sprintf(buf, g_hit_fmt_d, h->st.count);
        DRAW_TEXT(g_dbg_text_buf, h->x, dy + 208.0f, 4, 1.0f, 1.0f);
        DRAW_TEXT(g_hit_text, h->x + 32.0f, 224.0f - dy, 1, 1.0f, 1.0f);
    }
}

void ui_hud_combo_message(signed char slot, signed char frames)
{
    HitCounter *h;
    HudMessage m;

    h = HIT(slot);
    m.side = slot;
    m.frames = frames;
    m.t = h->st.fade;
    m.kind = 1;
    m.x = 40.0f;
    m.y = 224.0f;
    if (h->shown == 0) {
        m.text = TEXT(k_hud_combo_messages, h->st.rating / 2)->text;
        m.width = TEXT(k_hud_combo_messages, h->st.rating / 2)->width;
    } else {
        m.text = TEXT(k_hud_combo_messages_long, h->st.rating)->text;
        m.width = TEXT(k_hud_combo_messages_long, h->st.rating)->width;
    }
    m.scale_x = 1.0f;
    m.scale_y = 1.0f;
    ui_hud_slide_text(&m);
}

void ui_hit_counter_calc_rating(signed char slot)
{
    HitCounter *h;
    HitState *st;

    h = HIT(slot);
    st = &h->st;
    st->rating = st->count - 4;
    if (h->st.rating < 0) {
        h->st.rating = 99;
    } else if (h->st.rating > 12) {
        h->st.rating = 12;
    }
}

void ui_hit_counter_play_voice(signed char slot)
{
    HitCounter *h;

    h = HIT(slot);
    if (h->st.rating == 99) {
        return;
    }
    if (slot == 0) {
        snd_play_se_indexed(h->st.rating / 2 + 11);
    } else {
        snd_play_se_indexed(h->st.rating / 2 + 33);
    }
}

void ui_hit_counter_show_message(signed char slot, signed char frames)
{
    HitCounter *h;

    h = HIT(slot);
    h->st.rating = 14;
    ui_hud_combo_message(slot, frames);
}

void ui_update_hit_counter(void)
{
    signed char i;
    HitCounter *h;
    HitState *st;

    if (game_is_battle_active() == 0) {
        return;
    }
    for (i = 0; i < 2; i++) {
        h = &g_hud_state.hit[i];

        switch (h->mode) {
        case 0:
            if (g_players[i].combo_count >= 2) {
                h->mode = 2;
                h->step = 0;
                h->shown = 0;
                h->st.count = g_players[i].combo_count;
                h->restart = 0;
                break;
            } else if (g_players[i].combo_flag) {
                h->mode = 3;
                h->step = 0;
                break;
            }
            break;
        case 2:
            if (g_players[i].combo_count < 2) {
                h->restart = 1;
            }
            if (g_players[i].combo_count && h->restart) {
                if (g_players[i].combo_count <= 1) {
                    h->mode = 0;
                    return;
                }
                h->step = 0;
                h->st.count = g_players[i].combo_count;
                h->restart = 0;
            }
            switch (h->step) {
            case 0:
                h->step++;
                h->st.zoom = 0;
                h->timer = 30;
            case 1:
                if (!g_game_work.paused) {
                    h->st.zoom++;
                }
                if (h->st.zoom >= 10) {
                    h->step++;
                    h->timer = 30;
                }
                if (!g_players[i].combo_count) {
                    if (g_game_work.paused) {
                        h->timer++;
                    }
                    if (--h->timer == 0) {
                        ui_hit_counter_calc_rating(i);
                        if (h->st.rating != 99) {
                            h->step = 5;
                            h->st.fade = 0;
                        } else {
                            h->step = 9;
                        }
                    }
                } else {
                    h->st.count = g_players[i].combo_count;
                }
                ui_draw_hit_counter(i, 8, 0.0f);
                break;
            case 2:
                if (!g_game_work.paused) {
                    h->st.zoom--;
                }
                if (h->st.zoom <= 8) {
                    h->step++;
                    h->timer = 30;
                }
                if (!g_players[i].combo_count) {
                    if (g_game_work.paused) {
                        h->timer++;
                    }
                    if (--h->timer == 0) {
                        ui_hit_counter_calc_rating(i);
                        if (h->st.rating != 99) {
                            h->step = 5;
                            h->st.fade = 0;
                        } else {
                            h->step = 9;
                        }
                    }
                } else {
                    h->st.count = g_players[i].combo_count;
                }
                ui_draw_hit_counter(i, 8, 0.0f);
                break;
            case 3:
                if (!g_players[i].combo_count) {
                    if (g_game_work.paused) {
                        h->timer++;
                    }
                    if (--h->timer == 0) {
                        ui_hit_counter_calc_rating(i);
                        if (h->st.rating != 99) {
                            h->step = 5;
                            h->st.fade = 0;
                        } else {
                            h->step = 9;
                            h->st.zoom = 8;
                        }
                    }
                } else if (h->st.count != g_players[i].combo_count) {
                    h->st.count = g_players[i].combo_count;
                    h->st.rating = 11;
                    h->step = 4;
                }
                ui_draw_hit_counter(i, 8, 0.0f);
                break;
            case 4:
                if (!g_game_work.paused) {
                    h->st.rating--;
                }
                if (h->st.rating == 0) {
                    h->step = 3;
                    h->timer = 30;
                }
                ui_draw_hit_counter(i, 8, k_hud_hit_counter_offsets[h->st.rating]);
                break;
            case 5:
                if (!g_game_work.paused) {
                    h->st.fade++;
                }
                if (h->st.fade >= 10) {
                    h->step++;
                    ui_hit_counter_play_voice(i);
                }
                ui_hud_combo_message(i, 8);
                break;
            case 6:
                if (!g_game_work.paused) {
                    h->st.fade--;
                }
                if (h->st.fade <= 8) {
                    h->step++;
                    h->timer = 30;
                }
                ui_hud_combo_message(i, 8);
                break;
            case 7:
                ui_hud_combo_message(i, 8);
                if (!g_game_work.paused) {
                    h->timer--;
                }
                if (h->timer == 0) {
                    h->step++;
                    h->st.zoom = 0;
                    h->st.fade = 8;
                }
                break;
            case 8:
                if (h->st.fade) {
                    if (!g_game_work.paused) {
                        h->st.fade--;
                    }
                }
                st = &h->st;
                if (st->zoom == 0 && st->fade == 0) {
                    h->mode = 0;
                    h->step = 0;
                }
                ui_hud_combo_message(i, 8);
                break;
            default:
                if (!g_game_work.paused) {
                    h->st.zoom--;
                }
                if (h->st.zoom != 0) {
                    h->mode = 0;
                    h->step = 0;
                }
                ui_draw_hit_counter(i, 8, 0.0f);
                break;
            }
            break;
        case 3:
            if (g_players[i].combo_count) {
                h->mode = 0;
                g_players[i].combo_flag = 0;
                return;
            }
            switch (h->step) {
            case 0:
                h->step++;
                h->st.fade = 0;
                break;
            case 1:
                if (!g_game_work.paused) {
                    h->st.fade++;
                }
                if (h->st.fade >= 10) {
                    h->step++;
                }
                ui_hit_counter_show_message(i, 8);
                break;
            case 2:
                if (!g_game_work.paused) {
                    h->st.fade--;
                }
                if (h->st.fade <= 8) {
                    h->step++;
                    h->timer = 30;
                }
                ui_hit_counter_show_message(i, 8);
                break;
            case 3:
                if (!g_game_work.paused) {
                    h->timer--;
                }
                if (h->timer == 0) {
                    h->step++;
                    h->st.fade = 8;
                }
                ui_hit_counter_show_message(i, 8);
                break;
            case 4:
                if (!g_game_work.paused) {
                    h->st.fade--;
                }
                if (h->st.fade == 0) {
                    h->mode = 0;
                    h->step = 0;
                    g_players[i].combo_flag = 0;
                }
                ui_hit_counter_show_message(i, 8);
                break;
            }
            break;
        default:
            h->mode = 0;
            h->step = 0;
            break;
        }
    }
}

void ui_draw_hud_noop_stub_b(void)
{
}

#ifdef PS1_DC_PORT
extern int dc_port_wide; /* dc/port/dc_port.c */
extern float dc_port_unsqueeze_x(float x, int wide);
extern float dc_port_unsqueeze_width(float width, int wide);
#endif

void ui_project_fighter_to_screen(signed char slot, Vec2 *out)
{
    Vec3 pos;
    Vec4 q;

    thunk_math_mat_get_translate((Joint *)g_players[slot].skel[g_players[slot].power_form][11],
                                 &pos);
    nlPushMatrix(0);
    nlSelectMatrixStack(2);
    nlCalcPoint(&pos, &pos);
    nlSelectMatrixStack(3);
    nlCalcPoint44(&pos, &q);
    nlSelectMatrixStack(1);
    nlPopMatrix(1);
    out->x = (q.x / q.w + 1.0f) / 2.0f * 640.0f;
    out->y = -((q.y / q.w + 1.0f) / 2.0f * 480.0f) + 480.0f;
#ifdef PS1_DC_PORT
    out->x = dc_port_unsqueeze_x(out->x, dc_port_wide); /* compared with HUD layout columns */
#endif
}

void ui_update_hud_transparency(void)
{
    Vec2 p0, p1;
    HudStateView *h = &g_hud_state;

    ui_project_fighter_to_screen(g_players[0].slot, &p0);
    ui_project_fighter_to_screen(g_players[1].slot, &p1);
    if ((p0.x <= 200.0f && p0.y <= h->layout[0] + 100.0f) ||
        (p1.x <= 200.0f && p1.y <= h->layout[0] + 100.0f)) {
        if (h->x2 > 0) {
            h->x2--;
        }
    } else if ((float)h->x2 < 40.0f) {
        h->x2++;
    }
    h->layout[4] = (float)h->x2 / 80.0f + 0.5f;
    if ((p0.x >= 440.0f && p0.y <= h->layout[0] + 100.0f) ||
        (p1.x >= 440.0f && p1.y <= h->layout[0] + 100.0f)) {
        if (h->x3 > 0) {
            h->x3--;
        }
    } else if ((float)h->x3 < 40.0f) {
        h->x3++;
    }
    h->layout[5] = (float)h->x3 / 80.0f + 0.5f;
}

void ui_project_world_to_screen(Vec3 *out, Vec3 *world, float *scale, float height)
{
    Vec4 q;
    Vec4 q_up;
    Vec3 p;
    Vec3 up;

    nlPushMatrix(0);
    nlSelectMatrixStack(2);
    nlCalcPoint(world, &p);
    up = p;
    up.x += 1.0f * height;
    nlSelectMatrixStack(3);
    nlCalcPoint44(&p, &q);
    nlCalcPoint44(&up, &q_up);
    nlSelectMatrixStack(1);
    nlPopMatrix(1);
    out->x = (q.x / q.w + 1.0f) / 2.0f * 640.0f;
    out->y = -((q.y / q.w + 1.0f) / 2.0f * 480.0f) + 480.0f;
    out->z = 3.0f;
    *scale = (q_up.x / q_up.w + 1.0f) / 2.0f * 640.0f - out->x;
#ifdef PS1_DC_PORT
    out->x = dc_port_unsqueeze_x(out->x, dc_port_wide); /* drawn as a 2D sprite, which narrows it */
    *scale = dc_port_unsqueeze_width(*scale, dc_port_wide);
#endif
}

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

void ui_draw_digit_string(Vec3 *pos, float scale, char *text)
{
    UiSprite s;
    float k = 1.0f;
    char c;

    s.rot = 0;
    s.alpha = k;
    s.scale_x = scale * k;
    s.scale_y = scale * k;
    s.layer = 10;
    (*(Vec3 *)&s.x) = *pos;
    s.z = 9.0f;
    while ((c = *text++) != 0) {
        if (c >= '0' && c <= '3') {
            c -= '0';
            ui_sprite_queue_add(&s, &g_res_font_model, 2, c, 0, 0);
            s.x += scale * 32.0f;
        }
        if (c >= '4' && c <= '9') {
            c -= '0';
            ui_sprite_queue_add(&s, &g_res_font_model, 3, c, 0, 0);
            s.x += scale * 16.0f;
        }
    }
}

void ui_draw_world_number(Vec3 *pos, unsigned short kind, unsigned short count)
{
    Vec3 screen;
    UiSprite s;
    char text[8];
    float scale;
    float c, ratio;
    int i, secs;

    if (game_is_battle_active() == 0) {
        return;
    }
    screen = *pos;
    ui_project_world_to_screen(&screen, &screen, &scale, 1.0f);
    s.scale_x = s.scale_y = scale;
    (*(Vec3 *)&s.x) = screen;
    s.alpha = 1.0f;
    s.layer = 10;
    s.rot = 0;
    s.z = 9.0f;
    switch (kind) {
    case 0:
        s.rot += 0x4000;
        s.x -= scale * 30.0f;
        for (i = 0; i < count; i++) {
            ui_sprite_queue_add(&s, &g_res_cockpit, 9, 1, 0, 0);
            s.x += 12.0f * scale;
        }
        break;
    case 2:
        s.x -= scale * 40.0f;
        s.rot += 0x4000;
        for (i = 0; i < count; i++) {
            ui_sprite_queue_add(&s, &g_res_cockpit, 9, 0, 0, 0);
            s.x += 8.0f * scale;
        }
        break;
    case 13:
        s.x -= scale * 40.0f;
        s.rot += 0x4000;
        for (i = 0; i < (count - 1) / 5 + 1; i++) {
            ui_sprite_queue_add(&s, &g_res_cockpit, 9, 0, 0, 0);
            s.x += 8.0f * scale;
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
        s.x -= scale * 26.0f;
        s.layer = 9;
        ui_sprite_queue_add(&s, &g_res_cockpit, 9, 2, 1, 0);
        s.layer = 11;
        s.x += 52.0f * scale;
        ui_sprite_queue_add(&s, &g_res_cockpit, 9, 2, 0, 0);
        s.layer = 9;
        s.x -= scale * 50.0f;
        s.y += scale;
        s.z += 0.01f;
        if (kind == 14) {
            ratio = (float)count / (float)k_item_weapon_timers[kind].f1;
        } else {
            ratio = (float)count / (float)k_item_weapon_timers[kind].f2;
        }
        s.scale_x = scale * ratio * 12.0f;
        ui_sprite_queue_add(&s, &g_res_cockpit, 9, k_hud_world_number_sprites[kind] % 4 * 2 + 3, 0, 0);
        s.z += 0.01f;
        s.scale_x = scale * 12.0f;
        ui_sprite_queue_add(&s, &g_res_cockpit, 9, k_hud_world_number_sprites[kind] % 4 * 2 + 4, 0, 0);
        break;
    }
}

void ui_draw_corner_logo(void)
{
    UiSprite s;

    s.x = 556.0f;
    s.y = 416.0f;
    s.z = 7.0f;
    s.rot = 0;
    s.alpha = 1.0f;
    s.scale_y = 1.0f;
    s.scale_x = 1.0f;
    s.layer = 0x100A;
    ui_sprite_queue_add(&s, &g_res_eyecatch, 1, 0, 0, 0);
}

void ui_update_item_radar(void)
{
    ItemRadar *r;
    UiSprite s;
    GameObject *obj;
    int i, k, quadrant, slot;
    signed char first;

    r = (ItemRadar *)&g_item_radar;
    switch (r->state) {
    case 0:
        r->state++;
        r->timer = 20;
        r->visible = 1;
    case 1:
        if (g_game_paused != 0) {
            r->timer++;
        }
        if (--r->timer == 0) {
            if ((r->visible ^= 1) == 0) {
                r->timer = 10;
            } else {
                r->timer = 20;
                for (i = 0; i < 4; i++) {
                    if (r->count[i] > 1) {
                        if (g_save_options.unlock[5] && g_save_options.option[1]) {
                            r->kind[i] = 0;
                        } else {
                            for (k = 0; k < 3; k++) {
                                r->kind[i] = (r->kind[i] + 1) % 3;
                                if (r->mask[i] & (1 << r->kind[i])) {
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }
        *(int *)r->mask = 0;
        *(int *)r->count = 0;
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
                r->mask[slot] |= 1 << i;
                r->count[slot]++;
            }
        }
        if (g_save_options.unlock[5] && g_save_options.option[1]) {
            r->kind[0] = r->kind[1] = r->kind[2] = r->kind[3] = 0;
        } else {
            for (i = 0; i < 4; i++) {
                first = r->kind[i];
                for (k = 0; k < 3; k++) {
                    if ((r->mask[i] >> k) & 1) {
                        r->kind[i] = k;
                    }
                }
                if (r->count[i] > 1) {
                    r->kind[i] = first;
                }
            }
        }
        if (r->visible != 0) {
            for (i = 0; i < 4; i++) {
                if (r->mask[i] != 0) {
                    s.x = math_cos_angle16(g_cam_records[0].yaw[1]) * k_item_radar_corners[i][0] -
                          math_sin_angle16(g_cam_records[0].yaw[1]) * k_item_radar_corners[i][1] + 320.0f;
                    s.y = math_sin_angle16(g_cam_records[0].yaw[1]) * k_item_radar_corners[i][0] +
                          math_cos_angle16(g_cam_records[0].yaw[1]) * k_item_radar_corners[i][1] +
                          g_item_radar_x + 430.0f;
                    s.z = 8.0f;
                    s.layer = 10;
                    s.alpha = 1.0f;
                    s.rot = 0;
                    s.scale_x = 0.75f;
                    s.scale_y = 0.75f;
                    ui_sprite_queue_add(&s, &g_res_cockpit, 2, r->kind[i] + 13, 0, 0);
                }
            }
        }
        break;
    }
}

void ui_draw_no_intro_bar(void)
{
    UiSprite s;

    if (g_hud_full_on == 0) {
        return;
    }
    s.x = 320.0f;
    s.y = 0.0f;
    s.z = 8.19999886f;
    s.rot = 0;
    s.alpha = 1.0f;
    s.scale_x = 0.5f;
    s.scale_y = 15.0f;
    s.layer = 6;
    ui_sprite_queue_add(&s, &g_res_cockpit, 13, 0, 0, 0);
}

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
