/* @unit 0c0acc54-0c0ace1c */
#include "game/globals.h"
#include "game/protos.h"

#define KIND(o) (*(signed char *)&(o)->count_a)

void fx_update_debris_10(GameObject *o)
{
    Vec3 v;
    ObjPart *part;
    int i;

    switch (o->state) {
    case 0:
        o->state++;
        for (i = 0; i < 10; i++) {
            part = o->part[i];
            v.x = part->pos.x - k_stage_debris10_centers[KIND(o)].x;
            v.y = part->pos.y - k_stage_debris10_centers[KIND(o)].y;
            v.z = part->pos.z - k_stage_debris10_centers[KIND(o)].z;
            math_vec3_normalize_fast(&v);
            part->vel.x = v.x * 10.0f;
            part->vel.y = v.y * 10.0f;
            part->vel.z = v.z * 10.0f;
        }
        break;
    case 1:
        for (i = 0; i < 10; i++) {
            part = o->part[i];
            part->pos.x += part->vel.x;
            part->pos.y += part->vel.y;
            part->pos.z += part->vel.z;
        }
        if (++o->timer > 10) {
            o->state++;
            o->timer = 0;
            for (i = 0; i < 10; i++) {
                part = o->part[i];
                part->vel.x = 0.0f;
                part->vel.y = 0.0f;
                part->vel.z = 0.0f;
            }
        }
        break;
    case 2:
        for (i = 0; i < 10; i++) {
            part = o->part[i];
            part->vel.y += -1.0f;
            part->pos.y += part->vel.y;
            part->color.a -= part->color.a * 0.049999997f;
        }
        if (++o->timer >= 30)
            o->state++;
        break;
    default:
        obj_destroy(o);
        break;
    }
}
