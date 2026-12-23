/* @unit 0c053680-0c054114 -macsave=1 -extra=a=400 */
#define OWN_cam_force_mode
#define OWN_g_game_state
#define OWN_g_game_work
#define OWN_g_player_win_records
#define OWN_g_players
#define OWN_pl_change_state
#define OWN_snd_play_char_voice
#define OWN_snd_play_se_indexed
#define OWN_snd_play_side_se
#include "game/globals.h"
#include "game/protos.h"

typedef struct Obj {
    char p00[4];
    unsigned char kind; /* 0x04 */
} Obj;
typedef struct {
    signed char f0, f1, f2, f3;
    char p04[10 - 4];
    short timer[1]; /* 10 */
    char p0c[32 - 12];
    signed char rounds; /* 32 */
    signed char clock[2]; /* 33 */
    signed char winner; /* 35 */
    signed char f36;
    char p25[39 - 37];
    signed char f39[2]; /* 39 */
    char p29[66 - 41];
    signed char f66; /* 66 */
    char p43[2];
    signed char f69; /* 69 */
    signed char f70; /* 70 */
    char f71;
    signed char f72; /* 72 */
    signed char f73; /* 73 */
    char p4a[2];
    signed char f76; /* 76 */
} GameStateView;
extern Fighter g_players[2];
extern GameStateView g_game_state;
extern GameWork g_game_work;
extern WinRecord g_player_win_records[2];
extern ScreenFade g_screen_fade_rgb;
#define RECORD(n) (&g_player_win_records[n])
#define PLAYER(n) (&g_players[n])
extern void snd_play_se_indexed(int n);
extern void snd_play_side_se(int side, int n);
extern void pl_change_state(Fighter *p, int a, int b);
extern void cam_force_mode(signed char a, signed char b, int c);
extern void snd_play_char_voice(Fighter *p, int n);

void game_tick_play_time(void)
{
    int i, h, m, s;

    for (i = 0; i < 2; i++) {
        s = RECORD(i)->time[0][2] + RECORD(i)->time[1][2];
        m = RECORD(i)->time[0][1] + RECORD(i)->time[1][1];
        h = RECORD(i)->time[0][0] + RECORD(i)->time[1][0];
        if (s >= 60) {
            m++;
        }
        if (m >= 60) {
            h++;
        }
        if (h < 60) {
            if (++RECORD(i)->time[1][2] == 60) {
                RECORD(i)->time[1][2] = 0;
                if (++RECORD(i)->time[1][1] == 60) {
                    RECORD(i)->time[1][1] = 0;
                    RECORD(i)->time[1][0]++;
                }
            }
        }
    }
}

void game_add_round_time_to_total(signed char id)
{
    RECORD(id)->time[0][2] += RECORD(id)->time[1][2];
    if (RECORD(id)->time[0][2] >= 60) {
        RECORD(id)->time[0][2] -= 60;
        RECORD(id)->time[0][1]++;
    }
    RECORD(id)->time[0][1] += RECORD(id)->time[1][1];
    if (RECORD(id)->time[0][1] >= 60) {
        RECORD(id)->time[0][1] -= 60;
        RECORD(id)->time[0][0]++;
    }
    RECORD(id)->time[0][0] += RECORD(id)->time[1][0];
    RECORD(id)->time[1][0] = 0;
    RECORD(id)->time[1][1] = 0;
    RECORD(id)->time[1][2] = 0;
}

void game_update_max_combo(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        if (RECORD(i)->max_combo < PLAYER(i)->combo_count) {
            RECORD(i)->max_combo = PLAYER(i)->combo_count;
        }
    }
}

void game_mode3_battle_step(void)
{
    if (g_game_work.f23) {
        g_players[0].hp = g_players[0].hp_display = g_players[0].hp_ref = 240;
        g_players[1].hp = g_players[1].hp_display = g_players[1].hp_ref = 240;
        if (g_game_state.clock[0] <= 0) {
            g_game_state.clock[0] = 1;
        }
    }
    if ((g_game_state.clock[0] <= 0 && g_game_state.clock[1] <= 1) || g_players[0].hp < 0 ||
        g_players[1].hp < 0) {
        g_game_state.f66 = 1;
        g_game_state.f1++;
        g_game_state.f2 = 0;
        game_tick_play_time();
        return;
    } else if (!g_game_state.f76) {
        pl_update_health_bars_both();
        if (g_game_state.clock[0] == 20 && g_game_state.clock[1] == 1) {
            fx_spawn_banner_hurry_up();
        }
        if (g_game_work.f23 == 0 && g_game_work.f38 != 4) {
            if (--g_game_state.clock[1] <= 0) {
                g_game_state.clock[1] = 60;
                g_game_state.clock[0]--;
                if (g_game_state.clock[0] % 5 == 0) {
                    pl_gauge_on_clock_tick();
                }
            }
        }
    }
    game_update_power_form_bgm();
    game_tick_play_time();
    game_update_max_combo();
}

