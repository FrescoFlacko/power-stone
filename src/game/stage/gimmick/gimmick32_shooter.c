/* @unit 0c0b45dc-0c0b476c -extra=a=400 */
/* Gimmick 32: a gun of the stage. */

#include "game/globals.h"
#include "game/protos.h"


/* Gimmick 32: waits 1200 frames (900 from the second time), rises and turns up for 60, fires a projectile 300
   units in front of it, recoils 50 units, slides back and sinks to its place. */
void stage_gimmick_32_update(GameObject *obj)
{
    Vec3 pos;

    switch (obj->state) {
    case 0:
        if (++obj->timer >= obj->count_b) {
            obj->timer = 0;
            obj->state++;
        }
        break;
    case 1:
        obj->pos.y += 0.5f;
        obj->part[0]->pos.y += 0.5f;
        obj->part[0]->rot.z -= 32;
        if (++obj->timer >= 60) {
            obj->timer = 0;
            obj->state++;
        }
        break;
    case 2:
        if (++obj->timer >= 10) {
            if (++obj->count_a >= 3) {
                obj->count_a = 0;
            }
            pos = obj->pos;
            pos.x -= 300.0f;
            pos.y += 50.0f;
            fx_spawn_04(&pos, obj->count_a);
            obj->timer = 0;
            obj->state++;
        }
        break;
    case 3:
        obj->pos.x += 10.0f;
        if (++obj->timer >= 5) {
            obj->timer = 0;
            obj->state++;
        }
        break;
    case 4:
        obj->pos.x -= 2.5f;
        if (++obj->timer >= 20) {
            obj->timer = 0;
            obj->state++;
        }
        break;
    default:
        obj->pos.y -= 0.5f;
        obj->part[0]->pos.y -= 0.5f;
        obj->part[0]->rot.z += 32;
        if (++obj->timer >= 60) {
            obj->timer = 0;
            obj->count_b = 900;
            obj->state = 0;
            stage_obj_load_layout_pos(obj);
        }
        break;
    }
}
