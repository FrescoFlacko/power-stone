/* @unit 0c0599fc-0c059c44 -macsave=1 -extra=a=400 */
/* Power gauge adjustment */

#include "game/game.h"

extern GameState g_game_state;
extern signed char g_2f11;
extern WinRecord g_player_win_records[2];
extern unsigned char t2_e180[8][9];
extern unsigned char k_cpu_level_min_by_stage[8][9];
extern signed char k_power_gauge_percent_steps[];
extern signed char k_power_gauge_value_steps[];
extern signed char k_power_gauge_random_steps[];
extern signed char k_power_gauge_adjust_steps[];
extern float math_rand_float(void);

void pl_adjust_power_gauge(char v)
{
    int id;

    id = g_game_state.vs_mode;
    if (g_game_state.vs_mode != 3) {
        if (g_game_state.vs_mode == 0)
            id = 1;
        if (g_game_state.cpu[1] < -v) {
            g_game_state.cpu[1] = 0;
            v = 0;
        }
        if (255 - g_game_state.cpu[1] < v) {
            g_game_state.cpu[1] = 255;
            v = 0;
        }
        g_game_state.cpu[1] = v = v + g_game_state.cpu[1];
        if (g_game_state.cpu[1] >
            t2_e180[g_2f11][g_player_win_records[(unsigned char)(id - 1)].level] * 8)
            g_game_state.cpu[1] =
                t2_e180[g_2f11][g_player_win_records[(unsigned char)(id - 1)].level] * 8;
        if (g_game_state.cpu[1] <
            k_cpu_level_min_by_stage[g_2f11][g_player_win_records[(unsigned char)(id - 1)].level] * 8)
            g_game_state.cpu[1] =
                k_cpu_level_min_by_stage[g_2f11][g_player_win_records[(unsigned char)(id - 1)].level] * 8;
        g_game_state.cpu[0] = g_game_state.cpu[1] / 8;
    }
}

void pl_gauge_on_clock_tick(void)
{
    pl_adjust_power_gauge(1);
}

void pl_gauge_on_cpu_state10_a(GameObject *o)
{
    if (((Fighter *)o->owner)->cpu_controlled)
        pl_adjust_power_gauge(1);
}

void pl_gauge_on_cpu_state10_b(GameObject *o)
{
    if (((Fighter *)o->owner)->cpu_controlled)
        pl_adjust_power_gauge(1);
}

void pl_gauge_on_cpu_state11_12_a(GameObject *o)
{
    if (((Fighter *)o->owner)->cpu_controlled)
        pl_adjust_power_gauge(2);
}

void pl_gauge_on_cpu_state11_12_b(GameObject *o)
{
    if (((Fighter *)o->owner)->cpu_controlled)
        pl_adjust_power_gauge(4);
}

void pl_add_gauge_by_percent(unsigned char v)
{
    unsigned char n;
    unsigned char i;

    if (v < 0)
        v = 0;
    if (v > 99)
        v = 99;
    i = v / 20;
    n = k_power_gauge_percent_steps[i];
    pl_adjust_power_gauge(n);
}

void pl_add_gauge_by_value(unsigned char v)
{
    unsigned char n;
    unsigned char i;

    if (v < 0)
        v = 0;
    if (v > 200)
        v = 200;
    i = v / 20;
    n = k_power_gauge_value_steps[i];
    pl_adjust_power_gauge(n);
}

void pl_add_gauge_random(void)
{
    pl_adjust_power_gauge(k_power_gauge_random_steps[(unsigned int)(math_rand_float() * 255.0f) % 16]);
}

void pl_gauge_adjust_by_table(unsigned char v)
{
    unsigned char n;

    if (v < 0)
        v = 0;
    if (v > 16)
        v = 16;
    n = k_power_gauge_adjust_steps[v];
    pl_adjust_power_gauge(n);
}
