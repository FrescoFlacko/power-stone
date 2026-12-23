/* @unit 0c062de8-0c062f10 -macsave=1 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"


void pl_sway_reset(Fighter *p)
{
    int i[1];
    signed char form;

    form = p->power_form;
    g_pl_sway_steps[p->slot][0] = g_pl_sway_steps[p->slot][1] = g_pl_sway_steps[p->slot][2] =
        g_pl_sway_steps[p->slot][3] = 0;
    for (i[0] = 0; i[0] < 20; i[0]++) {
        p->body[form][i[0]].hidden = 0;
    }
    for (i[0] = 0; i[0] < 30; i[0]++) {
        p->face[form][i[0]].hidden = 0;
    }
    for (i[0] = 0; i[0] < 10; i[0]++) {
        p->hand_r[form][i[0]].hidden = 0;
    }
    for (i[0] = 0; i[0] < 10; i[0]++) {
        p->hand_l[form][i[0]].hidden = 0;
    }
    for (i[0] = 0; i[0] < 10; i[0]++) {
        p->extra[form][i[0]].hidden = 0;
    }
}
