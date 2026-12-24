/* @unit 0c029bc0-0c029ec4 -extra=a=400 */
/* Attract demo: update of the falling debris */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

#define RAND128() ((unsigned int)(math_rand_float() * RAND_SPAN) % 128U)

/* Moves the falling, spinning debris of the demo */
void demo_tick_falling_debris(GameObject *obj)
{
    ObjPart *part;
    int i;

    switch (obj->state) {
    case 0:
        obj->state++;
        if (g_render_frame_skip_on) {
            obj->timer = 75;
        } else {
            obj->timer = 90;
        }
        obj->count_a = obj->count_b = 0;
        for (i = 0; i < obj->nparts; i++) {
            part = obj->part[i];
            part->pos.x = -((float)RAND128() * 3.0f);
            part->pos.y = (float)RAND128() * 1.5f + 240.0f;
            part->pos.z = 16.0f;
            part->vel.x = (float)RAND128() * 1.0f / 32.0f;
            part->vel.y = -((float)RAND128() * 1.0f) / 16.0f - 2.0f;
            part->vel.z = 0.0f;
            part->rvel.x = (RAND128() - 64) * 8;
            part->rvel.y = (RAND128() - 64) * 8;
            part->rvel.z = (RAND128() - 64) * 8;
        }
        break;
    }
    for (i = 0; i < obj->nparts; i++) {
        part = obj->part[i];
        math_vec3i_add(&part->rot, &part->rot, &part->rvel);
        math_vec3_add(&part->pos, &part->pos, &part->vel);
    }
    if (obj->timer < 20) {
        for (i = 0; i < obj->nparts; i++) {
            part = obj->part[i];
            part->scale.x -= 0.049999997f;
            part->scale.y = part->scale.z = part->scale.x;
        }
    }
    if (--obj->timer <= 0) {
        obj_destroy(obj);
    }
}
