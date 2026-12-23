/* @unit 0c02f328-0c02ff18 -macsave=1 -extra=a=400 */
/* the two health gauges: rows of bars of 48 hp, the chips and shards that break off them, and their glints */
#define OWN_g_frame_counter
#define OWN_g_players
#include "game/globals.h"

typedef struct {
    signed char active;
    signed char timer; /* 0x01 */
    char p2[2];
    union {
        float alpha; /* 0x04 */
        short clear;
    } u;
    float x; /* 0x08 */
    float y;
    float w; /* 0x10 */
} HudChipView;
typedef struct {
    char p0;
    signed char slot; /* 0x01 */
    signed char segments; /* 0x02 */
    signed char f3;
    char p4[4];
    short hp; /* 0x08 */
    short hp_display; /* 0x0A */
    short hp_ref; /* 0x0C */
    char pe;
    signed char next_chip; /* 0x0F */
    HudChipView chip[8]; /* 0x10 */
    short glint_timer[5]; /* 0xB0 */
    signed char glint_frame[5]; /* 0xBA */
    char pbf;
} HudGaugeView;
typedef struct {
    signed char on;
    signed char side; /* 0x01 */
    signed char step; /* 0x02 */
    signed char bar; /* 0x03 */
    signed char timer; /* 0x04 */
    char p5[3];
    float x; /* 0x08 */
    float y;
    int rot[2];
    float scale; /* 0x18 */
    float dx; /* 0x1C */
    float f20;
    float dy[2];
    int layer; /* 0x2C */
} HudShardView;
typedef struct {
    char p0[4];
    float layout[4];
    float alpha[2]; /* 0x14 */
    char p1c[0xD4 - 0x1C];
    HudGaugeView gauge[2]; /* 0xD4 */
    HudShardView shard[2][5]; /* 0x254 */
} HudStateView;

extern HudStateView g_hud_state;
extern Fighter g_players[2];
extern unsigned int g_frame_counter;
extern void ui_sprite_queue_add(UiSprite *s, ResModel *model, short tex, int frame, char flip,
                                char c6);

/* a mark flashing by fighter `slot`'s gauge while its _71ED is clear */
void ui_draw_mash_prompt(char slot)
{
    UiSprite s;

    if (g_players[slot].cpu_controlled != 0)
        return;
    s.x = 32.0f + (float)slot * 512.0f;
    s.y = 208.0f;
    s.z = 8.0f;
    s.rot = 0;
    s.layer = 5;
    s.alpha = 1.0f;
    s.scale_y = 1.0f;
    s.scale_x = 1.0f;
    ui_sprite_queue_add(&s, &g_res_cockpit, 8, k_hud_mash_prompt_frames[(g_frame_counter & 0xE) >> 2], slot,
                        0);
}

/* a chip is done; a whole bar's chip takes the bar off the gauge and leaves a shard in its place */
void ui_gauge_break_segment(HudChipView *c, HudGaugeView *g)
{
    HudShardView *sh;

    c->active = 0;
    if (c->y == 80.0f) {
        g->segments--;
        sh = &g_hud_state.shard[g->slot][g->segments];
        sh->on = 1;
        sh->side = g->slot;
        sh->step = 0;
        sh->bar = g->segments;
    }
}

/* one gauge from its fighter: hp, the full gauge growing (all bars again) or shrinking (chips break off), the chips drawn */
void ui_update_gauge(HudGaugeView *g)
{
    UiSprite s;
    HudChipView *c;
    int i, k, bars;
    short lost, rest, end;

    g->hp = g_players[g->slot].hp;
    g->hp_display = g_players[g->slot].hp_display;
    if (g->hp_ref < g_players[g->slot].hp_ref) {
        g->hp_ref = g_players[g->slot].hp_ref;
        for (i = 0; i < 8; i++)
            g->chip[i].active = 0;
        if (g_players[g->slot].hp_ref > 0) {
            g->segments = (g_players[g->slot].hp_ref - 1) / 48 + 1;
            for (i = 0; i < g->segments; i++)
                g_hud_state.shard[g->slot][i].on = 0;
        } else {
            g->segments = 1;
            g_hud_state.shard[g->slot][0].on = 0;
        }
    }

    lost = g->hp_ref - g_players[g->slot].hp_ref;
    if (lost > 0) {
        rest = g_players[g->slot].hp_ref; /* what is left in its last bar */
        bars = 0;
        while (rest > 48) {
            rest -= 48;
            bars++;
        }
        end = lost + rest;
        for (k = 0; k < 8 && end > 0; k++) {
            c = &g->chip[g->next_chip];
            g->next_chip = (g->next_chip + 1) & 7;
            if (c->active != 0)
                ui_gauge_break_segment(c, g);
            c->active = 1;
            c->u.clear = 0;
            c->timer = 60;
            if (rest > 0 && end < 48) {
                c->w = (float)lost;
                c->y = (float)rest;
            } else if (rest > 0 && end >= 48) {
                c->w = (float)(48 - rest);
                c->y = (float)rest;
            } else {
                if (end < 48)
                    c->w = (float)end;
                else
                    c->w = 48.0f;
                c->y = 0.0f;
            }
            c->y = -c->y + 80.0f;
            if (g->slot == 0)
                c->x = (float)bars * 24.0f + 83.5f;
            else
                c->x = 556.5f - (float)bars * 24.0f;
            rest -= 48;
            end -= 48;
            bars++;
        }
    }

    g->hp_ref = g_players[g->slot].hp_ref;
    for (i = 0; i < 8; i++) {
        c = &g->chip[i];
        if (c->active == 0)
            continue;
        if (c->timer > 40)
            c->u.alpha = 1.0f;
        else
            c->u.alpha = (float)c->timer / 40.0f;
        s.rot = 0;
        s.scale_y = c->w;
        s.scale_x = 13.0f;
        s.x = c->x;
        s.y = c->y + g_hud_state.layout[0];
        s.z = 7.6f;
        s.layer = 14;
        s.alpha = c->u.alpha * g_hud_state.alpha[g->slot];
        ui_sprite_queue_add(&s, &g_res_cockpit, 3, 2, g->slot, 0);
        if (g_game_paused != 0)
            c->timer++;
        if (--c->timer == 0)
            ui_gauge_break_segment(c, g);
    }
}

