/* @unit 0c029bc0-0c029ec4 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

#define RAND128() ((unsigned int)(math_rand_float() * 255.0f) % 128U)

void demo_tick_falling_debris(GameObject *o)
{
    ObjPart *p;
    int i;

    switch (o->state) {
    case 0:
        o->state++;
        if (g_render_frame_skip_on) {
            o->timer = 75;
        } else {
            o->timer = 90;
        }
        o->count_a = o->count_b = 0;
        for (i = 0; i < o->nparts; i++) {
            p = o->part[i];
            p->pos.x = -((float)RAND128() * 3.0f);
            p->pos.y = (float)RAND128() * 1.5f + 240.0f;
            p->pos.z = 16.0f;
            p->vel.x = (float)RAND128() * 1.0f / 32.0f;
            p->vel.y = -((float)RAND128() * 1.0f) / 16.0f - 2.0f;
            p->vel.z = 0.0f;
            p->rvel.x = (RAND128() - 64) * 8;
            p->rvel.y = (RAND128() - 64) * 8;
            p->rvel.z = (RAND128() - 64) * 8;
        }
        break;
    }
    for (i = 0; i < o->nparts; i++) {
        p = o->part[i];
        math_vec3i_add(&p->rot, &p->rot, &p->rvel);
        math_vec3_add(&p->pos, &p->pos, &p->vel);
    }
    if (o->timer < 20) {
        for (i = 0; i < o->nparts; i++) {
            p = o->part[i];
            p->scale.x -= 0.049999997f;
            p->scale.y = p->scale.z = p->scale.x;
        }
    }
    if (--o->timer <= 0) {
        obj_destroy(o);
    }
}
