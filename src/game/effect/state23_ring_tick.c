/* @unit 0c04b428-0c04b6b8 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"


/* Follows the owner. Kind 0 spins, widens for 30 frames, then widens faster and darkens over 15.
   Kind 1 stays hidden for 19 frames, springs up, settles and collapses. */
void fx_tick_state23_ring(GameObject *obj)
{
    ObjPart *part;

    obj->pos = obj->owner->pos;
    obj->rot = obj->owner->rot;
    part = obj->part[0];
    switch (obj->kind) {
    case 0:
        part->rot.y += 0x1111;
        if (game_should_end_effects())
            obj->state = 3;
        switch (obj->state) {
        case 0:
            obj->state++;
            break;
        case 1:
            if (++obj->timer >= 30) {
                obj->state++;
                obj->timer = 0;
            }
            obj->scale.x += 0.0199999996f;
            obj->scale.z += 0.0199999996f;
            break;
        case 2:
            if (++obj->timer >= 15) {
                obj->state++;
                obj->timer = 0;
            }
            obj->tint.x -= 0.0666666627f;
            obj->tint.y -= 0.0666666627f;
            obj->tint.z -= 0.0666666627f;
            obj->scale.x += 0.099999994f;
            obj->scale.z += 0.099999994f;
            break;
        default:
            obj_destroy(obj);
            break;
        }
        break;
    case 1:
        if (game_should_end_effects())
            obj->state = 6;
        switch (obj->state) {
        case 0:
            obj->state++;
            obj->scale.x = 0.0f;
            obj->scale.y = 0.0f;
            obj->scale.z = 0.0f;
            break;
        case 1:
            if (++obj->timer >= 19) {
                obj->state++;
                obj->timer = 0;
            }
            break;
        case 2:
            if (++obj->timer >= 7) {
                obj->state++;
                obj->timer = 0;
            }
            obj->scale.x += 0.139999986f;
            obj->scale.y += 0.29f;
            obj->scale.z += 0.139999986f;
            break;
        case 3:
            if (++obj->timer >= 6) {
                obj->state++;
                obj->timer = 0;
            }
            obj->scale.x += 0.049999997f;
            obj->scale.y -= 0.16999999f;
            obj->scale.z += 0.049999997f;
            break;
        case 4:
            if (++obj->timer >= 6) {
                obj->state++;
                obj->timer = 0;
            }
            obj->scale.x += 0.0299999993f;
            obj->scale.y -= 0.13f;
            obj->scale.z += 0.0299999993f;
            break;
        case 5:
            if (++obj->timer >= 2) {
                obj->state++;
                obj->timer = 0;
            }
            obj->scale.x -= 0.75f;
            obj->scale.y -= 0.099999994f;
            obj->scale.z -= 0.75f;
            break;
        default:
            obj_destroy(obj);
            break;
        }
        break;
    }
}
