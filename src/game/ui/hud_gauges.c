/* @unit 0c02f328-0c02ff18 -macsave=1 -extra=a=400 */
/* the two health gauges: rows of bars of 48 hp, the chips and shards that break off them, and their glints */
#define OWN_g_frame_counter
#define OWN_g_players
#include "game/globals.h"
#include "../include/ps1_constants.h"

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

/* Flashes the button-mash prompt beside the gauge of fighter `slot`, unless the computer controls
   the fighter (cpu_controlled) */
void ui_draw_mash_prompt(char slot)
{
    UiSprite sprite;

    if (g_players[slot].cpu_controlled != 0)
        return;
    sprite.x = 32.0f + (float)slot * 512.0f;
    sprite.y = 208.0f;
    sprite.z = 8.0f;
    sprite.rot = 0;
    sprite.layer = 5;
    sprite.alpha = 1.0f;
    sprite.scale_y = 1.0f;
    sprite.scale_x = 1.0f;
    ui_sprite_queue_add(&sprite, &g_res_cockpit, 8,
                        k_hud_mash_prompt_frames[(g_frame_counter & 0xE) >> 2], slot, 0);
}

/* a chip is done; a whole bar's chip takes the bar off the gauge and leaves a shard in its place */
void ui_gauge_break_segment(HudChipView *chip, HudGaugeView *gauge)
{
    HudShardView *shard;

    chip->active = 0;
    if (chip->y == 80.0f) {
        gauge->segments--;
        shard = &g_hud_state.shard[gauge->slot][gauge->segments];
        shard->on = 1;
        shard->side = gauge->slot;
        shard->step = 0;
        shard->bar = gauge->segments;
    }
}

/* one gauge from its fighter: hp, the full gauge growing (all bars again) or shrinking (chips break off), the chips drawn */
void ui_update_gauge(HudGaugeView *gauge)
{
    UiSprite sprite;
    HudChipView *chip;
    int i, k, bars;
    short lost, rest, end;

    gauge->hp = g_players[gauge->slot].hp;
    gauge->hp_display = g_players[gauge->slot].hp_display;
    if (gauge->hp_ref < g_players[gauge->slot].hp_ref) {
        gauge->hp_ref = g_players[gauge->slot].hp_ref;
        for (i = 0; i < 8; i++)
            gauge->chip[i].active = 0;
        if (g_players[gauge->slot].hp_ref > 0) {
            gauge->segments = (g_players[gauge->slot].hp_ref - 1) / 48 + 1;
            for (i = 0; i < gauge->segments; i++)
                g_hud_state.shard[gauge->slot][i].on = 0;
        } else {
            gauge->segments = 1;
            g_hud_state.shard[gauge->slot][0].on = 0;
        }
    }

    lost = gauge->hp_ref - g_players[gauge->slot].hp_ref;
    if (lost > 0) {
        rest = g_players[gauge->slot].hp_ref; /* what is left in its last bar */
        bars = 0;
        while (rest > 48) {
            rest -= 48;
            bars++;
        }
        end = lost + rest;
        for (k = 0; k < 8 && end > 0; k++) {
            chip = &gauge->chip[gauge->next_chip];
            gauge->next_chip = (gauge->next_chip + 1) & 7;
            if (chip->active != 0)
                ui_gauge_break_segment(chip, gauge);
            chip->active = 1;
            chip->u.clear = 0;
            chip->timer = 60;
            if (rest > 0 && end < 48) {
                chip->w = (float)lost;
                chip->y = (float)rest;
            } else if (rest > 0 && end >= 48) {
                chip->w = (float)(48 - rest);
                chip->y = (float)rest;
            } else {
                if (end < 48)
                    chip->w = (float)end;
                else
                    chip->w = 48.0f;
                chip->y = 0.0f;
            }
            chip->y = -chip->y + 80.0f;
            if (gauge->slot == 0)
                chip->x = (float)bars * 24.0f + 83.5f;
            else
                chip->x = 556.5f - (float)bars * 24.0f;
            rest -= 48;
            end -= 48;
            bars++;
        }
    }

    gauge->hp_ref = g_players[gauge->slot].hp_ref;
    for (i = 0; i < 8; i++) {
        chip = &gauge->chip[i];
        if (chip->active == 0)
            continue;
        if (chip->timer > 40)
            chip->u.alpha = 1.0f;
        else
            chip->u.alpha = (float)chip->timer / 40.0f;
        sprite.rot = 0;
        sprite.scale_y = chip->w;
        sprite.scale_x = 13.0f;
        sprite.x = chip->x;
        sprite.y = chip->y + g_hud_state.layout[0];
        sprite.z = 7.6f;
        sprite.layer = 14;
        sprite.alpha = chip->u.alpha * g_hud_state.alpha[gauge->slot];
        ui_sprite_queue_add(&sprite, &g_res_cockpit, 3, 2, gauge->slot, 0);
        if (g_game_paused != 0)
            chip->timer++;
        if (--chip->timer == 0)
            ui_gauge_break_segment(chip, gauge);
    }
}

