/* @unit 0c028c88-0c028dec -extra=a=400 */

#include "game/globals.h"
#include "game/protos.h"


void demo_tick_picture_shake(GameObject *o)
{
    ObjPart *p;

    switch (o->state) {
    case 0:
        o->state++;
        o->flags |= 0x200;
    case 1:
        o->timer--;
        p = o->part[0];
        p->pos.y =
            (float)(o->timer % 3 - 1) * (float)(((unsigned int)(math_rand_float() * 255.0f)) % 3);
        p->pos.x =
            (float)(o->timer % 3 - 1) * (float)(((unsigned int)(math_rand_float() * 255.0f)) % 2);
        if (!(((unsigned int)(math_rand_float() * 255.0f)) % 5)) {
            o->tint.x = o->tint.y = o->tint.z = 0.099999994f;
        } else {
            o->tint.x = o->tint.y = o->tint.z = 1.0f;
        }
        if (o->timer <= 0) {
            obj_destroy(o);
        }
        break;
    }
}
