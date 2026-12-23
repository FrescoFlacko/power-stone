/* @unit 0c033114-0c0332a0 -extra=a=400 */

#include "game/globals.h"
#include "game/protos.h"


void fx_tick_falcon_atk68_ring(GameObject *o)
{
    Vec3 dummy;
    if (--o->timer == 0 || ((Fighter *)o->owner)->state_id != 11) {
        o->state = 4;
    }
    if (((Fighter *)o->owner)->hitstop) {
        return;
    }
    o->rot.z = (o->rot.z + 1456) & 0xffff;
    switch (o->state) {
    case 0:
        if (((Fighter *)o->owner)->step == 2) {
            if (o->count_a == 0) {
                math_vec3_sub(&o->part[0]->scale, &o->part[0]->scale, &k_falcon_atk68_ring_scale_step);
                if (o->part[0]->scale.x <= 0.79999995f) {
                    o->part[0]->scale = k_falcon_atk68_ring_tick_scale;
                    o->count_a ^= 1;
                }
            } else {
                math_vec3_add(&o->part[0]->scale, &o->part[0]->scale, &k_falcon_atk68_ring_scale_step);
                if (o->part[0]->scale.x >= 1.0f) {
                    o->part[0]->scale = k_falcon_atk68_ring_scale;
                    o->count_a ^= 1;
                }
            }
            if (o->part[2]->scale.y < 1.0f) {
                o->part[2]->scale.y += 0.19999999f;
            }
        } else {
            o->part[0]->scale = k_falcon_atk68_ring_scale;
            o->part[2]->scale.y = 0.0f;
            o->visible = 0;
            o->state++;
        }
        break;
    case 1:
        if (((Fighter *)o->owner)->step == 2) {
            o->visible = 1;
            o->state = 0;
        }
        break;
    case 4:
    case 5:
        obj_destroy(o);
        break;
    }
}
