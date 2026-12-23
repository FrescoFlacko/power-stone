/* @unit 0c0be25c-0c0be448 */
#include "game/globals.h"
#include "game/protos.h"


void fx_update_garuda_debris(GameObject *o)
{
    if (game_should_end_effects() == 1)
        o->state = -1;
    if (((Fighter *)o->owner)->state_id != 11)
        o->state = -1;
    o->hit_on[0] = o->hit_on[1] = o->hit_on[2] = 2;
    switch (o->state) {
    case 0:
        if (!pl_tick_hitstop(o->owner)) {
            switch (o->sub) {
            case 0:
                if ((o->part[0]->color.a = (float)o->count_a / 10.0f) >= 1.0f)
                    o->part[0]->color.a = 1.0f;
                o->count_a++;
                break;
            case 1:
                if (o->part[0]->scale.x < 1.0f) {
                    o->part[0]->scale.x += 0.049999997f;
                    o->part[0]->scale.y += 0.049999997f;
                    o->part[0]->scale.z += 0.049999997f;
                } else {
                    o->part[0]->scale.x = o->part[0]->scale.y = o->part[0]->scale.z = 1.0f;
                }
                if ((o->part[0]->color.a = (float)o->count_a / 10.0f) >= 1.0f)
                    o->part[0]->color.a = 1.0f;
                o->count_a++;
                break;
            case 2:
                if (o->part[0]->scale.x < 1.0f) {
                    o->part[0]->scale.x += 0.049999997f;
                    o->part[0]->scale.y += 0.049999997f;
                    o->part[0]->scale.z += 0.049999997f;
                } else {
                    o->part[0]->scale.x = o->part[0]->scale.y = o->part[0]->scale.z = 1.0f;
                }
                if ((o->part[0]->color.a = (float)o->count_a / 10.0f) >= 1.0f)
                    o->part[0]->color.a = 1.0f;
                o->count_a++;
                break;
            }
            if (--o->timer == 0) {
                o->count_a = 10;
                o->state++;
            }
        }
        break;
    case 1:
        if (!pl_tick_hitstop(o->owner)) {
            if ((o->part[0]->color.a = (float)o->count_a / 10.0f) <= 0.0f) {
                o->part[0]->color.a = 0.0f;
                o->state++;
            }
            o->count_a--;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}
