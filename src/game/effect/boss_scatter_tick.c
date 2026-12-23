/* @unit 0c040260-0c040550 -macsave=1 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

#define RAND(n) ((unsigned int)(math_rand_float() * 255.0f) % (n))

void fx_emit_part_boss_scatter(GameObject *o)
{
    ObjPart *p;

    if (--o->timer == 0) {
        if (o->part[o->count_a]->active == 0) {
            o->timer = 1;
            o->count_b++;
            p = o->part[o->count_a];
            o->count_a = (o->count_a + 1) % 10;
            p->active = 1;
            (*(Vec3 *)&p->color.r) = k_boss_scatter_zero;
            p->pos.x = (float)(RAND(21U) * 50) - 500.0f;
            p->pos.y = (float)(RAND(21U) * 50) - 500.0f;
            p->pos.z = (float)(RAND(21U) * 50) - 500.0f;
            p->vel.x = -(p->pos.x / 20.0f);
            p->vel.y = -(p->pos.y / 20.0f);
            p->vel.z = -(p->pos.z / 20.0f);
            p->rot.x = 20;
        } else {
            o->timer = 1;
        }
    }
}

char fx_move_parts_boss_scatter(GameObject *o)
{
    ObjPart *p;
    int i;

    for (i = 0; i < 10; i++) {
        if (o->part[i]->active) {
            p = o->part[i];
            if (p->color.r < 1.0f) {
                p->color.r += 0.125f;
                p->color.g += 0.125f;
                if ((p->color.b += 0.125f) >= 1.0f) {
                    (*(Vec3 *)&p->color.r) = k_boss_scatter_one;
                }
            }
            math_vec3_add(&p->pos, &p->pos, &p->vel);
            if (--p->rot.x == 0) {
                p->active = 0;
                o->count_b--;
            }
        }
    }
    return o->count_b;
}

void fx_tick_boss_scatter(GameObject *o)
{
    if (((GameObject *)((Fighter *)o->owner))->active == 0) {
        o->state = 3;
    }
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 1;
        o->count_a = 0;
        o->count_b = 0;
    case 1:
        fx_emit_part_boss_scatter(o);
        fx_move_parts_boss_scatter(o);
        if (((GameObject *)((Fighter *)o->owner))->count_c != 0) {
            o->state++;
        }
        break;
    case 2:
        if (fx_move_parts_boss_scatter(o) == 0) {
            o->state++;
        }
        break;
    case 3:
        obj_destroy(o);
        break;
    }
}
