/* @unit 0c0599fc-0c059c44 -macsave=1 -extra=a=400 */
/* Power gauge adjustment */

#include "game/game.h"
#include "../include/ps1_constants.h"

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

/* Changes the difficulty while a single player fights, not the power gauge: cpu[1] counts in eighths of a level,
   stays between the limits for the setting and the match, and cpu[0] is the level. */
void pl_adjust_power_gauge(char amount)
{
    int id;

    id = g_game_state.vs_mode;
    if (g_game_state.vs_mode != SLOT_MASK_BOTH) {
        if (g_game_state.vs_mode == 0)
            id = 1;
        if (g_game_state.cpu[1] < -amount) {
            g_game_state.cpu[1] = 0;
            amount = 0;
        }
        if (255 - g_game_state.cpu[1] < amount) {
            g_game_state.cpu[1] = 255;
            amount = 0;
        }
        g_game_state.cpu[1] = amount = amount + g_game_state.cpu[1];
        if (g_game_state.cpu[1] >
            t2_e180[g_2f11][g_player_win_records[(unsigned char)(id - 1)].level] * 8)
            g_game_state.cpu[1] =
                t2_e180[g_2f11][g_player_win_records[(unsigned char)(id - 1)].level] * 8;
        if (g_game_state.cpu[1] <
            k_cpu_level_min_by_stage[g_2f11][g_player_win_records[(unsigned char)(id - 1)].level] *
                8)
            g_game_state.cpu[1] =
                k_cpu_level_min_by_stage[g_2f11]
                                        [g_player_win_records[(unsigned char)(id - 1)].level] *
                8;
        g_game_state.cpu[0] = g_game_state.cpu[1] / 8;
    }
}

/* Clock tick hook of the CPU level gauge */
void pl_gauge_on_clock_tick(void)
{
    pl_adjust_power_gauge(1);
}

/* Adjusts the gauge when the CPU is in state 10 (first case) */
void pl_gauge_on_cpu_state10_a(GameObject *obj)
{
    if (((Fighter *)obj->owner)->cpu_controlled)
        pl_adjust_power_gauge(1);
}

/* Adjusts the gauge when the CPU is in state 10 (second case) */
void pl_gauge_on_cpu_state10_b(GameObject *obj)
{
    if (((Fighter *)obj->owner)->cpu_controlled)
        pl_adjust_power_gauge(1);
}

/* Adds 2 to the gauge when the CPU is in state 11 or 12 */
void pl_gauge_on_cpu_state11_12_a(GameObject *obj)
{
    if (((Fighter *)obj->owner)->cpu_controlled)
        pl_adjust_power_gauge(2);
}

/* Adds 4 to the gauge when the CPU is in state 11 or 12 */
void pl_gauge_on_cpu_state11_12_b(GameObject *obj)
{
    if (((Fighter *)obj->owner)->cpu_controlled)
        pl_adjust_power_gauge(4);
}

/* Changes the difficulty by a table value for `level` in steps of 20, up to 99 (the clock at the end of a round). */
void pl_add_gauge_by_percent(unsigned char level)
{
    unsigned char amount;
    unsigned char i;

    if (level < 0)
        level = 0;
    if (level > 99)
        level = 99;
    i = level / 20;
    amount = k_power_gauge_percent_steps[i];
    pl_adjust_power_gauge(amount);
}

/* The same up to 200. */
void pl_add_gauge_by_value(unsigned char level)
{
    unsigned char amount;
    unsigned char i;

    if (level < 0)
        level = 0;
    if (level > 200)
        level = 200;
    i = level / 20;
    amount = k_power_gauge_value_steps[i];
    pl_adjust_power_gauge(amount);
}

/* Changes the difficulty by one of 16 values. */
void pl_add_gauge_random(void)
{
    pl_adjust_power_gauge(
        k_power_gauge_random_steps[(unsigned int)(math_rand_float() * RAND_SPAN) % 16]);
}

/* Adjusts the gauge by a table value */
void pl_gauge_adjust_by_table(unsigned char level)
{
    unsigned char amount;

    if (level < 0)
        level = 0;
    if (level > 16)
        level = 16;
    amount = k_power_gauge_adjust_steps[level];
    pl_adjust_power_gauge(amount);
}
