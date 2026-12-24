/* @unit 0c0be25c-0c0be448 */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"


/* Fades the debris in over ten frames, growing it to full size in modes 1 and 2, then fades it out
   over the last ten. It pauses during hit stop, never hits anything, and ends when the owner
   leaves the special-move state. */
void fx_update_garuda_debris(GameObject *obj)
{
    if (game_should_end_effects() == 1)
        obj->state = -1;
    if (((Fighter *)obj->owner)->state_id != PL_STATE_SPECIAL)
        obj->state = -1;
    obj->hit_on[0] = obj->hit_on[1] = obj->hit_on[2] = 2;
    switch (obj->state) {
    case 0:
        if (!pl_tick_hitstop(obj->owner)) {
            switch (obj->sub) {
            case 0:
                if ((obj->part[0]->color.a = (float)obj->count_a / 10.0f) >= 1.0f)
                    obj->part[0]->color.a = 1.0f;
                obj->count_a++;
                break;
            case 1:
                if (obj->part[0]->scale.x < 1.0f) {
                    obj->part[0]->scale.x += 0.049999997f;
                    obj->part[0]->scale.y += 0.049999997f;
                    obj->part[0]->scale.z += 0.049999997f;
                } else {
                    obj->part[0]->scale.x = obj->part[0]->scale.y = obj->part[0]->scale.z = 1.0f;
                }
                if ((obj->part[0]->color.a = (float)obj->count_a / 10.0f) >= 1.0f)
                    obj->part[0]->color.a = 1.0f;
                obj->count_a++;
                break;
            case 2:
                if (obj->part[0]->scale.x < 1.0f) {
                    obj->part[0]->scale.x += 0.049999997f;
                    obj->part[0]->scale.y += 0.049999997f;
                    obj->part[0]->scale.z += 0.049999997f;
                } else {
                    obj->part[0]->scale.x = obj->part[0]->scale.y = obj->part[0]->scale.z = 1.0f;
                }
                if ((obj->part[0]->color.a = (float)obj->count_a / 10.0f) >= 1.0f)
                    obj->part[0]->color.a = 1.0f;
                obj->count_a++;
                break;
            }
            if (--obj->timer == 0) {
                obj->count_a = 10;
                obj->state++;
            }
        }
        break;
    case 1:
        if (!pl_tick_hitstop(obj->owner)) {
            if ((obj->part[0]->color.a = (float)obj->count_a / 10.0f) <= 0.0f) {
                obj->part[0]->color.a = 0.0f;
                obj->state++;
            }
            obj->count_a--;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
