/* @unit 0c03a58c-0c03a918 -extra=a=400 */

#include "game/globals.h"
#include "game/protos.h"


#define DEG2ANG(x) ((int)((float)(x)*65536.0f / 360.0f + 0.5f) & 0xFFFF)

void fx_ayame_state22_phase1(GameObject *o)
{
    int i;
    ObjPart *p;

    switch (o->state) {
    case 0:
        p = o->part[0];
        p->pos.x = 91.0f;
        p->pos.y = 10.0f;
        p->pos.z = 160.0f;
        p->rot.y = 0x8FA6;
        for (i = 1; i < 6; i++) {
            o->part[i]->pos = k_fx_ayame_state22_phase0_pos[i];
            o->part[i]->rot = k_fx_ayame_state22_phase0_rot[i];
        }
        o->state++;
        break;
    case 1:
        p = o->part[0];
        p->pos.x += -51.0f / 44.0f;
        p->pos.y = _builtin_fabsf(math_sin_angle16(DEG2ANG((o->timer * 16) % 360))) * 20.0f;
        p->pos.z += -57.0f / 44.0f;
        p->rot.x =
            DEG2ANG(_builtin_fabsf(math_sin_angle16(DEG2ANG((o->timer * 20) % 360))) * 60.0f);
        if (++o->timer >= 44) {
            o->state++;
            p->rot.x = 0;
            p->rot.y = 0xA001;
            o->part[5]->active = 0;
        }
        break;
    case 2:
        p = o->part[0];
        p->pos.x += -167.0f / 38.0f;
        p->pos.y += 276.0f / 38.0f;
        p->pos.z += -2.75f;
        for (i = 1; i < 6; i++) {
            o->part[i]->rot.x = DEG2ANG((k_ayame_state22_rot_to[i].x - k_ayame_state22_rot_from[i].x) *
                                        math_sin_angle16(DEG2ANG(o->timer * 12)));
            o->part[i]->rot.y = DEG2ANG((k_ayame_state22_rot_to[i].y - k_ayame_state22_rot_from[i].y) *
                                        math_sin_angle16(DEG2ANG(o->timer * 12)));
            o->part[i]->rot.z = DEG2ANG((k_ayame_state22_rot_to[i].z - k_ayame_state22_rot_from[i].z) *
                                        math_sin_angle16(DEG2ANG(o->timer * 12)));
        }
        if (++o->timer >= 120) {
            o->state++;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}