void game_record_round_result(void)
{
    signed char i;

    if (g_players[0].hp < 0 && g_players[1].hp < 0) {
        RECORD(0)->result[RECORD(0)->wins] = 80;
        RECORD(1)->result[RECORD(1)->wins] = 80;
        RECORD(0)->wins++;
        RECORD(1)->wins++;
        g_game_state.f39[0] = 19;
        g_game_state.winner = 0;
    } else if (g_players[0].hp < 0 || g_players[1].hp < 0) {
        i = (g_players[0].hp > g_players[1].hp) ? 0 : 1;
        g_game_state.f39[0] = i + 1;
        if (PLAYER(i)->hp == 240) {
            RECORD(i)->result[RECORD(i)->wins] = 64;
        } else {
            if (((Obj *)PLAYER(1 - i)->recv_rec)->kind == 4 ||
                ((Obj *)PLAYER(1 - i)->recv_rec)->kind == 3) {
                RECORD(i)->result[RECORD(i)->wins] = 48;
            } else {
                RECORD(i)->result[RECORD(i)->wins] = 16;
            }
        }
        RECORD(i)->wins++;
        g_game_state.winner = i;
        PLAYER(i)->hit_on[1] = 127;
    } else if (g_players[0].hp == g_players[1].hp) {
        RECORD(0)->result[RECORD(0)->wins] = 80;
        RECORD(1)->result[RECORD(1)->wins] = 80;
        RECORD(0)->wins++;
        RECORD(1)->wins++;
        g_game_state.winner = 0;
        g_players[0].hit_on[1] = 127;
        g_players[1].hit_on[1] = 127;
        g_game_state.f39[0] = 35;
    } else {
        i = (g_players[0].hp > g_players[1].hp) ? 0 : 1;
        if (PLAYER(i)->hp == 240) {
            RECORD(i)->result[RECORD(i)->wins] = 64;
        } else {
            RECORD(i)->result[RECORD(i)->wins] = 32;
        }
        RECORD(i)->wins++;
        g_game_state.winner = i;
        PLAYER(i)->hit_on[1] = 127;
        g_game_state.f39[0] = i + 33;
    }
}

void game_mode3_finish_round(void)
{
    g_game_state.f1++;
    g_game_state.f2 = 0;
    g_game_state.f36 = 0;
    game_record_round_result();
    if (RECORD(0)->wins >= g_game_state.rounds && RECORD(1)->wins >= g_game_state.rounds) {
        g_game_state.f39[1] = 3;
    } else if (RECORD(0)->wins >= g_game_state.rounds) {
        g_game_state.f39[1] = 1;
    } else if (RECORD(1)->wins >= g_game_state.rounds) {
        g_game_state.f39[1] = 2;
    }
    switch (g_game_state.f39[1]) {
    case 0:
        break;
    case 1:
    case 2:
        g_game_state.winner = g_game_state.f39[1] - 1;
        switch ((unsigned char)g_game_state.f69) {
        case 1:
        case 2:
            if (g_game_state.winner == (unsigned char)g_game_state.f69 - 1) {
                RECORD(g_game_state.winner)->f4d = 0;
                RECORD(g_game_state.winner)->beaten |= 1 << PLAYER(1 - g_game_state.winner)->chara;
                RECORD(g_game_state.winner)->level++;
            } else {
                RECORD((unsigned char)(g_game_state.f69 - 1))->f4e = 1;
            }
            game_add_round_time_to_total(g_game_state.f69 - 1);
            break;
        case 0:
        case 3:
            RECORD(g_game_state.winner)->streak++;
            if (RECORD(g_game_state.winner)->streak > 99) {
                RECORD(g_game_state.winner)->streak = 99;
            }
            RECORD(1 - g_game_state.winner)->f4e = 1;
            break;
        }
        g_game_state.f69 &= g_game_state.f39[1];
        g_game_state.f73 = g_game_state.f72;
        g_game_state.f70 = g_game_state.f72 = g_game_state.f69;
        break;
    case 3:
    case 4:
        switch ((unsigned char)g_game_state.f69) {
        case 1:
        case 2:
            game_add_round_time_to_total(g_game_state.f69 - 1);
            RECORD((unsigned char)(g_game_state.f69 - 1))->f4e = 1;
            break;
        case 0:
        case 3:
            RECORD(0)->f4e = 1;
            RECORD(1)->f4e = 1;
            break;
        }
        g_game_state.f69 &= 0xFC;
        g_game_state.f73 = g_game_state.f72;
        g_game_state.f70 = g_game_state.f72 = g_game_state.f69;
        break;
    }
    if (g_game_work.f36 && (g_game_state.f39[1] & 15)) {
        g_game_state.f73 = g_game_state.f72;
        g_game_state.f69 = g_game_state.f70 = g_game_state.f72 = 0;
    }
}

