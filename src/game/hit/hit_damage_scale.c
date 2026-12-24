/* @unit 0c059718-0c05986c -macsave=1 -extra=a=400 */
/* Damage of a hit after the settings, and the CPU level at the start of the game. */
#define OWN_g_game_state
#define OWN_g_player_win_records
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    char p00[4];
    unsigned char kind;
} SubF8;

typedef struct {
    signed char a;
    signed char b;
} Opt2f11;

extern GameState g_game_state;
extern Opt2f11 g_2f11;
extern WinRecord g_player_win_records[2];
extern unsigned char t1_e138[8][9];

/* Damage that `fighter` takes from a hit of `damage`, at least 1. The damage setting and the CPU level always count;
   an attack record of kind 2 ignores the scales for character, combo and remaining health.
   Three table names say something else than their index: k_hit_char_attack_scale goes by the character that is hit,
   k_hit_form_attack_scale by the length of the combo and k_hit_form_defense_scale by the health left (steps of 10). */
float hit_calc_damage(Fighter *fighter, float damage)
{
    float cpu_attack;
    float cpu_defense;
    float chara_scale;
    float combo_scale;
    float health_scale;
    signed char combo_index;
    short health_index;

    if (fighter->opponent->cpu_controlled) {
        cpu_attack = k_hit_cpu_attack_scale[g_game_state.cpu[0]];
    } else {
        cpu_attack = 1.0f;
    }
    if (fighter->cpu_controlled) {
        cpu_defense = k_hit_cpu_defense_scale[g_game_state.cpu[0]];
    } else {
        cpu_defense = 1.0f;
    }
    chara_scale = k_hit_char_attack_scale[fighter->chara];
    if (fighter->opponent->combo_count < 15) {
        combo_index = fighter->opponent->combo_count;
    } else {
        combo_index = 15;
    }
    combo_scale = k_hit_form_attack_scale[combo_index];
    if (fighter->hp < 200) {
        health_index = fighter->hp / 10;
    } else {
        health_index = 20;
    }
    health_scale = k_hit_form_defense_scale[health_index];
    if (((SubF8 *)fighter->recv_rec)->kind != 2) {
        damage = (damage * k_hit_damage_setting_scale[g_2f11.b] * cpu_attack) *
                 (chara_scale * combo_scale * health_scale / cpu_defense);
    } else {
        damage *= k_hit_damage_setting_scale[g_2f11.b] * cpu_attack / cpu_defense;
    }
    if (damage < 1.0f) {
        damage = 1.0f;
    }
    return damage;
}

/* Sets the starting CPU level from the options */
void game_init_cpu_level(void)
{
    int kind;
    int k;

    k = kind = g_game_state.vs_mode;
    (void)&kind;
    if (k == SLOT_MASK_BOTH) {
        return;
    }
    if (kind == 0) {
        k = SLOT_MASK_P1;
    }
    if (0U) { /* no effect: steers SHC's registers */
        g_game_state.cpu[0] = 0;
    }
    g_game_state.cpu[0] = t1_e138[g_2f11.a][g_player_win_records[(unsigned char)(k - 1)].level];
    g_game_state.cpu[1] = g_game_state.cpu[0] * 8;
}
