/* @unit 0c0ca124-0c0ca268 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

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
    signed char regrow_wait; /* 0x00C */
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
    signed char hit_a, hit_b, f103, f104, hit_on[3];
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

/* Boss beam: spawns one hit segment */
Obj *fx_boss_beam_spawn_segment(Obj *source)
{
    Obj *obj;
    Work *work;

    if ((obj = (Obj *)obj_create_beside(OBJ_CLASS_FIGHTER_FX, (GameObject *)source, 1, 0, 0)) !=
        0) {
        obj->active = 1;
        obj->id = source->id;
        obj->visible = 0;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_boss_beam_update_segment;
        obj->pos = source->pos;
        obj->rot = source->rot;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->owner = source->owner;
        work = (Work *)obj->link;
        work->src = source;
    }
    return obj;
}

/* Boss beam: updates one hit segment */
void fx_boss_beam_update_segment(Obj *obj)
{
    Obj *beam;
    Work *work;

    if (obj->owner->state_id != PL_STATE_SPECIAL)
        obj->state = 3;
    work = (Work *)obj->link;
    beam = work->src;
    if (beam->update != fx_update_boss_beam)
        obj->state = 3;
    if (game_should_end_effects())
        obj->state = 3;
    switch (obj->state) {
    case 0:
        obj->hit_a = 1;
        obj->hit_b = 1;
        obj_set_record_char((GameObject *)obj, 112);
        obj->state++;
        obj->timer = 120;
    case 1:
        obj->hit_on[0] = 0;
        if (beam->regrow_wait)
            obj->hit_on[0] = 2;
        break;
    case 2:
        obj->state++;
    case 3:
        obj_destroy((GameObject *)obj);
        break;
    }
}
