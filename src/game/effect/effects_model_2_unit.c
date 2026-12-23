/* @unit 0c046830-0c04694c -macsave=1 */
/* fx_spawn_on_player_part(side, set, part, preset, a, b, c, d): a model effect on one part of a fighter (the body's
   parts, or one of four other sets, the super form's copy when the fighter is in super mode), with the preset from the
   table at 0C14A7A8 and the four last arguments passed on to fx_spawn_model_effect; the effect takes the fighter's
   motion number and its tick (fx_tick_on_player_part). The original's code writes g_players[side] at each use: the compiler keeps
   one copy of the fighter's address for all of them. */
#define OWN_fx_spawn_on_player_part
#define OWN_g_players
#define OWN_g_res_kyoutsuu
#include "game/globals.h"
#include "game/protos.h"

extern Fighter g_players[2];
extern char g_res_kyoutsuu[];
extern char *fx_spawn_model_effect(char side, Joint *part, char *res, int kind, char *preset,
                                   short a, char b, int c, int d);
extern void fx_tick_on_player_part(void);

void fx_spawn_on_player_part(char side, char set, char part, char preset, short a, char b, int c,
                             int d)
{
    Joint *p;
    char *o;

    switch (set) {
    case 0:
        p = &g_players[side].body[g_players[side].power_form][part];
        break;
    case 1:
        p = &g_players[side].face[g_players[side].power_form][part];
        break;
    case 2:
        p = &g_players[side].hand_r[g_players[side].power_form][part];
        break;
    case 3:
        p = &g_players[side].hand_l[g_players[side].power_form][part];
        break;
    case 4:
        p = &g_players[side].extra[g_players[side].power_form][part];
        break;
    default:
        return;
    }
    o = fx_spawn_model_effect(side, p, g_res_kyoutsuu, 3, k_fx_on_part_presets + preset * 16, a, b, c, d);
    if (o) {
        *(short *)(o + 0xF0) = ((short)g_players[side].motion_base);
        *(void (**)(void))(o + 0x10) = fx_tick_on_player_part;
    }
}
