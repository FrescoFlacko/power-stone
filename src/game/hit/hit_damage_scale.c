/* @unit 0c059718-0c05986c -macsave=1 -extra=a=400 */
#define OWN_g_game_state
#define OWN_g_player_win_records
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    char p00[4];
    unsigned char f4;
} SubF8;

typedef struct {
    signed char a;
    signed char b;
} Opt2f11;

extern GameState g_game_state;
extern Opt2f11 g_2f11;
extern WinRecord g_player_win_records[2];
extern unsigned char t1_e138[8][9];

float hit_calc_damage(Fighter *f, float dmg)
{
    float a;
    float b;
    float c;
    float d;
    float e;
    signed char idx1;
    short idx2;

    if (f->opponent->cpu_controlled) {
        a = k_hit_cpu_attack_scale[g_game_state.cpu[0]];
    } else {
        a = 1.0f;
    }
    if (f->cpu_controlled) {
        b = k_hit_cpu_defense_scale[g_game_state.cpu[0]];
    } else {
        b = 1.0f;
    }
    c = k_hit_char_attack_scale[f->chara];
    if (f->opponent->combo_count < 15) {
        idx1 = f->opponent->combo_count;
    } else {
        idx1 = 15;
    }
    d = k_hit_form_attack_scale[idx1];
    if (f->hp < 200) {
        idx2 = f->hp / 10;
    } else {
        idx2 = 20;
    }
    e = k_hit_form_defense_scale[idx2];
    if (((SubF8 *)f->recv_rec)->f4 != 2) {
        dmg = (dmg * k_hit_damage_setting_scale[g_2f11.b] * a) * (c * d * e / b);
    } else {
        dmg *= k_hit_damage_setting_scale[g_2f11.b] * a / b;
    }
    if (dmg < 1.0f) {
        dmg = 1.0f;
    }
    return dmg;
}

void game_init_cpu_level(void)
{
    int kind;
    int k;

    k = kind = g_game_state.vs_mode;
    (void)&kind;
    if (k == 3) {
        return;
    }
    if (kind == 0) {
        k = 1;
    }
    if (0U) {
        g_game_state.cpu[0] = 0;
    }
    g_game_state.cpu[0] = t1_e138[g_2f11.a][g_player_win_records[(unsigned char)(k - 1)].level];
    g_game_state.cpu[1] = g_game_state.cpu[0] * 8;
}
