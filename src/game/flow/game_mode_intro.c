/* @unit 0c053680-0c054114 -macsave=1 -extra=a=400 */
/* Match phases 3 and 4: the fight until a round is decided, and the call that ends it. (The three game_stage_intro
   and timer functions belong to phase 4 in spite of their names.) The high nibble of results[0] tells how the
   round ended: 0x00 KO, 0x10 double KO, 0x20 time up. */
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
#include "../include/ps1_constants.h"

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
    signed char move_ok;
    char p25[39 - 37];
    signed char results[2]; /* 39 */
    char p29[66 - 41];
    signed char join_locked; /* 66 */
    char p43[2];
    signed char vs_mode; /* 69 */
    signed char prev_vs_mode; /* 70 */
    char vs_kind;
    signed char last_vs_mode; /* 72 */
    signed char older_vs_mode; /* 73 */
    char p4a[2];
    signed char world_mode; /* 76 */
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

/* Adds a second to the time of the round for both players, unless the total has reached 60 hours. */
void game_tick_play_time(void)
{
    int i, hours, minutes, seconds;

    for (i = 0; i < 2; i++) {
        seconds = RECORD(i)->time[0][2] + RECORD(i)->time[1][2];
        minutes = RECORD(i)->time[0][1] + RECORD(i)->time[1][1];
        hours = RECORD(i)->time[0][0] + RECORD(i)->time[1][0];
        if (seconds >= 60) {
            minutes++;
        }
        if (minutes >= 60) {
            hours++;
        }
        if (hours < 60) {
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

/* Adds the time of the round to the total play time of the winner */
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

/* Keeps the longest combo of each side. */
void game_update_max_combo(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        if (RECORD(i)->max_combo < PLAYER(i)->combo_count) {
            RECORD(i)->max_combo = PLAYER(i)->combo_count;
        }
    }
}

/* Battle mode 3: runs the fight and detects the end of the round */
void game_mode3_battle_step(void)
{
    if (g_game_work.attract_active) {
        g_players[0].hp = g_players[0].hp_display = g_players[0].hp_ref = PL_HP_FULL;
        g_players[1].hp = g_players[1].hp_display = g_players[1].hp_ref = PL_HP_FULL;
        if (g_game_state.clock[0] <= 0) {
            g_game_state.clock[0] = 1;
        }
    }
    if ((g_game_state.clock[0] <= 0 && g_game_state.clock[1] <= 1) || g_players[0].hp < 0 ||
        g_players[1].hp < 0) {
        g_game_state.join_locked = 1;
        g_game_state.f1++;
        g_game_state.f2 = 0;
        game_tick_play_time();
        return;
    } else if (!g_game_state.world_mode) {
        pl_update_health_bars_both();
        if (g_game_state.clock[0] == 20 && g_game_state.clock[1] == 1) {
            fx_spawn_banner_hurry_up();
        }
        if (g_game_work.attract_active == 0 && g_game_work.round_time != 4) {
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

/* Stores the result of the round in the win records */
void game_record_round_result(void)
{
    signed char i;

    if (g_players[0].hp < 0 && g_players[1].hp < 0) {
        RECORD(0)->result[RECORD(0)->wins] = 80;
        RECORD(1)->result[RECORD(1)->wins] = 80;
        RECORD(0)->wins++;
        RECORD(1)->wins++;
        g_game_state.results[0] = 19;
        g_game_state.winner = 0;
    } else if (g_players[0].hp < 0 || g_players[1].hp < 0) {
        i = (g_players[0].hp > g_players[1].hp) ? 0 : 1;
        g_game_state.results[0] = i + 1;
        if (PLAYER(i)->hp == PL_HP_FULL) {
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
        g_game_state.results[0] = 35;
    } else {
        i = (g_players[0].hp > g_players[1].hp) ? 0 : 1;
        if (PLAYER(i)->hp == PL_HP_FULL) {
            RECORD(i)->result[RECORD(i)->wins] = 64;
        } else {
            RECORD(i)->result[RECORD(i)->wins] = 32;
        }
        RECORD(i)->wins++;
        g_game_state.winner = i;
        PLAYER(i)->hit_on[1] = 127;
        g_game_state.results[0] = i + 33;
    }
}

/* Battle mode 3: runs the knock-out or time-up ending of a round */
void game_mode3_finish_round(void)
{
    g_game_state.f1++;
    g_game_state.f2 = 0;
    g_game_state.move_ok = 0;
    game_record_round_result();
    if (RECORD(0)->wins >= g_game_state.rounds && RECORD(1)->wins >= g_game_state.rounds) {
        g_game_state.results[1] = 3;
    } else if (RECORD(0)->wins >= g_game_state.rounds) {
        g_game_state.results[1] = 1;
    } else if (RECORD(1)->wins >= g_game_state.rounds) {
        g_game_state.results[1] = 2;
    }
    switch (g_game_state.results[1]) {
    case 0:
        break;
    case 1:
    case 2:
        g_game_state.winner = g_game_state.results[1] - 1;
        switch ((unsigned char)g_game_state.vs_mode) {
        case SLOT_MASK_P1:
        case SLOT_MASK_P2:
            if (g_game_state.winner == (unsigned char)g_game_state.vs_mode - 1) {
                RECORD(g_game_state.winner)->rejoined = 0;
                RECORD(g_game_state.winner)->beaten |= 1 << PLAYER(1 - g_game_state.winner)->chara;
                RECORD(g_game_state.winner)->level++;
            } else {
                RECORD((unsigned char)(g_game_state.vs_mode - 1))->lost = 1;
            }
            game_add_round_time_to_total(g_game_state.vs_mode - 1);
            break;
        case 0:
        case SLOT_MASK_BOTH:
            RECORD(g_game_state.winner)->streak++;
            if (RECORD(g_game_state.winner)->streak > 99) {
                RECORD(g_game_state.winner)->streak = 99;
            }
            RECORD(1 - g_game_state.winner)->lost = 1;
            break;
        }
        g_game_state.vs_mode &= g_game_state.results[1];
        g_game_state.older_vs_mode = g_game_state.last_vs_mode;
        g_game_state.prev_vs_mode = g_game_state.last_vs_mode = g_game_state.vs_mode;
        break;
    case 3:
    case 4:
        switch ((unsigned char)g_game_state.vs_mode) {
        case SLOT_MASK_P1:
        case SLOT_MASK_P2:
            game_add_round_time_to_total(g_game_state.vs_mode - 1);
            RECORD((unsigned char)(g_game_state.vs_mode - 1))->lost = 1;
            break;
        case 0:
        case SLOT_MASK_BOTH:
            RECORD(0)->lost = 1;
            RECORD(1)->lost = 1;
            break;
        }
        g_game_state.vs_mode &= 0xFC;
        g_game_state.older_vs_mode = g_game_state.last_vs_mode;
        g_game_state.prev_vs_mode = g_game_state.last_vs_mode = g_game_state.vs_mode;
        break;
    }
    if (g_game_work.f36 && (g_game_state.results[1] & 15)) {
        g_game_state.older_vs_mode = g_game_state.last_vs_mode;
        g_game_state.vs_mode = g_game_state.prev_vs_mode = g_game_state.last_vs_mode = 0;
    }
}

/* Match phase 3: the fight, then its last moment and a short white flash. */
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

/* Battle mode 4: keeps the winner untouchable after the round */
void game_mode4_protect_winner(void)
{
    switch (g_game_state.results[0] & 0xF0) {
    case ROUND_DOUBLE_KO:
        break;
    case ROUND_KO:
        switch (g_game_state.results[0] & 15) {
        case 1:
        case 2:
            PLAYER((g_game_state.results[0] & 15) - 1)->hit_on[1] = 127;
            break;
        }
        break;
    case ROUND_TIME_UP:
        switch (g_game_state.results[0] & 15) {
        case 1:
        case 2:
            PLAYER((g_game_state.results[0] & 15) - 1)->hit_on[1] = 127;
            break;
        case 3:
            break;
        }
        break;
    }
}

/* Phase 4, step 0: shows and calls the end of the round. A KO stops the world for 90 frames with banner, sound and
   camera shake; time up lasts 180 frames and does not stop it. Fighters who hang or climb fall down. */
void game_stage_intro_start(void)
{
    int i, state;
    int k, result, round;
    WinRecord *unused;

    g_game_state.f1++;
    g_game_state.f2 = 0;
    switch (g_game_state.results[0] & 0xF0) {
    case ROUND_KO:
        g_game_state.timer[0] = 90;
        g_game_state.world_mode = WORLD_STOPS;
        k = (g_game_state.results[0] & 15) - 1;
        round = RECORD(k)->wins - 1;
        result = RECORD(k)->result[round];
        if (0U) { /* no effect: steers SHC's registers */
            result = k;
        }
        if (result == 48 || result == 64) {
            snd_play_se_indexed(10);
        } else {
            snd_play_se_indexed(CALL_KO);
        }
        fx_spawn_banner_ko();
        snd_play_side_se(0, 47);
        snd_play_side_se(0, 48);
        cam_reset_shake(5, 30, 2, 5);
        break;
    case ROUND_DOUBLE_KO:
        g_game_state.timer[0] = 90;
        g_game_state.world_mode = WORLD_STOPS;
        snd_play_se_indexed(CALL_KO);
        fx_spawn_banner_double_ko();
        snd_play_side_se(0, 47);
        snd_play_side_se(0, 48);
        cam_reset_shake(5, 30, 2, 5);
        break;
    case ROUND_TIME_UP:
        g_game_state.timer[0] = 180;
        snd_play_se_indexed(CALL_TIME_UP);
        fx_spawn_banner_time_up();
        break;
    }
    for (i = 0; i < 2; i++) {
        state = PLAYER(i)->state_id;
        if (state == PL_STATE_HANG || state == PL_STATE_HANG_BAR || state == PL_STATE_CLIMB) {
            pl_change_state(PLAYER(i), PL_STATE_FALL, 0);
        }
    }
}

/* Phase 4, step 1: lets the world run again after the banner. The loser, or both after a double KO, cry out. */
void game_stage_intro_countdown(void)
{
    if (--g_game_state.timer[0] <= 0) {
        g_game_state.f1++;
        g_game_state.f2 = 0;
        g_game_state.world_mode = WORLD_RUNS;
        cam_force_mode(0, 0, 128);
        g_game_state.timer[0] = 300;
        switch (g_game_state.results[0] & 0xF0) {
        case ROUND_KO:
            snd_play_char_voice(PLAYER(1 - g_game_state.winner), 2);
            break;
        case ROUND_DOUBLE_KO:
            snd_play_char_voice(&g_players[0], 2);
            snd_play_char_voice(&g_players[1], 2);
            break;
        case ROUND_TIME_UP:
            break;
        }
    }
}

/* Phase 4, step 2: waits until both fighters lie or stand still, at most 300 frames. After a KO the first 60 run
   in slow motion, one frame of four. */
void game_state_timer_tick(void)
{
    if (g_game_state.timer[0]) {
        g_game_state.timer[0]--;
    }
    if (((g_players[0].state_id == PL_STATE_DOWN || g_players[0].state_id == PL_STATE_IDLE) &&
         (g_players[1].state_id == PL_STATE_DOWN || g_players[1].state_id == PL_STATE_IDLE)) ||
        g_game_state.timer[0] <= 0) {
        g_game_state.f1++;
        g_game_state.f2 = 0;
        g_game_state.world_mode = WORLD_RUNS;
    } else if ((g_game_state.results[0] & 0xF0) != 0x20) {
        if (g_game_state.timer[0] > 240) {
            g_game_state.world_mode = (g_game_state.timer[0] & 3) ? 1 : 0;
        } else {
            g_game_state.world_mode = WORLD_RUNS;
        }
    }
}

/* Match phase 4. */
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
