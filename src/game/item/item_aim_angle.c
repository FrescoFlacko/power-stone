/* @unit 0c05d254-0c05d338 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    Vec3 v[2];
    char p18[0xB0 - 0x18];
} CamRecordView;
typedef struct {
    CamRecordView rec[2];
} Cams;

void item_chest_fade_near_camera(GameObject *o)
{
    ObjPart *part;
    Vec3 *eye;
    float dx, dz, d;
    int i;

    eye = (Vec3 *)&((Cams *)g_cam_records)->rec[1] + 1;
    dx = eye->x - o->pos.x;
    dz = eye->z - o->pos.z;
    d = math_signed_sqrt(dx * dx + dz * dz);
    if (d < 200.0f) {
        o->visible = 0;
        return;
    }
    d -= 200.0f;
    if (0U) {
        o = 0;
    }
    for (i = 0; i < 5; i++) {
        part = o->part[i];
        if (d < 300.0f) {
            part->flags |= 0x400;
            part->color.a = d / 300.0f;
        } else {
            part->flags &= 0xFBFF;
        }
    }
    for (; i < 7; i++) {
        part = o->part[i];
        if (d < 300.0f) {
            part->color.r = d / 300.0f;
            part->color.g = part->color.r;
            part->color.b = part->color.r;
        } else {
            part->color.r = 1.0f;
            part->color.g = 1.0f;
            part->color.b = 1.0f;
        }
    }
    o->visible = 1;
}