/* the shards: placed over their bar, they turn a quarter, then fall and shrink. The first bar's waits for the KO. */
void ui_update_gauge_shards(void)
{
    HudShardView *sh;
    int i, k;

    for (i = 0; i < 2; i++) {
        for (k = 0; k < 5; k++) {
            sh = &g_hud_state.shard[i][k];
            if (sh->on)
                switch (sh->step) {
                case 0:
                    if (k == 0 && g_players[i].hp >= 0)
                        break;
                    sh->step++;
                    sh->scale = 1.0f;
                    sh->y = 96.0f;
                    sh->layer = 14;
                    sh->rot[0] = 0;
                    if (sh->side == 0) {
                        sh->x = (float)sh->bar * 24.0f + 84.0f;
                        sh->rot[1] = -1024;
                        sh->dx = +1.0f;
                    } else {
                        sh->x = -((float)sh->bar * 24.0f) + 556.0f;
                        sh->rot[1] = 1024;
                        sh->dx = -1.0f;
                    }
                    /* fall through */
                case 1:
                    sh->rot[0] = (unsigned short)(sh->rot[0] + sh->rot[1]);
                    if (sh->rot[0] >= 0x4000 && sh->rot[0] <= 0xC000) {
                        sh->step++;
                        sh->timer = 8;
                        sh->dy[0] = 4.0f;
                        sh->layer = 10;
                        if (sh->side == 0)
                            sh->x += 40.0f;
                        else
                            sh->x -= 40.0f;
                    }
                    break;
                case 2:
                    sh->rot[0] += sh->rot[1];
                    sh->x += sh->dx;
                    sh->y += sh->dy[0];
                    sh->dy[0] += sh->dy[1];
                    if (--sh->timer <= 8)
                        sh->scale = (float)sh->timer / 8.0f;
                    if (sh->timer == 0)
                        sh->on = 0;
                    break;
                }
        }
    }
}

