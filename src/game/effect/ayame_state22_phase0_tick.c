/* @unit 0c03a278-0c03a58c */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

#define DEG(x) ((int)((x)*ANGLE_TURN / DEGREES_TURN + 0.5f) & 0xFFFF)

/* First jointed model of Ayame's state 22 attack */
void fx_ayame_state22_phase0(GameObject *obj)
{
    ObjPart *part;
    int i;

    switch (obj->state) {
    case 0:
        obj->state++;
        part = obj->part[0];
        part->pos.x = -35.0f;
        part->pos.y = 10.0f;
        part->pos.z = 57.0f;
        part->rot.y = 0x31C7;
        for (i = 1; i < 6; i++) {
            obj->part[i]->pos = k_fx_ayame_state22_phase0_pos[i];
            obj->part[i]->rot = k_fx_ayame_state22_phase0_rot[i];
        }
        break;
    case 1:
        part = obj->part[0];
        part->rot.x =
            DEG(_builtin_fabsf(math_sin_angle16(DEG((float)(obj->timer * 20 % 360)))) * 60.0f);
        if (++obj->timer >= 41) {
            obj->state++;
            part->rot.x = 0;
            obj->part[5]->active = 0;
        }
        break;
    case 2:
        part = obj->part[0];
        part->pos.x += 5.0f;
        part->pos.y += 5.69620228f;
        part->pos.z += 0.493670881f;
        for (i = 1; i < 6; i++) {
            obj->part[i]->rot.x =
                DEG((k_ayame_state22_rot_to[i].x - k_ayame_state22_rot_from[i].x) *
                    math_sin_angle16(DEG((float)(obj->timer * 12))));
            obj->part[i]->rot.y =
                DEG((k_ayame_state22_rot_to[i].y - k_ayame_state22_rot_from[i].y) *
                    math_sin_angle16(DEG((float)(obj->timer * 12))));
            obj->part[i]->rot.z =
                DEG((k_ayame_state22_rot_to[i].z - k_ayame_state22_rot_from[i].z) *
                    math_sin_angle16(DEG((float)(obj->timer * 12))));
        }
        if (++obj->timer >= 120) {
            obj->state++;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
