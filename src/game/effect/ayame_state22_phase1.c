/* @unit 0c03a58c-0c03a918 -extra=a=400 */

#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"


#define DEG2ANG(x) ((int)((float)(x)*ANGLE_TURN / DEGREES_TURN + 0.5f) & 0xFFFF)

/* Moves the entrance model set. It bobs and rocks towards its landing spot for 44 frames, then
   part 0 flies off up and away while the other parts swing between two table poses, until frame
   120. */
void fx_ayame_state22_phase1(GameObject *obj)
{
    int i;
    ObjPart *part;

    switch (obj->state) {
    case 0:
        part = obj->part[0];
        part->pos.x = 91.0f;
        part->pos.y = 10.0f;
        part->pos.z = 160.0f;
        part->rot.y = 0x8FA6;
        for (i = 1; i < 6; i++) {
            obj->part[i]->pos = k_fx_ayame_state22_phase0_pos[i];
            obj->part[i]->rot = k_fx_ayame_state22_phase0_rot[i];
        }
        obj->state++;
        break;
    case 1:
        part = obj->part[0];
        part->pos.x += -51.0f / 44.0f;
        part->pos.y = _builtin_fabsf(math_sin_angle16(DEG2ANG((obj->timer * 16) % 360))) * 20.0f;
        part->pos.z += -57.0f / 44.0f;
        part->rot.x =
            DEG2ANG(_builtin_fabsf(math_sin_angle16(DEG2ANG((obj->timer * 20) % 360))) * 60.0f);
        if (++obj->timer >= 44) {
            obj->state++;
            part->rot.x = 0;
            part->rot.y = 0xA001;
            obj->part[5]->active = 0;
        }
        break;
    case 2:
        part = obj->part[0];
        part->pos.x += -167.0f / 38.0f;
        part->pos.y += 276.0f / 38.0f;
        part->pos.z += -2.75f;
        for (i = 1; i < 6; i++) {
            obj->part[i]->rot.x =
                DEG2ANG((k_ayame_state22_rot_to[i].x - k_ayame_state22_rot_from[i].x) *
                        math_sin_angle16(DEG2ANG(obj->timer * 12)));
            obj->part[i]->rot.y =
                DEG2ANG((k_ayame_state22_rot_to[i].y - k_ayame_state22_rot_from[i].y) *
                        math_sin_angle16(DEG2ANG(obj->timer * 12)));
            obj->part[i]->rot.z =
                DEG2ANG((k_ayame_state22_rot_to[i].z - k_ayame_state22_rot_from[i].z) *
                        math_sin_angle16(DEG2ANG(obj->timer * 12)));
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
