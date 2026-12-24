/* @unit 0c033114-0c0332a0 -extra=a=400 */

#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"


/* Spins the ring, except during hit stop. While the owner is in step 2, part 0 pulses between 0.8
   and full size and part 2 rises to full height; in other steps the ring is hidden. It ends with
   the special move. */
void fx_tick_falcon_atk68_ring(GameObject *obj)
{
    Vec3 dummy;
    if (--obj->timer == 0 || ((Fighter *)obj->owner)->state_id != PL_STATE_SPECIAL) {
        obj->state = 4;
    }
    if (((Fighter *)obj->owner)->hitstop) {
        return;
    }
    obj->rot.z = (obj->rot.z + 1456) & 0xffff;
    switch (obj->state) {
    case 0:
        if (((Fighter *)obj->owner)->step == 2) {
            if (obj->count_a == 0) {
                math_vec3_sub(&obj->part[0]->scale, &obj->part[0]->scale,
                              &k_falcon_atk68_ring_scale_step);
                if (obj->part[0]->scale.x <= 0.79999995f) {
                    obj->part[0]->scale = k_falcon_atk68_ring_tick_scale;
                    obj->count_a ^= 1;
                }
            } else {
                math_vec3_add(&obj->part[0]->scale, &obj->part[0]->scale,
                              &k_falcon_atk68_ring_scale_step);
                if (obj->part[0]->scale.x >= 1.0f) {
                    obj->part[0]->scale = k_falcon_atk68_ring_scale;
                    obj->count_a ^= 1;
                }
            }
            if (obj->part[2]->scale.y < 1.0f) {
                obj->part[2]->scale.y += 0.19999999f;
            }
        } else {
            obj->part[0]->scale = k_falcon_atk68_ring_scale;
            obj->part[2]->scale.y = 0.0f;
            obj->visible = 0;
            obj->state++;
        }
        break;
    case 1:
        if (((Fighter *)obj->owner)->step == 2) {
            obj->visible = 1;
            obj->state = 0;
        }
        break;
    case 4:
    case 5:
        obj_destroy(obj);
        break;
    }
}
