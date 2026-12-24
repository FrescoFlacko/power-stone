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
#include "../include/ps1_ui_constants.h"

extern Fighter g_players[2];
extern char g_res_kyoutsuu[];
extern char *fx_spawn_model_effect(char side, Joint *part, char *res, int kind, char *preset,
                                   short a, char b, int c, int d);
extern void fx_tick_on_player_part(void);

void fx_spawn_on_player_part(char side, char set, char part, char preset, short lifetime,
                             char grow_mode, int pos, int part_pos)
{
    Joint *joint;
    char *effect;

    switch (set) {
    case PART_SET_BODY:
        joint = &g_players[side].body[g_players[side].power_form][part];
        break;
    case PART_SET_FACE:
        joint = &g_players[side].face[g_players[side].power_form][part];
        break;
    case PART_SET_HAND_R:
        joint = &g_players[side].hand_r[g_players[side].power_form][part];
        break;
    case PART_SET_HAND_L:
        joint = &g_players[side].hand_l[g_players[side].power_form][part];
        break;
    case PART_SET_EXTRA:
        joint = &g_players[side].extra[g_players[side].power_form][part];
        break;
    default:
        return;
    }
    effect =
        fx_spawn_model_effect(side, joint, g_res_kyoutsuu, 3, k_fx_on_part_presets + preset * 16,
                              lifetime, grow_mode, pos, part_pos);
    if (effect) {
        *(short *)(effect + 0xF0) = ((short)g_players[side].motion_base);
        *(void (**)(void))(effect + 0x10) = fx_tick_on_player_part;
    }
}
