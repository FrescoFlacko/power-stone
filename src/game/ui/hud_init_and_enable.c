/* @unit 0c02d774-0c02d9e0 -extra=a=400 -macsave=1 */
/* Resets the HUD's gauges and win marks, and switches the HUD on and off */
#define OWN_g_player_win_records
#define OWN_g_players
#include "game/globals.h"

extern void *memset(void *, int, unsigned int);
extern void fx_spawn_hud_enable_mover(void);

typedef struct {
    char f0;
    char slot;
    char segments[2];
    char pad4[4];
    short hp;
    short hp_display;
    short hp_ref;
    char pade[0xb0 - 0xe];
    short glint_timer[5];
    char glint_frame[6];
} Gauge;

typedef struct {
    char pad0[3];
    char wins;
    char wins_shown;
    char pad5[36 - 5];
} Win;

typedef struct {
    char enabled;
    char pad1;
    char edge[2];
    float layout_a[2];
    float layout_b[2];
    float layout_scale[2];
    char pad1c[0x2c - 0x1c];
    char hit[2];
    char hit_shown_a;
    char pad2f[0x46 - 0x2f];
    char hit_shown_b;
    char pad47[0x5c - 0x47];
    char panel[120];
    Gauge gauges[2];
    char shard[0x1e0];
    Win wins[2];
} HudStateView;

extern HudStateView g_hud_state;
extern WinRecord g_player_win_records[2];
extern Fighter g_players[2];

void ui_reset_hud_gauges(void);
void ui_reset_hud_wins(void);

void ui_init_hud(void)
{
    memset(g_hud_state.hit, 0, 48);
    memset(g_hud_state.panel, 0, 120);
    memset(g_hud_state.gauges, 0, 0x180);
    memset(g_hud_state.shard, 0, 0x1e0);
    g_hud_state.hit_shown_a = 0;
    g_hud_state.hit_shown_b = 0;
    g_hud_state.edge[0] = g_hud_state.edge[1] = 40;
    g_hud_state.layout_scale[0] = g_hud_state.layout_scale[1] = 1.0f;
    ui_reset_hud_gauges();
    ui_reset_hud_wins();
    if (g_tv_mode) {
        g_hud_state.layout_a[0] = 16.0f;
        g_hud_state.layout_a[1] = -16.0f;
        g_hud_state.layout_b[0] = 16.0f;
        g_hud_state.layout_b[1] = -16.0f;
    } else {
        g_hud_state.layout_a[0] = g_hud_state.layout_a[1] = 0.0f;
        g_hud_state.layout_b[0] = g_hud_state.layout_b[1] = 0.0f;
    }
    memset(g_item_radar, 0, 20);
}

void ui_enable_hud(void)
{
    g_hud_state.enabled = 1;
    if (!g_hud_full_on) {
        fx_spawn_hud_enable_mover();
    }
}

void ui_disable_hud(void)
{
    g_hud_state.enabled = 0;
}

/* Turns the win marks on */
void ui_hud_show_wins(void)
{
    g_hud_wins_shown = 1;
}

/* Turns the win marks off */
void ui_hud_hide_wins(void)
{
    g_hud_wins_shown = 0;
}

char ui_hud_enabled(void)
{
    return g_hud_state.enabled;
}

/* Both players' win marks start from their win counts */
void ui_reset_hud_wins(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        memset(&g_hud_state.wins[i], 0, 36);
        g_hud_state.wins[i].wins = g_hud_state.wins[i].wins_shown = g_player_win_records[i].wins;
    }
}

/* Both health gauges from the fighters: hp, full hp and its bars of 48 */
void ui_reset_hud_gauges(void)
{
    int i;
    int j;
    int delay;

    for (i = 0; i < 2; i++) {
        g_hud_state.gauges[i].slot = i;
        g_hud_state.gauges[i].hp = g_players[i].hp;
        g_hud_state.gauges[i].hp_display = g_players[i].hp_display;
        if (g_hud_state.gauges[i].hp_ref = g_players[i].hp_ref) {
            g_hud_state.gauges[i].segments[0] = g_hud_state.gauges[i].segments[1] =
                (g_players[i].hp_ref - 1) / 48 + 1;
        } else {
            g_hud_state.gauges[i].segments[1] = 1;
        }
        for (delay = 30, j = 0; j < 5; j++, delay += 8) {
            g_hud_state.gauges[i].glint_timer[j] = delay;
            g_hud_state.gauges[i].glint_frame[j] = 0;
        }
    }
}
