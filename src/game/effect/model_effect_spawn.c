/* @unit 0c047c6c-0c047df4 -extra=a=400 */

#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    float r, g, b, a;
} Vec4;

typedef struct {
    char pad00[8];
    Vec3 v08;
    char pad14[0x28 - 0x14];
    Vec3 v28;
    char pad34[0x3c - 0x34];
    int f3c;
    char pad40[4];
    Vec4 c44;
    Vec4 c54;
    int f64;
    char pad68[4];
    int f6c;
    char pad70[0x670 - 0x70];
    int f670;
    int f674;
} ModelData;

typedef struct {
    unsigned char active;
    unsigned char f01;
    short flags;
    Vec3 pos;
    char pad10[0x50 - 0x10];
    float mat50[16];
    void *f90;
    char pad94[0x9c - 0x94];
    ModelData *f9c;
    char pada0[4];
    char buf[0x680];
} ObjPartView;

typedef struct Obj Obj;
struct Obj {
    unsigned char f0, f1, f2;
    signed char id;
    unsigned char f4, f5;
    short f6;
    signed char f8, f9, fa;
    char pad0b[0x20 - 0x0b];
    Vec3 pos;
    char pad2c[0x5c - 0x2c];
    Vec4 col5c;
    float mat6c[16];
    char padac[0xee - 0xac];
    short fee;
    char padf0[0x2e0 - 0xf0];
    ObjPartView *part;
};

extern void obj_part_set_model_only(ObjPartView *p, void *a2, int a3);

Obj *fx_spawn_model_effect(signed char id, void *a1, void *a2, int a3, Vec4 *a4, short a5,
                           signed char a6, Vec3 *a7, Vec3 *a8)
{
    Obj *o;
    ObjPartView *part;

    if ((o = (Obj *)obj_create(5, 1, 1, 1)) != 0) {
        o->f0 = 1;
        o->id = id;
        o->f1 = 0;
        o->f6 = 0x200;
        o->f5 = 0;
        o->col5c = *a4;
        o->fee = a5;
        o->fa = a6;
        o->pos = *a7;
        o->part->pos = *a8;
        part = o->part;
        part->active = 1;
        part->flags = 0;
        obj_part_set_model_only(part, a2, a3);
        memcpy((void *)(((int)part->buf + 4) & -8), part->f9c, 0x678);
        part->f9c = (ModelData *)(((int)part->buf + 4) & -8);
        part->f90 = a1;
        nlSelectMatrixStack(1);
        nlUnitMatrix();
        nlStoreMatrix(part->mat50);
        nlStoreMatrix(o->mat6c);
        part->f9c->f64 = 0x608;
        part->f9c->f6c = 48;
        part->f9c->f670 = 0;
        part->f9c->f674 = 48;
        part->f9c->v08 = k_fx_model_effect_zero;
        part->f9c->v28 = k_fx_model_effect_zero;
        part->f9c->f3c = -1;
        part->f9c->c44 = o->col5c;
        part->f9c->c54 = o->col5c;
        return o;
    }
    return 0;
}
