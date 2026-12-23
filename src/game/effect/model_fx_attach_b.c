/* @unit 0c0497fc-0c0498c4 -macsave=1 -extra=a=400 */
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"

extern Fighter g_players[2];

void fx_tick_on_player_model_part(GameObject *o)
{
    int s;
    register Fighter(*q)[2] = &g_players;

    s = g_players[o->slot].ctrl;
    if (s != 0 && s != 2) {
        o->visible = 0;
        obj_destroy(o);
        return;
    }
    if (g_players[o->slot].ctrl != 2) {
        s = g_players[o->slot].state_id;
        if (s != 10 && s != 11 && s != 12 && s != 22 && s != 21) {
            o->visible = 0;
            obj_destroy(o);
            return;
        }
    }
    if (o->count_b != ((short)g_players[o->slot].motion_base)) {
        if (o->count_a > 8) {
            o->count_a = 8;
            o->count_b = ((short)(*q)[o->slot].motion_base);
        }
    }
    fx_tick_model_effect(o);
}
