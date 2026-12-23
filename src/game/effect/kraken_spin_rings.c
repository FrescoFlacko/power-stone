/* @unit 0c03d254-0c03d60c -macsave=1 -extra=a=400 */

#define OWN_g_players
#define OWN_obj_part_set_model
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    signed char dur;
    signed char part;
    unsigned char cmd;
    signed char next;
} AnimFrame;

typedef struct Obj Obj;

typedef struct {
    Obj *a;
    Obj *b;
    Obj *c;
} Sub72BC;

typedef struct {
    signed char active;
} Work308;
struct Obj {
    unsigned char active, visible, f2;
    signed char id;
    signed char kind;
    unsigned char prio;
    short flags;
    signed char phase, f9, fa, fb;
    char pad0c[4];
    void (*update)(Obj *);
    char pad14[0x1c - 0x14];
    Obj *owner;
    Vec3 pos;
    Rot3 rot;
    Vec3 vel;
    Vec3 acc;
    Vec3 scale;
    float alpha;
    Vec3 rgb;
    char pad6c[0xec - 0x6c];
    short fec, fee, ff0, ff2;
    char padf4[0x2dc - 0xf4];
    signed char nparts;
    char pad2dd[3];
    ObjPart *part[2];
    char pad2e8[0x308 - 0x2e8];
    signed char f308;
    char pad309[0x72bc - 0x309];
    Sub72BC f72bc;
};

typedef struct {
    char p0[0x300];
    Joint mats[8][20];
    char pad[0x71F1 - 0x300 - 8 * 20 * 0xB0];
    signed char f71f1;
} Pl;

extern char g_players[];
#define PLAYER(n) ((Pl *)(g_players + (unsigned short)((n)*0x72D0)))
extern AnimFrame k_kraken_ring_frames[];
extern void obj_part_set_model(ObjPart *, void *, char);

void fx_tick_kraken_spin_rings(Obj *o);

void fx_spawn_kraken_spin_rings(Obj *owner, char kind)
{
    Obj *o;
    signed char i;

    if ((o = (Obj *)obj_create(5, 1, 2, 0)) != 0) {
        o->active = 1;
        o->id = owner->id;
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        o->update = fx_tick_kraken_spin_rings;
        o->owner = owner;
        o->kind = kind;
        for (i = 0; i < 2; i++) {
            o->part[i]->active = 0;
            o->part[i]->flags = 15;
            obj_part_set_model(o->part[i],
                               ((char *)g_spr_bank_player_fx) + (signed char)(owner->id * 24), i);
        }
    }
}

void fx_part_anim_set_frame(Obj *o, AnimFrame *anim, short idx)
{
    int i;

    for (i = 0; i < o->nparts; i++) {
        o->part[i]->active = 0;
    }
    o->ff2 = anim[idx].dur;
    o->part[anim[idx].part]->active = 1;
    o->ff0 = idx;
}

void fx_part_anim_tick(Obj *o, AnimFrame *anim)
{
    if (--o->ff2 == 0) {
        if (anim[o->ff0].cmd == 0xFF) {
            o->ff0 = anim[o->ff0].next;
        } else {
            o->ff0++;
        }
        fx_part_anim_set_frame(o, anim, o->ff0);
    }
}

void fx_tick_kraken_spin_rings(Obj *o)
{
    int i;
    Obj *owner;
    Work308 *w;

    switch (o->phase) {
    case 0:
        o->phase++;
        o->fec = 300;
        if (o->kind == 0) {
            owner = o->owner;
            o->rot.x += -0x4000;
            o->rot.y = owner->rot.y;
            for (i = 0; i < 2; i++) {
                o->part[i]->pos.y = 10.0f;
            }
        } else {
            owner = o->owner;
            o->rot.x += 0x4000;
            o->rot.y = owner->rot.y;
        }
        fx_part_anim_set_frame(o, k_kraken_ring_frames, 0);
        o->scale.x = 1.0f;
        o->scale.y = 0.099999994f;
        o->scale.z = 1.0f;
    case 1:
        o->fec--;
        fx_part_anim_tick(o, k_kraken_ring_frames);
        if (o->kind == 0) {
            Sub72BC *sub;
            owner = o->owner;
            thunk_math_mat_get_translate(&PLAYER(owner->id)->mats[PLAYER(owner->id)->f71f1][8],
                                         &o->pos);
            sub = &owner->f72bc;
            owner = sub->c;
        } else {
            owner = o->owner;
            o->pos = owner->pos;
        }
        w = (Work308 *)&owner->f308;
        if (o->fec == 0 || w->active == 0) {
            o->phase++;
            o->f9 = 0;
            break;
        }
        switch (o->f9) {
        case 0:
            if (o->fec == 299) {
                o->f9++;
                o->scale.x = o->scale.y = o->scale.z = 2.0f;
            }
            break;
        case 1:
            o->scale.x += -0.099999994f;
            o->scale.y += -0.099999994f;
            o->scale.z += -0.099999994f;
            if (o->fec == 289) {
                o->f9++;
                o->scale.x = 1.0f;
                o->scale.y = 1.0f;
                o->scale.z = 1.0f;
            }
            break;
        }
        break;
    case 2:
        switch (o->f9) {
        case 0:
            o->fec = 4;
            fx_part_anim_set_frame(o, k_kraken_ring_frames, 1);
            o->scale.x = 2.0f;
            o->scale.y = 0.099999994f;
            o->scale.z = 2.0f;
            o->flags = 0x200;
            o->rgb.x = 1.0f;
            o->rgb.y = 1.0f;
            o->rgb.z = 1.0f;
            o->f9++;
        case 1:
            o->rgb.x += -0.25f;
            o->rgb.y += -0.25f;
            o->rgb.z += -0.25f;
            if (--o->fec == 0) {
                o->phase++;
                o->rgb.x = 0.0f;
                o->rgb.y = 0.0f;
                o->rgb.z = 0.0f;
            }
            break;
        }
        break;
    default:
        obj_destroy((GameObject *)o);
        break;
    }
}
