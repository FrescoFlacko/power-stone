/* @unit 0c0bcfbc-0c0bd078 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    char p[0x40];
    float v;
} FxSub;

/* Spins and widens the wind model while it fades out over 60 frames; kind 1 does both twice as
   fast. It never hits anything. */
void fx_update_19(GameObject *effect)
{
    if (game_should_end_effects() == 1) {
        effect->state = -1;
    }
    effect->hit_on[0] = effect->hit_on[1] = effect->hit_on[2] = 2;
    switch (effect->state) {
    case 0:
        switch (effect->sub) {
        case 0:
            effect->rot.y += 0x200;
            effect->scale.x += 0.01f;
            effect->scale.z += 0.01f;
            if (!((((FxSub *)effect->part[0])->v = effect->timer / 60.0f) > 0.0f)) {
                effect->state = 10;
            }
            effect->timer--;
            break;
        }
        break;
    case 1:
        switch (effect->sub) {
        case 0:
            effect->rot.y += 0x400;
            effect->scale.x += 0.02f;
            effect->scale.z += 0.02f;
            if (!((((FxSub *)effect->part[0])->v = effect->timer / 60.0f) > 0.0f)) {
                effect->state = 10;
            }
            effect->timer--;
            break;
        }
        break;
    default:
        obj_destroy(effect);
        break;
    }
}
