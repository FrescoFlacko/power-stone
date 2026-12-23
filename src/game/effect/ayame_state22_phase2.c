/* @unit 0c03a918-0c03adf8 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

#define DEG(d) ((int)((float)(d)*65536.0f / 360.0f + 0.5f) & 0xFFFF)

void fx_ayame_state22_phase2(GameObject *o)
{
    ObjPart *part;
    int i;

    switch (o->state) {
    case 0:
        part = o->part[0];
        part->pos.x = 179.0f;
        part->pos.y = 139.0f;
        part->pos.z = -99.0f;
        part->rot.y = DEG(-50.0f);
        for (i = 1; i < 6; i++) {
            o->part[i]->pos = k_fx_ayame_state22_phase0_pos[i];
            o->part[i]->rot = k_fx_ayame_state22_phase0_rot[i];
        }
        o->part[5]->active = 0;
        o->state++;
        break;
    case 1:
        part = o->part[0];
        part->pos.x += (50.0f - 179.0f) / 55.0f;
        part->pos.y += (9.0f - 139.0f) / 55.0f;
        part->pos.z += (12.0f - -99.0f) / 55.0f;
        for (i = 1; i < 6; i++) {
            o->part[i]->rot.x = DEG((k_ayame_state22_rot_to[i].x - k_ayame_state22_rot_from[i].x) *
                                    math_sin_angle16(DEG(o->timer * 12)));
            o->part[i]->rot.y = DEG((k_ayame_state22_rot_to[i].y - k_ayame_state22_rot_from[i].y) *
                                    math_sin_angle16(DEG(o->timer * 12)));
            o->part[i]->rot.z = DEG((k_ayame_state22_rot_to[i].z - k_ayame_state22_rot_from[i].z) *
                                    math_sin_angle16(DEG(o->timer * 12)));
        }
        if (++o->timer >= 55) {
            o->state++;
            for (i = 1; i < 6; i++) {
                o->part[i]->pos = k_fx_ayame_state22_phase0_pos[i];
                o->part[i]->rot = k_fx_ayame_state22_phase0_rot[i];
            }
            o->part[5]->active = 1;
        }
        break;
    case 2:
        part = o->part[0];
        part->pos.x += (47.0f - 50.0f) / 6.0f;
        part->pos.y += (9.0f - 9.0f) / 6.0f;
        part->pos.z += 0.3333333224f;
        if (++o->timer >= 61) {
            o->state++;
            part->rot.y = DEG(-45.0f);
            o->part[5]->active = 0;
        }
        break;
    case 3:
        part = o->part[0];
        part->pos.x += -2.745762658f;
        part->pos.y += (341.0f - 9.0f) / 59.0f;
        part->pos.z += 3.728813481f;
        for (i = 1; i < 6; i++) {
            o->part[i]->rot.x = DEG((k_ayame_state22_rot_to[i].x - k_ayame_state22_rot_from[i].x) *
                                    math_sin_angle16(DEG(o->timer * 12)));
            o->part[i]->rot.y = DEG((k_ayame_state22_rot_to[i].y - k_ayame_state22_rot_from[i].y) *
                                    math_sin_angle16(DEG(o->timer * 12)));
            o->part[i]->rot.z = DEG((k_ayame_state22_rot_to[i].z - k_ayame_state22_rot_from[i].z) *
                                    math_sin_angle16(DEG(o->timer * 12)));
        }
        if (++o->timer >= 120)
            o->state++;
        break;
    default:
        obj_destroy(o);
        break;
    }
}
