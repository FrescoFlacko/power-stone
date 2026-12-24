/* @unit 0c062de8-0c062f10 -macsave=1 -extra=a=400 */
/* Resets a fighter's swaying parts */
#include "game/globals.h"
#include "game/protos.h"


/* Resets the swaying parts of a fighter */
void pl_sway_reset(Fighter *fighter)
{
    int i[1];
    signed char form;

    form = fighter->power_form;
    g_pl_sway_steps[fighter->slot][0] = g_pl_sway_steps[fighter->slot][1] =
        g_pl_sway_steps[fighter->slot][2] = g_pl_sway_steps[fighter->slot][3] = 0;
    for (i[0] = 0; i[0] < 20; i[0]++) {
        fighter->body[form][i[0]].hidden = 0;
    }
    for (i[0] = 0; i[0] < 30; i[0]++) {
        fighter->face[form][i[0]].hidden = 0;
    }
    for (i[0] = 0; i[0] < 10; i[0]++) {
        fighter->hand_r[form][i[0]].hidden = 0;
    }
    for (i[0] = 0; i[0] < 10; i[0]++) {
        fighter->hand_l[form][i[0]].hidden = 0;
    }
    for (i[0] = 0; i[0] < 10; i[0]++) {
        fighter->extra[form][i[0]].hidden = 0;
    }
}
