/* @unit 0c033ba8-0c033cd0 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct Obj Obj;
struct Obj {
    unsigned char active; /* 0x000 */
    signed char visible; /* 0x001 */
    unsigned char cls;
    signed char id; /* 0x003 */
    signed char kind; /* 0x004 */
    unsigned char prio; /* 0x005 */
    short flags; /* 0x006 */
    signed char state; /* 0x008 */
    signed char sub; /* 0x009 */
    signed char step; /* 0x00A */
    signed char fb; /* 0x00B */
    signed char fc;
    signed char fd;
    signed char fe; /* 0x00E */
    signed char ff; /* 0x00F */
    void (*update)(Obj *); /* 0x010 */
    char p14[4];
    Obj *next; /* 0x018 */
    Obj *owner; /* 0x01C */
    Vec3 pos; /* 0x020 */
    Rot3 rot; /* 0x02C */
    Vec3 vel; /* 0x038 */
    Vec3 acc; /* 0x044 */
    Vec3 scale; /* 0x050 */
    float alpha; /* 0x05C */
    Vec3 tint; /* 0x060 */
    char p6c[0xEC - 0x6C];
    short timer; /* 0x0EC */
    short fee;
    short ff0;
    short ff2;
    char pf4[0x101 - 0xF4];
    signed char f101, f102, f103, f104, f105, f106, f107, f108, f109, f10a;
    char p10b[0x118 - 0x10B];
    void *f118; /* 0x118 */
    char p11c[0x270 - 0x11C];
    float f270, f274, f278; /* 0x270 */
    char p27c[0x2A8 - 0x27C];
    signed char f2a8; /* 0x2A8 */
    char p2a9[0x2D4 - 0x2A9];
    float ground; /* 0x2D4 */
    signed char f2d8; /* 0x2D8 */
    signed char f2d9, f2da, f2db;
    signed char nparts; /* 0x2DC */
    char p2dd[0x2E0 - 0x2DD];
    ObjPart *part[10]; /* 0x2E0 */
    signed char f308[20]; /* 0x308 */
};
#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*24))
extern void fx_tick_ryoma_blade_trail(Obj *o);

void fx_spawn_ryoma_blade_trail(Obj *owner, int a, int b)
{
    Obj *o;
    ObjPart *p;
    int i;

    if ((o = (Obj *)obj_create(5, 1, 10, 0)) != 0) {
        o->active = 1;
        o->id = owner->id;
        o->visible = 0;
        o->flags = 0x41F;
        o->prio = 25;
        o->update = fx_tick_ryoma_blade_trail;
        o->pos = owner->pos;
        o->scale.x = o->scale.y = o->scale.z = 0.0f;
        o->alpha = 1.0f;
        o->fee = a;
        o->ff0 = o->ff2 = b;
        o->step = 0;
        o->part[0]->active = 1;
        o->part[0]->flags = 31;
        obj_part_set_model(o->part[0], SPR(o->id), 7);
        for (i = 1; i < o->nparts; i++) {
            p = o->part[i];
            p->active = 0;
            p->flags = 0x41F;
            obj_part_set_model(p, SPR(o->id), 8);
            p->scale.y = 0.0f;
            p->color.a = 1.0f;
        }
    }
}
