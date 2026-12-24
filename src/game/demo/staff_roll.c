/* @unit 0c017240-0c0172e0 */
/* Ending: update of the fade object */
#include "game/globals.h"
#include "game/protos.h"

void ending_fade_obj_update(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->alpha = 0.0f;
        obj->state++;
    case 1:
        obj->pos.y += 0.015f;
        obj->alpha += 0.02f;
        if (obj->alpha > 1.0f)
            obj->state++;
        break;
    case 2:
        obj->pos.y += 0.01f;
        if (obj->pos.y > 1.25f)
            obj->state++;
        break;
    case 3:
        obj->pos.y += 0.015f;
        obj->alpha -= 0.02f;
        if (obj->alpha < 0.0f)
            obj->state++;
        break;
    default:
        obj_destroy(obj);
    }
}
