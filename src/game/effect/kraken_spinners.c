/* @unit 0c03d60c-0c03d8b0 -macsave=1 -extra=a=400 */
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"

typedef struct Obj Obj;
struct Obj {
    unsigned char active, visible, f2;
    signed char id;
    signed char kind;
    unsigned char prio;
    short flags;
    signed char phase, f9, fa, fb, fc;
    char p0d[0x10 - 0x0D];
    void (*update)(Obj *);
    char p14[0x1C - 0x14];
    Obj *owner;
    Vec3 pos;
    Rot3 rot;
    Vec3 vel;
    Vec3 acc;
    Vec3 scale;
    float alpha;
    char p60[0x6C - 0x60];
    char f6c[0xEC - 0x6C];
    short fec, fee, ff0, ff2;
    char pf4[0x101 - 0xF4];
    signed char f101, f102, f103, f104, f105, f106, f107, f108;
    char p109[0x118 - 0x109];
    int f118;
    char p11c[0x2D4 - 0x11C];
    float ground;
    signed char f2d8;
    signed char f2d9, f2da;
    char p2db;
    signed char nparts;
    char p2dd[0x2E0 - 0x2DD];
    ObjPart *part[10];
};
typedef struct {
    Obj o;
    int f308;
    float f30c;
} Rope;
extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
void fx_tick_kraken_spinners(Obj *o);

void fx_spawn_kraken_spinners(Obj *owner, char k)
{
    Obj *o;
    signed char i;

    if ((o = (Obj *)obj_create(5, 1, 2, 0)) != 0) {
        o->active = 1;
        o->id = owner->id;
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        o->update = fx_tick_kraken_spinners;
        o->owner = owner;
        o->kind = k;
        thunk_math_mat_get_translate(&PLAYER(owner->id)->body[PLAYER(owner->id)->power_form][8],
                                     &o->pos);
        o->rot.x += -0x4000;
        o->rot.y = owner->rot.y;
        for (i = 0; i < 2; i++) {
            o->part[i]->active = 1;
            o->part[i]->flags = 15;
            obj_part_set_model(
                o->part[i], ((char *)g_spr_bank_player_fx) + (signed char)(owner->id * 24), i + 2);
        }
    }
}

void fx_tick_kraken_spinners(Obj *o)
{
    Obj *owner = o->owner;
    Vec3 *v = (Vec3 *)&((Rope *)owner)->f308;
    Obj *pl = owner->owner;
    Vec3 a, d;

    o->part[0]->rot.y += -30037;
    o->part[1]->rot.y += 30947;
    if (owner->phase == 2) {
        o->visible = 0;
        o->phase = 2;
        o->f9 = o->fa = o->fb = 0;
    }
    switch (o->phase) {
    case 0:
        o->phase++;
        o->fec = 600;
        o->scale.x = 1.0f;
        o->scale.z = 1.0f;
    case 1:
        o->scale.y = _builtin_fabsf(v->y) / 10.0f / 100.0f;
        thunk_math_mat_get_translate(&PLAYER(pl->id)->body[PLAYER(pl->id)->power_form][8], &a);
        d.x = owner->pos.x - a.x;
        d.y = owner->pos.y - a.y;
        d.z = owner->pos.z - a.z;
        o->pos.x = a.x + d.x / 10.0f * (float)o->kind;
        o->pos.y = a.y + d.y / 10.0f * (float)o->kind;
        o->pos.z = a.z + d.z / 10.0f * (float)o->kind;
        if (--o->fec == 0) {
            o->phase++;
            o->visible = 0;
        }
        break;
    case 2:
        o->phase++;
    default:
        obj_destroy((GameObject *)o);
        break;
    }
}
