/* @unit 0c03dca8-0c03de24 -extra=a=400 */

#include "game/globals.h"
#include "game/protos.h"

typedef struct Obj Obj;
struct Obj {
    unsigned char active, visible, f2;
    signed char id;
    signed char kind;
    unsigned char prio;
    short flags;
    signed char phase, f9, fa, fb;
    char p0c[0x10 - 0x0C];
    void (*update)(Obj *);
    char p14[0x1C - 0x14];
    Obj *owner;
    Vec3 pos;
    Rot3 rot;
    Vec3 vel;
    Vec3 acc;
    Vec3 scale;
    char p5c[0x6C - 0x5C];
    char f6c[0xEC - 0x6C];
    short fec, fee;
    char pf0[0x118 - 0xF0];
    void *f118;
    char p11c[0x2E0 - 0x11C];
    ObjPart *part[1];
    char p2e4[0x71BA - 0x2E4];
    signed char f71ba;
};

#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*24))
void fx_tick_valgas_muzzle_flash(Obj *o);

void fx_spawn_valgas_muzzle_flash(Obj *owner)
{
    Obj *o;
    ObjPart *p;

    if ((o = (Obj *)obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->id = owner->id;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        o->update = fx_tick_valgas_muzzle_flash;
        o->pos = k_valgas_muzzle_flash_pos;
        o->scale.x = o->scale.y = o->scale.z = 0.5f;
        o->rot = k_valgas_muzzle_flash_rot;
        o->f118 = owner->f6c;
        o->owner = owner;
        p = o->part[0];
        p->active = 1;
        obj_part_set_model(p, SPR(owner->id), 3);
        p->flags = 0x41F;
        p->scale.x = p->scale.y = 0.75f;
        p->scale.z = 0.0f;
        p->pos.z = 200.0f;
        p->pos.y = 230.0f;
        p->rot.x = -5461;
        p->color.a = 1.0f;
    }
}

void fx_tick_valgas_muzzle_flash(Obj *o)
{
    ObjPart *p;

    p = o->part[0];
    p->scale.z += 0.5f;
    if (o->owner->f71ba != 11) {
        o->phase = 3;
    }
    switch (o->phase) {
    case 0:
        o->phase++;
        o->fec = 4;
    case 1:
        if (--o->fec == 0) {
            o->phase++;
        }
        break;
    case 2:
        if ((p->color.a -= 0.125f) <= 0.0f) {
            o->phase++;
        }
        break;
    case 3:
        obj_destroy((GameObject *)o);
        break;
    }
}
