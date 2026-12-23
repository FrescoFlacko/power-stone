/* @unit 0c0b45dc-0c0b476c -extra=a=400 */

#include "game/globals.h"
#include "game/protos.h"


void stage_gimmick_32_update(GameObject *o)
{
    Vec3 pos;

    switch (o->state) {
    case 0:
        if (++o->timer >= o->count_b) {
            o->timer = 0;
            o->state++;
        }
        break;
    case 1:
        o->pos.y += 0.5f;
        o->part[0]->pos.y += 0.5f;
        o->part[0]->rot.z -= 32;
        if (++o->timer >= 60) {
            o->timer = 0;
            o->state++;
        }
        break;
    case 2:
        if (++o->timer >= 10) {
            if (++o->count_a >= 3) {
                o->count_a = 0;
            }
            pos = o->pos;
            pos.x -= 300.0f;
            pos.y += 50.0f;
            fx_spawn_04(&pos, o->count_a);
            o->timer = 0;
            o->state++;
        }
        break;
    case 3:
        o->pos.x += 10.0f;
        if (++o->timer >= 5) {
            o->timer = 0;
            o->state++;
        }
        break;
    case 4:
        o->pos.x -= 2.5f;
        if (++o->timer >= 20) {
            o->timer = 0;
            o->state++;
        }
        break;
    default:
        o->pos.y -= 0.5f;
        o->part[0]->pos.y -= 0.5f;
        o->part[0]->rot.z += 32;
        if (++o->timer >= 60) {
            o->timer = 0;
            o->count_b = 900;
            o->state = 0;
            stage_obj_load_layout_pos(o);
        }
        break;
    }
}
