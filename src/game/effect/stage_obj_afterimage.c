/* @unit 0c04a8ec-0c04aa24 -extra=a=400 */
#define OWN_obj_part_set_model
#include "game/globals.h"
#include "game/protos.h"

typedef struct Obj Obj;
struct Obj {
    unsigned char f0, f1, f2, f3, f4, f5;
    short f6;
    char f8;
    unsigned char f9, fa, fb;
    char pad0c[4];
    void (*update)(Obj *);
    char pad14[0x20 - 0x14];
    Vec3 pos;
    Rot3 rot;
    char pad38[0x50 - 0x38];
    Vec3 f50;
    float f5c;
    float f60, f64, f68;
    char pad6c[0xec - 0x6c];
    short fec;
    char padee[0x118 - 0xee];
    int f118;
    char pad11c[0x2e0 - 0x11c];
    ObjPart *part;
};
extern void obj_part_set_model(ObjPart *, void *, char);

void fx_tick_stage_model_fade(Obj *o);

void fx_spawn_stage_model_fade(Obj *src, int arg)
{
    Obj *o;
    ObjPart *part;

    if ((o = (Obj *)obj_create(5, 0, 1, 0)) != 0) {
        o->f0 = 1;
        o->f1 = 1;
        o->f3 = 2;
        o->f6 = 0x40f;
        o->f5 = 25;
        o->f8 = 0;
        o->f9 = 0;
        o->fa = 0;
        o->fb = 0;
        o->update = fx_tick_stage_model_fade;
        o->pos = src->pos;
        o->rot = src->rot;
        o->f50 = src->f50;
        o->f5c = 0.5f;
        o->f60 = 1.0f;
        o->f64 = 1.0f;
        o->f68 = 1.0f;
        o->f118 = src->f118;
        part = o->part;
        obj_part_set_model(part, g_res_kyoutsuu, 0);
        part->model = arg;
        part->active = 1;
        part->flags = 15;
    }
}

void fx_stage_model_fade_phase0(Obj *o)
{
    o->f8++;
    o->fec = 0;
}

void fx_stage_model_fade_phase1(Obj *o)
{
    if (++o->fec == 5) {
        o->f8++;
    }
    o->f5c -= 0.099999994f;
}

void fx_stage_model_fade_phase2(Obj *o)
{
    obj_destroy((GameObject *)o);
}

void fx_tick_stage_model_fade(Obj *o)
{
    switch (o->f8) {
    case 0:
        fx_stage_model_fade_phase0(o);
        break;
    case 1:
        fx_stage_model_fade_phase1(o);
        break;
    case 2:
        fx_stage_model_fade_phase2(o);
        break;
    }
}
