/* @unit 0c0496f0-0c0497fc -macsave=1 -extra=a=400 */
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

extern Fighter g_players[2];
extern GameObject *fx_spawn_model_effect(char id, Joint *m, int a, int b, void *tab, short c,
                                         char d, int e, int f);

/* Spawns a model effect on a body, face, hand or extra part of a fighter */
void fx_spawn_on_player_model_part(char side, char kind, char part_no, int table, int model,
                                   short lifetime, char grow_mode, int pos, int part_pos)
{
    GameObject *obj;
    Joint *joint;
    Fighter *fighter = &g_players[side];

    switch (kind) {
    case PART_SET_BODY:
        joint = &fighter->body[fighter->power_form][part_no];
        break;
    case PART_SET_FACE:
        joint = &fighter->face[fighter->power_form][part_no];
        break;
    case PART_SET_HAND_R:
        joint = &fighter->hand_r[fighter->power_form][part_no];
        break;
    case PART_SET_HAND_L:
        joint = &fighter->hand_l[fighter->power_form][part_no];
        break;
    case PART_SET_EXTRA:
        joint = &fighter->extra[fighter->power_form][part_no];
        break;
    default:
        return;
    }
    obj = fx_spawn_model_effect(side, joint, table, model, g14a9a0, lifetime, grow_mode, pos,
                                part_pos);
    if (obj != 0) {
        obj->count_b = ((short)g_players[side].motion_base);
        obj->update = fx_tick_on_player_model_part;
    }
    /* never runs: steers SHC's register and scheduling choices (README.md) */
    if (0U) {
        fighter->power_form = 0;
    }
}
