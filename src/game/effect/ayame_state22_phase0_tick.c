/* @unit 0c03a278-0c03a58c */
#include "game/globals.h"
#include "game/protos.h"

#define DEG(x) ((int)((x)*65536.0f / 360.0f + 0.5f) & 0xFFFF)

void fx_ayame_state22_phase0(GameObject *o)
{
    ObjPart *p;
    int i;

    switch (o->state) {
    case 0:
        o->state++;
        p = o->part[0];
        p->pos.x = -35.0f;
        p->pos.y = 10.0f;
        p->pos.z = 57.0f;
        p->rot.y = 0x31C7;
        for (i = 1; i < 6; i++) {
            o->part[i]->pos = k_fx_ayame_state22_phase0_pos[i];
            o->part[i]->rot = k_fx_ayame_state22_phase0_rot[i];
        }
        break;
    case 1:
        p = o->part[0];
        p->rot.x = DEG(_builtin_fabsf(math_sin_angle16(DEG((float)(o->timer * 20 % 360)))) * 60.0f);
        if (++o->timer >= 41) {
            o->state++;
            p->rot.x = 0;
            o->part[5]->active = 0;
        }
        break;
    case 2:
        p = o->part[0];
        p->pos.x += 5.0f;
        p->pos.y += 5.69620228f;
        p->pos.z += 0.493670881f;
        for (i = 1; i < 6; i++) {
            o->part[i]->rot.x = DEG((k_ayame_state22_rot_to[i].x - k_ayame_state22_rot_from[i].x) *
                                    math_sin_angle16(DEG((float)(o->timer * 12))));
            o->part[i]->rot.y = DEG((k_ayame_state22_rot_to[i].y - k_ayame_state22_rot_from[i].y) *
                                    math_sin_angle16(DEG((float)(o->timer * 12))));
            o->part[i]->rot.z = DEG((k_ayame_state22_rot_to[i].z - k_ayame_state22_rot_from[i].z) *
                                    math_sin_angle16(DEG((float)(o->timer * 12))));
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
