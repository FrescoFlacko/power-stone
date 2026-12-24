/* @unit 0c0497fc-0c0498c4 -macsave=1 -extra=a=400 */
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern Fighter g_players[2];

/* Ends a fighter model part effect when the attack or motion changes */
void fx_tick_on_player_model_part(GameObject *obj)
{
    int state;
    register Fighter(*players)[2] = &g_players;

    state = g_players[obj->slot].ctrl;
    if (state != 0 && state != 2) {
        obj->visible = 0;
        obj_destroy(obj);
        return;
    }
    if (g_players[obj->slot].ctrl != PL_CTRL_THROWING) {
        state = g_players[obj->slot].state_id;
        if (state != 10 && state != 11 && state != 12 && state != 22 && state != 21) {
            obj->visible = 0;
            obj_destroy(obj);
            return;
        }
    }
    if (obj->count_b != ((short)g_players[obj->slot].motion_base)) {
        if (obj->count_a > 8) {
            obj->count_a = 8;
            obj->count_b = ((short)(*players)[obj->slot].motion_base);
        }
    }
    fx_tick_model_effect(obj);
}
