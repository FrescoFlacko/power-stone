/* @unit 0c0acc54-0c0ace1c */
/* Pieces of a breaking wall: movement. */
#include "game/globals.h"
#include "game/protos.h"

#define KIND(o) (*(signed char *)&(o)->count_a)

/* Ten pieces fly away from the centre of the wall, then fall and fade. */
void fx_update_debris_10(GameObject *obj)
{
    Vec3 dir;
    ObjPart *part;
    int i;

    switch (obj->state) {
    case 0:
        obj->state++;
        for (i = 0; i < 10; i++) {
            part = obj->part[i];
            dir.x = part->pos.x - k_stage_debris10_centers[KIND(obj)].x;
            dir.y = part->pos.y - k_stage_debris10_centers[KIND(obj)].y;
            dir.z = part->pos.z - k_stage_debris10_centers[KIND(obj)].z;
            math_vec3_normalize_fast(&dir);
            part->vel.x = dir.x * 10.0f;
            part->vel.y = dir.y * 10.0f;
            part->vel.z = dir.z * 10.0f;
        }
        break;
    case 1:
        for (i = 0; i < 10; i++) {
            part = obj->part[i];
            part->pos.x += part->vel.x;
            part->pos.y += part->vel.y;
            part->pos.z += part->vel.z;
        }
        if (++obj->timer > 10) {
            obj->state++;
            obj->timer = 0;
            for (i = 0; i < 10; i++) {
                part = obj->part[i];
                part->vel.x = 0.0f;
                part->vel.y = 0.0f;
                part->vel.z = 0.0f;
            }
        }
        break;
    case 2:
        for (i = 0; i < 10; i++) {
            part = obj->part[i];
            part->vel.y += -1.0f;
            part->pos.y += part->vel.y;
            part->color.a -= part->color.a * 0.049999997f;
        }
        if (++obj->timer >= 30)
            obj->state++;
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
