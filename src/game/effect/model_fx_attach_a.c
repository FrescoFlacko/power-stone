/* @unit 0c0496f0-0c0497fc -macsave=1 -extra=a=400 */
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"

extern Fighter g_players[2];
extern GameObject *fx_spawn_model_effect(char id, Joint *m, int a, int b, void *tab, short c,
                                         char d, int e, int f);

void fx_spawn_on_player_model_part(char id, char kind, char n, int a, int b, short c, char d, int e, int f)
{
    GameObject *o;
    Joint *m;
    Fighter *p = &g_players[id];

    switch (kind) {
    case 0:
        m = &p->body[p->power_form][n];
        break;
    case 1:
        m = &p->face[p->power_form][n];
        break;
    case 2:
        m = &p->hand_r[p->power_form][n];
        break;
    case 3:
        m = &p->hand_l[p->power_form][n];
        break;
    case 4:
        m = &p->extra[p->power_form][n];
        break;
    default:
        return;
    }
    o = fx_spawn_model_effect(id, m, a, b, g14a9a0, c, d, e, f);
    if (o != 0) {
        o->count_b = ((short)g_players[id].motion_base);
        o->update = fx_tick_on_player_model_part;
    }
    if (0U) {
        p->power_form = 0;
    }
}
