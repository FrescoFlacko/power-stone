/* @unit 0c017240-0c0172e0 */
#include "game/globals.h"
#include "game/protos.h"

void ending_fade_obj_update(GameObject *p)
{
    switch (p->state) {
    case 0:
        p->alpha = 0.0f;
        p->state++;
    case 1:
        p->pos.y += 0.015f;
        p->alpha += 0.02f;
        if (p->alpha > 1.0f)
            p->state++;
        break;
    case 2:
        p->pos.y += 0.01f;
        if (p->pos.y > 1.25f)
            p->state++;
        break;
    case 3:
        p->pos.y += 0.015f;
        p->alpha -= 0.02f;
        if (p->alpha < 0.0f)
            p->state++;
        break;
    default:
        obj_destroy(p);
    }
}
