/* @unit 0c05d254-0c05d338 */
/* Treasure chest: fades when it is close to the camera. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    Vec3 v[2];
    char p18[0xB0 - 0x18];
} CamRecordView;
typedef struct {
    CamRecordView rec[2];
} Cams;

/* Fades a chest that is close to the camera */
void item_chest_fade_near_camera(GameObject *obj)
{
    ObjPart *part;
    Vec3 *eye;
    float dx, dz, dist;
    int i;

    eye = (Vec3 *)&((Cams *)g_cam_records)->rec[1] + 1;
    dx = eye->x - obj->pos.x;
    dz = eye->z - obj->pos.z;
    dist = math_signed_sqrt(dx * dx + dz * dz);
    if (dist < 200.0f) {
        obj->visible = 0;
        return;
    }
    dist -= 200.0f;
    if (0U) { /* no effect: steers SHC's registers */
        obj = 0;
    }
    for (i = 0; i < 5; i++) {
        part = obj->part[i];
        if (dist < 300.0f) {
            part->flags |= DRAW_ALPHA;
            part->color.a = dist / 300.0f;
        } else {
            part->flags &= DRAW_ALPHA_OFF;
        }
    }
    for (; i < 7; i++) {
        part = obj->part[i];
        if (dist < 300.0f) {
            part->color.r = dist / 300.0f;
            part->color.g = part->color.r;
            part->color.b = part->color.r;
        } else {
            part->color.r = 1.0f;
            part->color.g = 1.0f;
            part->color.b = 1.0f;
        }
    }
    obj->visible = 1;
}
