/* @unit 0c04b428-0c04b6b8 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"


void fx_tick_state23_ring(GameObject *o)
{
    ObjPart *p;

    o->pos = o->owner->pos;
    o->rot = o->owner->rot;
    p = o->part[0];
    switch (o->kind) {
    case 0:
        p->rot.y += 0x1111;
        if (game_should_end_effects())
            o->state = 3;
        switch (o->state) {
        case 0:
            o->state++;
            break;
        case 1:
            if (++o->timer >= 30) {
                o->state++;
                o->timer = 0;
            }
            o->scale.x += 0.0199999996f;
            o->scale.z += 0.0199999996f;
            break;
        case 2:
            if (++o->timer >= 15) {
                o->state++;
                o->timer = 0;
            }
            o->tint.x -= 0.0666666627f;
            o->tint.y -= 0.0666666627f;
            o->tint.z -= 0.0666666627f;
            o->scale.x += 0.099999994f;
            o->scale.z += 0.099999994f;
            break;
        default:
            obj_destroy(o);
            break;
        }
        break;
    case 1:
        if (game_should_end_effects())
            o->state = 6;
        switch (o->state) {
        case 0:
            o->state++;
            o->scale.x = 0.0f;
            o->scale.y = 0.0f;
            o->scale.z = 0.0f;
            break;
        case 1:
            if (++o->timer >= 19) {
                o->state++;
                o->timer = 0;
            }
            break;
        case 2:
            if (++o->timer >= 7) {
                o->state++;
                o->timer = 0;
            }
            o->scale.x += 0.139999986f;
            o->scale.y += 0.29f;
            o->scale.z += 0.139999986f;
            break;
        case 3:
            if (++o->timer >= 6) {
                o->state++;
                o->timer = 0;
            }
            o->scale.x += 0.049999997f;
            o->scale.y -= 0.16999999f;
            o->scale.z += 0.049999997f;
            break;
        case 4:
            if (++o->timer >= 6) {
                o->state++;
                o->timer = 0;
            }
            o->scale.x += 0.0299999993f;
            o->scale.y -= 0.13f;
            o->scale.z += 0.0299999993f;
            break;
        case 5:
            if (++o->timer >= 2) {
                o->state++;
                o->timer = 0;
            }
            o->scale.x -= 0.75f;
            o->scale.y -= 0.099999994f;
            o->scale.z -= 0.75f;
            break;
        default:
            obj_destroy(o);
            break;
        }
        break;
    }
}
