/* @unit 0c03fab4-0c03fd08 -macsave=1 -extra=a=400 */

#define OWN_obj_part_set_model
#include "game/globals.h"
#include "game/protos.h"

typedef struct Obj Obj;
struct Obj {
    unsigned char f0;
    unsigned char f1;
    unsigned char f2;
    signed char id;
    signed char f4;
    unsigned char f5;
    short f6;
    signed char phase;
    char pad09[0x10 - 9];
    void (*update)(Obj *);
    char pad14[0x1c - 0x14];
    Obj *owner;
    Vec3 pos;
    Rot3 rot;
    char pad38[0x40 - 0x38];
    float rad;
    char pad44[0x50 - 0x44];
    Vec3 scale;
    char pad5c[0xec - 0x5c];
    short timer;
    char padee[0x118 - 0xee];
    int f118;
    char pad11c[0x2e0 - 0x11c];
    ObjPart *part[3];
    char pad2ec[0x300 - 0x2ec];
    Joint mats[8][20];
    char pad7100[0x71f3 - 0x300 - 8 * 20 * 0xB0];
    signed char f71f3;
};

extern void obj_part_set_model(ObjPart *, void *, char);

void fx_tick_valgas_shrinkring(Obj *o);

void fx_spawn_valgas_shrinkring(Obj *owner)
{
    Obj *o;
    ObjPart *p;
    int i;
    int ang;

    if ((o = (Obj *)obj_create(5, 1, 3, 0)) != 0) {
        o->f0 = 1;
        o->id = owner->id;
        o->f1 = 1;
        o->f6 = 41;
        o->f5 = 25;
        o->update = fx_tick_valgas_shrinkring;
        o->scale = k_valgas_shrinkring_scale;
        o->rot = k_valgas_shrinkring_rot;
        o->f118 = 0;
        o->owner = owner;
        o->rad = 200.0f;
        ang = 0;
        for (i = 0; i < 3; i++) {
            p = o->part[i];
            p->active = 1;
            obj_part_set_model(p, g_res_kyoutsuu, i + 89);
            p->flags = 31;
            p->pos.x = math_cos_angle16(ang) * o->rad;
            p->pos.y = math_sin_angle16(ang) * o->rad;
            p->pos.z = 0.0f;
            p->rvel.z = ang;
            ang = (unsigned short)(ang + 0x5555);
        }
    }
}

void fx_tick_valgas_shrinkring(Obj *o)
{
    ObjPart *p;
    int i;

    o->pos.x = 0.0f;
    o->pos.y = 30.0f;
    o->pos.z = 30.0f;
    math_mat_transform_point(&o->pos, &o->owner->mats[o->owner->f71f3][0]);
    switch (o->phase) {
    case 0:
        o->phase++;
        o->timer = 30;
    case 1:
        o->rot.z = (unsigned short)(o->rot.z + 3640);
        o->rad -= 6.66666651f;
        for (i = 0; i < 3; i++) {
            p = o->part[i];
            p->rot.z = (unsigned short)(-o->rot.z);
            p->pos.x = math_cos_angle16(p->rvel.z) * o->rad;
            p->pos.y = math_sin_angle16(p->rvel.z) * o->rad;
            p->scale.x -= 0.0166666657f;
            p->scale.y -= 0.0166666657f;
            p->scale.z -= 0.0166666657f;
        }
        if (--o->timer == 0) {
            o->phase++;
        }
        break;
    case 2:
        obj_destroy((GameObject *)o);
        break;
    }
}
