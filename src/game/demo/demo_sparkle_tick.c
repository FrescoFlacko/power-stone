/* @unit 0c029ec4-0c02a1f4 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"


void demo_spawn_falling_debris(void)
{
    GameObject *o;
    ObjPart *part;
    int i, j;

    for (j = 0; j < 5; j++) {
        if ((o = obj_create(5, 1, 10, 0)) != 0) {
            o->update = demo_tick_falling_debris;
            o->active = 1;
            o->slot = 2;
            o->visible = 1;
            o->flags = 15;
            o->prio = 0;
            o->pos.z = 0.0f;
            o->pos.y = 0.0f;
            o->pos.x = 0.0f;
            o->rot.x = o->rot.y = o->rot.z = 0;
            for (i = 0; i < o->nparts; i++) {
                part = o->part[i];
                part->active = 1;
                part->f01 = 0;
                part->flags = 31;
                obj_part_set_model(part, g_res_syukyaku, 73);
            }
        }
    }
}

void demo_tick_jitter_sparkle(GameObject *o)
{
    ObjPart *part;
    int i;
    float f;
    unsigned int n;

    switch (o->state) {
    case 0:
        o->flags |= 0x200;
        o->state++;
        break;
    }
    if (o->count_a > 0) {
        o->count_a--;
        if (o->count_a == 0) {
            for (i = 0; i < o->nparts; i++) {
                part = o->part[i];
                part->rot.z = part->rvel.y;
                part->pos.y =
                    (float)(o->timer % 3 - 1) * ((unsigned int)(math_rand_float() * 255.0f) % 3);
                part->pos.x =
                    (float)(o->timer % 3 - 1) * ((unsigned int)(math_rand_float() * 255.0f) % 2);
            }
        } else {
            for (i = 0; i < o->nparts; i++) {
                part = o->part[i];
                part->rot.z += part->rvel.z;
                part->pos.y =
                    (float)(o->timer % 3 - 1) * ((unsigned int)(math_rand_float() * 255.0f) % 3);
                part->pos.x =
                    (float)(o->timer % 3 - 1) * ((unsigned int)(math_rand_float() * 255.0f) % 2);
            }
        }
    }
    if (!((unsigned int)(math_rand_float() * 255.0f) % 8)) {
        o->tint.x = o->tint.y = o->tint.z = 0.5f;
    } else {
        o->tint.x = o->tint.y = o->tint.z = 1.0f;
    }
    if (--o->timer <= 0)
        obj_destroy(o);
}
