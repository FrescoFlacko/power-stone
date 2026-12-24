/* @unit 0c028c88-0c028dec -extra=a=400 */
/* Attract demo: update of the shaking picture */

#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"


/* Shakes and flickers a demo picture until its time ends */
void demo_tick_picture_shake(GameObject *obj)
{
    ObjPart *part;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->flags |= DRAW_TINT;
    case 1:
        obj->timer--;
        part = obj->part[0];
        part->pos.y = (float)(obj->timer % 3 - 1) *
                      (float)(((unsigned int)(math_rand_float() * RAND_SPAN)) % 3);
        part->pos.x = (float)(obj->timer % 3 - 1) *
                      (float)(((unsigned int)(math_rand_float() * RAND_SPAN)) % 2);
        if (!(((unsigned int)(math_rand_float() * RAND_SPAN)) % 5)) {
            obj->tint.x = obj->tint.y = obj->tint.z = 0.099999994f;
        } else {
            obj->tint.x = obj->tint.y = obj->tint.z = 1.0f;
        }
        if (obj->timer <= 0) {
            obj_destroy(obj);
        }
        break;
    }
}