void game_mode_handler_3(void)
{
    switch (g_game_state.f1) {
    case 0:
        game_mode3_battle_step();
        break;
    case 1:
        game_mode3_finish_round();
        break;
    default:
        g_game_state.f0++;
        g_game_state.f1 = 0;
        g_game_state.f2 = 0;
        g_game_state.f3 = 0;
        g_screen_fade_rgb.mode = 1;
        g_screen_fade_rgb.count = 6;
        break;
    }
}

void game_mode4_protect_winner(void)
{
    switch (g_game_state.f39[0] & 0xF0) {
    case 0x10:
        break;
    case 0:
        switch (g_game_state.f39[0] & 15) {
        case 1:
        case 2:
            PLAYER((g_game_state.f39[0] & 15) - 1)->hit_on[1] = 127;
            break;
        }
        break;
    case 0x20:
        switch (g_game_state.f39[0] & 15) {
        case 1:
        case 2:
            PLAYER((g_game_state.f39[0] & 15) - 1)->hit_on[1] = 127;
            break;
        case 3:
            break;
        }
        break;
    }
}

void game_stage_intro_start(void)
{
    int i, v;
    int k, w, n;
    WinRecord *r;

    g_game_state.f1++;
    g_game_state.f2 = 0;
    switch (g_game_state.f39[0] & 0xF0) {
    case 0:
        g_game_state.timer[0] = 90;
        g_game_state.f76 = 1;
        k = (g_game_state.f39[0] & 15) - 1;
        n = RECORD(k)->wins - 1;
        w = RECORD(k)->result[n];
        if (0U) {
            w = k;
        }
        if (w == 48 || w == 64) {
            snd_play_se_indexed(10);
        } else {
            snd_play_se_indexed(9);
        }
        fx_spawn_banner_ko();
        snd_play_side_se(0, 47);
        snd_play_side_se(0, 48);
        cam_reset_shake(5, 30, 2, 5);
        break;
    case 0x10:
        g_game_state.timer[0] = 90;
        g_game_state.f76 = 1;
        snd_play_se_indexed(9);
        fx_spawn_banner_double_ko();
        snd_play_side_se(0, 47);
        snd_play_side_se(0, 48);
        cam_reset_shake(5, 30, 2, 5);
        break;
    case 0x20:
        g_game_state.timer[0] = 180;
        snd_play_se_indexed(27);
        fx_spawn_banner_time_up();
        break;
    }
    for (i = 0; i < 2; i++) {
        v = PLAYER(i)->state_id;
        if (v == 36 || v == 39 || v == 34) {
            pl_change_state(PLAYER(i), 14, 0);
        }
    }
}

void game_stage_intro_countdown(void)
{
    if (--g_game_state.timer[0] <= 0) {
        g_game_state.f1++;
        g_game_state.f2 = 0;
        g_game_state.f76 = 0;
        cam_force_mode(0, 0, 128);
        g_game_state.timer[0] = 300;
        switch (g_game_state.f39[0] & 0xF0) {
        case 0:
            snd_play_char_voice(PLAYER(1 - g_game_state.winner), 2);
            break;
        case 0x10:
            snd_play_char_voice(&g_players[0], 2);
            snd_play_char_voice(&g_players[1], 2);
            break;
        case 0x20:
            break;
        }
    }
}

void game_state_timer_tick(void)
{
    if (g_game_state.timer[0]) {
        g_game_state.timer[0]--;
    }
    if (((g_players[0].state_id == 15 || g_players[0].state_id == 0) &&
         (g_players[1].state_id == 15 || g_players[1].state_id == 0)) ||
        g_game_state.timer[0] <= 0) {
        g_game_state.f1++;
        g_game_state.f2 = 0;
        g_game_state.f76 = 0;
    } else if ((g_game_state.f39[0] & 0xF0) != 0x20) {
        if (g_game_state.timer[0] > 240) {
            g_game_state.f76 = (g_game_state.timer[0] & 3) ? 1 : 0;
        } else {
            g_game_state.f76 = 0;
        }
    }
}

void game_mode_handler_4(void)
{
    game_mode4_protect_winner();
    switch (g_game_state.f1) {
    case 0:
        game_stage_intro_start();
        break;
    case 1:
        game_stage_intro_countdown();
        break;
    case 2:
        game_state_timer_tick();
        break;
    default:
        g_game_state.f0++;
        g_game_state.f1 = 0;
        g_game_state.f2 = 0;
        break;
    }
}