/* the shards: placed over their bar, they turn a quarter, then fall and shrink. The first bar's waits for the KO. */
void ui_update_gauge_shards(void)
{
    HudShardView *shard;
    int i, k;

    for (i = 0; i < 2; i++) {
        for (k = 0; k < 5; k++) {
            shard = &g_hud_state.shard[i][k];
            if (shard->on)
                switch (shard->step) {
                case 0:
                    if (k == 0 && g_players[i].hp >= 0)
                        break;
                    shard->step++;
                    shard->scale = 1.0f;
                    shard->y = 96.0f;
                    shard->layer = 14;
                    shard->rot[0] = 0;
                    if (shard->side == 0) {
                        shard->x = (float)shard->bar * 24.0f + 84.0f;
                        shard->rot[1] = -1024;
                        shard->dx = +1.0f;
                    } else {
                        shard->x = -((float)shard->bar * 24.0f) + 556.0f;
                        shard->rot[1] = 1024;
                        shard->dx = -1.0f;
                    }
                    /* fall through */
                case 1:
                    shard->rot[0] = (unsigned short)(shard->rot[0] + shard->rot[1]);
                    if (shard->rot[0] >= ANGLE_90 && shard->rot[0] <= ANGLE_270) {
                        shard->step++;
                        shard->timer = 8;
                        shard->dy[0] = 4.0f;
                        shard->layer = 10;
                        if (shard->side == 0)
                            shard->x += 40.0f;
                        else
                            shard->x -= 40.0f;
                    }
                    break;
                case 2:
                    shard->rot[0] += shard->rot[1];
                    shard->x += shard->dx;
                    shard->y += shard->dy[0];
                    shard->dy[0] += shard->dy[1];
                    if (--shard->timer <= 8)
                        shard->scale = (float)shard->timer / 8.0f;
                    if (shard->timer == 0)
                        shard->on = 0;
                    break;
                }
        }
    }
}

