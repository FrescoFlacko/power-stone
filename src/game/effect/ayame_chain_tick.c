/* @unit 0c03921c-0c039424 -extra=a=400 -macsave=1 */
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))

/* Moves each billboard to where the one ahead of it was, with the first on the owner's root joint.
   Once the owner's step2 is set the trail darkens and ends after 20 frames; it ends at once if the
   owner leaves the special-move state. */
void fx_tick_ayame_chain(GameObject *obj)
{
    int i;

    switch (obj->state) {
    case 0:
        if (((Fighter *)obj->owner)->state_id == PL_STATE_SPECIAL) {
            switch (obj->sub) {
            case 0:
                for (i = 9; i >= 1; i--)
                    obj->part[i]->pos = obj->part[i - 1]->pos;
                thunk_math_mat_get_translate(PLAYER(obj->slot)->body[PLAYER(obj->slot)->power_form],
                                             &obj->part[0]->pos);
                if (obj->owner->step2) {
                    obj->sub++;
                    obj->timer = 0;
                }
                break;
            case 1:
                for (i = 0; i < 10; i++) {
                    obj->part[i]->color.r -= 0.049999997f;
                    obj->part[i]->color.g -= 0.049999997f;
                    obj->part[i]->color.b -= 0.049999997f;
                    if (obj->part[i]->color.r <= 0.0f)
                        obj->part[i]->color.r = 0.0f;
                    if (obj->part[i]->color.g <= 0.0f)
                        obj->part[i]->color.g = 0.0f;
                    if (obj->part[i]->color.b <= 0.0f)
                        obj->part[i]->color.b = 0.0f;
                }
                for (i = 9; i >= 1; i--)
                    obj->part[i]->pos = obj->part[i - 1]->pos;
                thunk_math_mat_get_translate(PLAYER(obj->slot)->body[PLAYER(obj->slot)->power_form],
                                             &obj->part[0]->pos);
                if (++obj->timer >= 20)
                    obj->state++;
                break;
            }
        } else {
            obj->state++;
        }
        return;
    default:
        obj_destroy(obj);
        break;
    }
}
