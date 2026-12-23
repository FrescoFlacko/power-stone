/* @unit 0c0bcfbc-0c0bd078 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    char p[0x40];
    float v;
} FxSub;

void fx_update_19(GameObject *e)
{
    if (game_should_end_effects() == 1) {
        e->state = -1;
    }
    e->hit_on[0] = e->hit_on[1] = e->hit_on[2] = 2;
    switch (e->state) {
    case 0:
        switch (e->sub) {
        case 0:
            e->rot.y += 0x200;
            e->scale.x += 0.01f;
            e->scale.z += 0.01f;
            if (!((((FxSub *)e->part[0])->v = e->timer / 60.0f) > 0.0f)) {
                e->state = 10;
            }
            e->timer--;
            break;
        }
        break;
    case 1:
        switch (e->sub) {
        case 0:
            e->rot.y += 0x400;
            e->scale.x += 0.02f;
            e->scale.z += 0.02f;
            if (!((((FxSub *)e->part[0])->v = e->timer / 60.0f) > 0.0f)) {
                e->state = 10;
            }
            e->timer--;
            break;
        }
        break;
    default:
        obj_destroy(e);
        break;
    }
}