/* both gauges: the bars (red under the hp), the bars' glints and frames, the shards, and the gauges' end pieces */
void ui_draw_hud_gauges(void)
{
    UiSprite sprite;
    UiSprite frame;
    float step;
    float step2;
    float step_t;
    int count;
    HudShardView *shard;
    short health;
    short red;
    int i;
    int k;

    ui_update_gauge(&g_hud_state.gauge[0]);
    ui_update_gauge(&g_hud_state.gauge[1]);
    if (g_game_paused == 0)
        ui_update_gauge_shards();

    /* the bars: 48 hp each, from the face outward */
    step = 24.0f;
    sprite.rot = 0;
    sprite.x = 83.5f;
    sprite.z = 7.6f;
    sprite.layer = 14;
    sprite.alpha = g_hud_state.alpha[0] * 1.0f;
    sprite.scale_x = 13.0f;
    for (i = 0; i < 2; i++) {
        health = g_players[i].hp;
        red = g_players[i].hp_display;
        while (health > 0 || red > 0) {
            if (health >= 48) {
                sprite.y = g_hud_state.layout[0] + 80.0f;
                sprite.scale_y = 48.0f;
                ui_sprite_queue_add(&sprite, &g_res_cockpit, 3, 0, i, 0);
            } else if (health > 0) {
                sprite.y = -(float)health + g_hud_state.layout[0] + 80.0f;
                if (red >= 48)
                    sprite.scale_y = (float)(48 - health);
                else
                    sprite.scale_y = (float)(red - health);
                ui_sprite_queue_add(&sprite, &g_res_cockpit, 3, 1, i, 0);
                sprite.y = g_hud_state.layout[0] + 80.0f;
                sprite.scale_y = (float)health;
                ui_sprite_queue_add(&sprite, &g_res_cockpit, 3, 0, i, 0);
            } else {
                sprite.y = g_hud_state.layout[0] + 80.0f;
                if (red >= 48)
                    sprite.scale_y = 48.0f;
                else
                    sprite.scale_y = (float)red;
                ui_sprite_queue_add(&sprite, &g_res_cockpit, 3, 1, i, 0);
            }
            sprite.x += step;
            health = health - 48;
            red -= 48;
        }
        sprite.x = 556.5f;
        sprite.alpha = g_hud_state.alpha[1] * 1.0f;
        step = -step;
    }

    /* each bar's frame and its glint (sprite) */
    step_t = step2 = 24.0f;
    frame.rot = 0;
    sprite.rot = 0;
    frame.alpha = g_hud_state.alpha[0] * 1.0f;
    sprite.alpha = frame.alpha;
    sprite.x = 84.0f;
    frame.x = 83.5f;
    sprite.y = g_hud_state.layout[0] + 56.0f;
    frame.y = g_hud_state.layout[0] + 80.0f;
    sprite.z = 7.5f;
    frame.z = 7.69999981f;
    sprite.layer = 10;
    frame.layer = 14;
    sprite.scale_x = 1.0f;
    frame.scale_x = 13.0f;
    sprite.scale_y = 1.0f;
    frame.scale_y = 48.0f;
    for (i = 0; i < 2; i++) {
        count = g_hud_state.gauge[i].segments;
        if (count == 0 && g_players[i].hp == 0)
            count = 1;
        for (k = 0; k < count; k++) {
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
                sprite.rot = 0;
                ui_sprite_queue_add(&sprite, &g_res_cockpit, 2, 0, i, 0);
            } else {
                sprite.rot = ANGLE_270;
                ui_sprite_queue_add(&sprite, &g_res_cockpit, 7,
                                    g_hud_state.gauge[i].glint_frame[k] - 1, i, 0);
            }
            ui_sprite_queue_add(&frame, &g_res_cockpit, 3, 3, i, 0);
            sprite.x += step2;
            frame.x += step_t;
        }
        sprite.x = 556.0f;
        frame.x = 556.5f;
        frame.alpha = g_hud_state.alpha[1] * 1.0f;
        sprite.alpha = frame.alpha;
        step2 = -step2;
        step_t = -step_t;
    }

    /* the shards (the first bar's only after the KO) */
    sprite.z = 7.5f;
    sprite.alpha = 1.0f;
    for (i = 0; i < 2; i++) {
        for (k = 0; k < 5; k++) {
            shard = &g_hud_state.shard[i][k];
            if (shard->on && (k != 0 || g_players[i].hp < 0)) {
                sprite.x = shard->x;
                sprite.y = shard->y + g_hud_state.layout[0];
                sprite.rot = shard->rot[0];
                sprite.scale_y = shard->scale * 1.0f;
                sprite.scale_x = sprite.scale_y;
                sprite.layer = shard->layer;
                ui_sprite_queue_add(&sprite, &g_res_cockpit, 2, 0, i, 0);
            }
        }
    }

    /* the gauges' ends: the face frames and the caps, the right ones mirrored */
    sprite.x = 0.0f;
    sprite.y = g_hud_state.layout[0] + 75.0f;
    sprite.z = 7.39999962f;
    sprite.layer = 5;
    sprite.rot = 0;
    sprite.alpha = 1.0f;
    sprite.scale_x = 1.0f;
    sprite.scale_y = 1.0f;
    ui_sprite_queue_add(&sprite, &g_res_cockpit, 2, 1, 0, 0);
    sprite.x = 552.0f;
    ui_sprite_queue_add(&sprite, &g_res_cockpit, 2, 1, 1, 0);
    sprite.x = 88.0f;
    sprite.z = 7.69999981f;
    sprite.scale_x = 1.0f;
    sprite.scale_y = 1.0f;
    ui_sprite_queue_add(&sprite, &g_res_cockpit, 2, 2, 0, 0);
    sprite.x = 416.0f;
    ui_sprite_queue_add(&sprite, &g_res_cockpit, 2, 2, 1, 0);
}