/* both gauges: the bars (red under the hp), the bars' glints and frames, the shards, and the gauges' end pieces */
void ui_draw_hud_gauges(void)
{
    UiSprite s;
    UiSprite t;
    float step;
    float step2;
    float step_t;
    int n;
    HudShardView *sh;
    short hp;
    short red;
    int i;
    int k;

    ui_update_gauge(&g_hud_state.gauge[0]);
    ui_update_gauge(&g_hud_state.gauge[1]);
    if (g_game_paused == 0)
        ui_update_gauge_shards();

    /* the bars: 48 hp each, from the face outward */
    step = 24.0f;
    s.rot = 0;
    s.x = 83.5f;
    s.z = 7.6f;
    s.layer = 14;
    s.alpha = g_hud_state.alpha[0] * 1.0f;
    s.scale_x = 13.0f;
    for (i = 0; i < 2; i++) {
        hp = g_players[i].hp;
        red = g_players[i].hp_display;
        while (hp > 0 || red > 0) {
            if (hp >= 48) {
                s.y = g_hud_state.layout[0] + 80.0f;
                s.scale_y = 48.0f;
                ui_sprite_queue_add(&s, &g_res_cockpit, 3, 0, i, 0);
            } else if (hp > 0) {
                s.y = -(float)hp + g_hud_state.layout[0] + 80.0f;
                if (red >= 48)
                    s.scale_y = (float)(48 - hp);
                else
                    s.scale_y = (float)(red - hp);
                ui_sprite_queue_add(&s, &g_res_cockpit, 3, 1, i, 0);
                s.y = g_hud_state.layout[0] + 80.0f;
                s.scale_y = (float)hp;
                ui_sprite_queue_add(&s, &g_res_cockpit, 3, 0, i, 0);
            } else {
                s.y = g_hud_state.layout[0] + 80.0f;
                if (red >= 48)
                    s.scale_y = 48.0f;
                else
                    s.scale_y = (float)red;
                ui_sprite_queue_add(&s, &g_res_cockpit, 3, 1, i, 0);
            }
            s.x += step;
            hp = hp - 48;
            red -= 48;
        }
        s.x = 556.5f;
        s.alpha = g_hud_state.alpha[1] * 1.0f;
        step = -step;
    }

    /* each bar's frame (t) and its glint (s) */
    step_t = step2 = 24.0f;
    t.rot = 0;
    s.rot = 0;
    t.alpha = g_hud_state.alpha[0] * 1.0f;
    s.alpha = t.alpha;
    s.x = 84.0f;
    t.x = 83.5f;
    s.y = g_hud_state.layout[0] + 56.0f;
    t.y = g_hud_state.layout[0] + 80.0f;
    s.z = 7.5f;
    t.z = 7.69999981f;
    s.layer = 10;
    t.layer = 14;
    s.scale_x = 1.0f;
    t.scale_x = 13.0f;
    s.scale_y = 1.0f;
    t.scale_y = 48.0f;
    for (i = 0; i < 2; i++) {
        n = g_hud_state.gauge[i].segments;
        if (n == 0 && g_players[i].hp == 0)
            n = 1;
        for (k = 0; k < n; k++) {
            if (g_hud_state.gauge[i].glint_timer[k] >= 0) {
                if (g_game_paused != 0)
                    g_hud_state.gauge[i].glint_timer[k]++;
                if (--g_hud_state.gauge[i].glint_timer[k] == 0) {
                    if ((g_hud_state.gauge[i].glint_frame[k] =
                             (g_hud_state.gauge[i].glint_frame[k] + 1) % 5) == 0)
                        g_hud_state.gauge[i].glint_timer[k] = -1;
                    else
                        g_hud_state.gauge[i].glint_timer[k] = 4;
                }
            }
            if (g_hud_state.gauge[i].glint_frame[k] == 0) {
                s.rot = 0;
                ui_sprite_queue_add(&s, &g_res_cockpit, 2, 0, i, 0);
            } else {
                s.rot = 0xC000;
                ui_sprite_queue_add(&s, &g_res_cockpit, 7, g_hud_state.gauge[i].glint_frame[k] - 1,
                                    i, 0);
            }
            ui_sprite_queue_add(&t, &g_res_cockpit, 3, 3, i, 0);
            s.x += step2;
            t.x += step_t;
        }
        s.x = 556.0f;
        t.x = 556.5f;
        t.alpha = g_hud_state.alpha[1] * 1.0f;
        s.alpha = t.alpha;
        step2 = -step2;
        step_t = -step_t;
    }

    /* the shards (the first bar's only after the KO) */
    s.z = 7.5f;
    s.alpha = 1.0f;
    for (i = 0; i < 2; i++) {
        for (k = 0; k < 5; k++) {
            sh = &g_hud_state.shard[i][k];
            if (sh->on && (k != 0 || g_players[i].hp < 0)) {
                s.x = sh->x;
                s.y = sh->y + g_hud_state.layout[0];
                s.rot = sh->rot[0];
                s.scale_y = sh->scale * 1.0f;
                s.scale_x = s.scale_y;
                s.layer = sh->layer;
                ui_sprite_queue_add(&s, &g_res_cockpit, 2, 0, i, 0);
            }
        }
    }

    /* the gauges' ends: the face frames and the caps, the right ones mirrored */
    s.x = 0.0f;
    s.y = g_hud_state.layout[0] + 75.0f;
    s.z = 7.39999962f;
    s.layer = 5;
    s.rot = 0;
    s.alpha = 1.0f;
    s.scale_x = 1.0f;
    s.scale_y = 1.0f;
    ui_sprite_queue_add(&s, &g_res_cockpit, 2, 1, 0, 0);
    s.x = 552.0f;
    ui_sprite_queue_add(&s, &g_res_cockpit, 2, 1, 1, 0);
    s.x = 88.0f;
    s.z = 7.69999981f;
    s.scale_x = 1.0f;
    s.scale_y = 1.0f;
    ui_sprite_queue_add(&s, &g_res_cockpit, 2, 2, 0, 0);
    s.x = 416.0f;
    ui_sprite_queue_add(&s, &g_res_cockpit, 2, 2, 1, 0);
}
