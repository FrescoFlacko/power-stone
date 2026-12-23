/* @unit 0c02d774-0c02d9e0 -extra=a=400 -macsave=1 */
#define OWN_g_player_win_records
#define OWN_g_players
#include "game/globals.h"

extern void *memset(void *, int, unsigned int);
extern void fx_spawn_hud_enable_mover(void);

typedef struct {
    char f0;
    char index;
    char bars[2];
    char pad4[4];
    short hp;
    short hp_display;
    short hp_ref;
    char pade[0xb0 - 0xe];
    short fb0[5];
    char fba[6];
} Gauge;

typedef struct {
    char pad0[3];
    char f3;
    char f4;
    char pad5[36 - 5];
} Win;

typedef struct {
    char enabled;
    char pad1;
    char f2[2];
    float f4[2];
    float fc[2];
    float f14[2];
    char pad1c[0x2c - 0x1c];
    char f2c[2];
    char f2e;
    char pad2f[0x46 - 0x2f];
    char f46;
    char pad47[0x5c - 0x47];
    char f5c[120];
    Gauge gauges[2];
    char f254[0x1e0];
    Win wins[2];
} HudStateView;

extern HudStateView g_hud_state;
extern WinRecord g_player_win_records[2];
extern Fighter g_players[2];

void ui_reset_hud_gauges(void);
void ui_reset_hud_wins(void);

void ui_init_hud(void)
{
    memset(g_hud_state.f2c, 0, 48);
    memset(g_hud_state.f5c, 0, 120);
    memset(g_hud_state.gauges, 0, 0x180);
    memset(g_hud_state.f254, 0, 0x1e0);
    g_hud_state.f2e = 0;
    g_hud_state.f46 = 0;
    g_hud_state.f2[0] = g_hud_state.f2[1] = 40;
    g_hud_state.f14[0] = g_hud_state.f14[1] = 1.0f;
    ui_reset_hud_gauges();
    ui_reset_hud_wins();
    if (g_tv_mode) {
        g_hud_state.f4[0] = 16.0f;
        g_hud_state.f4[1] = -16.0f;
        g_hud_state.fc[0] = 16.0f;
        g_hud_state.fc[1] = -16.0f;
    } else {
        g_hud_state.f4[0] = g_hud_state.f4[1] = 0.0f;
        g_hud_state.fc[0] = g_hud_state.fc[1] = 0.0f;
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

void ui_hud_show_wins(void)
{
    g_hud_wins_shown = 1;
}

void ui_hud_hide_wins(void)
{
    g_hud_wins_shown = 0;
}

char ui_hud_enabled(void)
{
    return g_hud_state.enabled;
}

void ui_reset_hud_wins(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        memset(&g_hud_state.wins[i], 0, 36);
        g_hud_state.wins[i].f3 = g_hud_state.wins[i].f4 = g_player_win_records[i].wins;
    }
}

void ui_reset_hud_gauges(void)
{
    int i;
    int j;
    int n;

    for (i = 0; i < 2; i++) {
        g_hud_state.gauges[i].index = i;
        g_hud_state.gauges[i].hp = g_players[i].hp;
        g_hud_state.gauges[i].hp_display = g_players[i].hp_display;
        if (g_hud_state.gauges[i].hp_ref = g_players[i].hp_ref) {
            g_hud_state.gauges[i].bars[0] = g_hud_state.gauges[i].bars[1] =
                (g_players[i].hp_ref - 1) / 48 + 1;
        } else {
            g_hud_state.gauges[i].bars[1] = 1;
        }
        for (n = 30, j = 0; j < 5; j++, n += 8) {
            g_hud_state.gauges[i].fb0[j] = n;
            g_hud_state.gauges[i].fba[j] = 0;
        }
    }
}
