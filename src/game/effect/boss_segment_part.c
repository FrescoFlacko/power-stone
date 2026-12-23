/* @unit 0c0ca124-0c0ca268 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct Obj Obj;
struct Obj {
    unsigned char active; /* 0x000 */
    unsigned char visible; /* 0x001 */
    unsigned char cls;
    signed char id; /* 0x003 */
    signed char kind; /* 0x004 */
    unsigned char prio; /* 0x005 */
    short flags; /* 0x006 */
    signed char state; /* 0x008 */
    signed char sub; /* 0x009 */
    signed char step; /* 0x00A */
    signed char fb; /* 0x00B */
    signed char fc; /* 0x00C */
    char pd[3];
    void (*update)(Obj *); /* 0x010 */
    char p14[0x1C - 0x14];
    Fighter *owner; /* 0x01C */
    Vec3 pos; /* 0x020 */
    Rot3 rot; /* 0x02C */
    Vec3 vel; /* 0x038 */
    Vec3 acc; /* 0x044 */
    Vec3 scale; /* 0x050 */
    float alpha; /* 0x05C */
    char p60[0xEC - 0x60];
    short timer; /* 0x0EC */
    short fee; /* 0x0EE */
    char pf0[0x101 - 0xF0];
    signed char f101, f102, f103, f104, f105[3];
    char p108[0x118 - 0x108];
    void *mtx; /* 0x118 */
    char p11c[0x2E0 - 0x11C];
    ObjPart *part[10]; /* 0x2E0 */
    Obj *link[1]; /* 0x308 */
};
extern void fx_update_boss_beam(Obj *o);
typedef struct {
    Obj *src;
    int n;
} Work;

void fx_boss_beam_update_segment(Obj *o);

Obj *fx_boss_beam_spawn_segment(Obj *src)
{
    Obj *o;
    Work *w;

    if ((o = (Obj *)obj_create_beside(1, (GameObject *)src, 1, 0, 0)) != 0) {
        o->active = 1;
        o->id = src->id;
        o->visible = 0;
        o->flags = 15;
        o->prio = 25;
        o->update = fx_boss_beam_update_segment;
        o->pos = src->pos;
        o->rot = src->rot;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->owner = src->owner;
        w = (Work *)o->link;
        w->src = src;
    }
    return o;
}

void fx_boss_beam_update_segment(Obj *o)
{
    Obj *l;
    Work *w;

    if (o->owner->state_id != 11)
        o->state = 3;
    w = (Work *)o->link;
    l = w->src;
    if (l->update != fx_update_boss_beam)
        o->state = 3;
    if (game_should_end_effects())
        o->state = 3;
    switch (o->state) {
    case 0:
        o->f101 = 1;
        o->f102 = 1;
        obj_set_record_char((GameObject *)o, 112);
        o->state++;
        o->timer = 120;
    case 1:
        o->f105[0] = 0;
        if (l->fc)
            o->f105[0] = 2;
        break;
    case 2:
        o->state++;
    case 3:
        obj_destroy((GameObject *)o);
        break;
    }
}
