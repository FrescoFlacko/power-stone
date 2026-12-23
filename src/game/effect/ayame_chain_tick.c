/* @unit 0c03921c-0c039424 -extra=a=400 -macsave=1 */
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))

void fx_tick_ayame_chain(GameObject *o)
{
    int i;

    switch (o->state) {
    case 0:
        if (((Fighter *)o->owner)->state_id == 11) {
            switch (o->sub) {
            case 0:
                for (i = 9; i >= 1; i--)
                    o->part[i]->pos = o->part[i - 1]->pos;
                thunk_math_mat_get_translate(PLAYER(o->slot)->body[PLAYER(o->slot)->power_form],
                                             &o->part[0]->pos);
                if (o->owner->step2) {
                    o->sub++;
                    o->timer = 0;
                }
                break;
            case 1:
                for (i = 0; i < 10; i++) {
                    o->part[i]->color.r -= 0.049999997f;
                    o->part[i]->color.g -= 0.049999997f;
                    o->part[i]->color.b -= 0.049999997f;
                    if (o->part[i]->color.r <= 0.0f)
                        o->part[i]->color.r = 0.0f;
                    if (o->part[i]->color.g <= 0.0f)
                        o->part[i]->color.g = 0.0f;
                    if (o->part[i]->color.b <= 0.0f)
                        o->part[i]->color.b = 0.0f;
                }
                for (i = 9; i >= 1; i--)
                    o->part[i]->pos = o->part[i - 1]->pos;
                thunk_math_mat_get_translate(PLAYER(o->slot)->body[PLAYER(o->slot)->power_form],
                                             &o->part[0]->pos);
                if (++o->timer >= 20)
                    o->state++;
                break;
            }
        } else {
            o->state++;
        }
        return;
    default:
        obj_destroy(o);
        break;
    }
}
