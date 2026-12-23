/* @unit 0c0c9834-0c0c99c0 -extra=a=400 */
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    Vec3 pos;
    char f0c;
    signed char f0d;
    signed char f0e, f0f, f10;
    char p11[3];
} Sub;
typedef struct {
    unsigned char active; /* 0x00 */
    unsigned char f1;
    short flags; /* 0x02 */
    Vec3 pos; /* 0x04 */
    Rot3 rot; /* 0x10 */
    Vec3 scale; /* 0x1C */
    Vec3 vel; /* 0x28 */
    Rot3 rvel; /* 0x34 */
    float a, r, g, b; /* 0x40 */
    int f50; /* 0x50 */
    char p54[0x90 - 0x54];
    int f90; /* 0x90 */
} ObjPartView;

extern void fx_update_boss_beam(GameObject *o);
extern char g_spr_bank_player_fx[];

void fx_spawn_boss_beam(GameObject *owner, unsigned char arg)
{
    GameObject *o;
    ObjPartView *p;
    int link;

    if ((o = obj_create(1, 1, 2, 0)) == 0)
        return;
    o->active = 1;
    o->slot = owner->slot;
    o->kind = owner->kind;
    o->visible = 1;
    o->flags = 31;
    o->prio = 25;
    o->update = fx_update_boss_beam;
    o->attach_mtx = 0;
    o->scale.z = o->scale.x = o->scale.y = 1.0f;
    o->hit_on[0] = 1;
    o->hit_on[1] = 1;
    o->hit_on[2] = 1;
    link = 0;
    ((ObjPartView **)o->part)[0]->active = 1;
    ((ObjPartView **)o->part)[0]->flags = 31;
    obj_part_set_model((ObjPart *)(((ObjPartView **)o->part)[0]),
                       g_spr_bank_player_fx + (signed char)(owner->slot * 24), 7);
    ((ObjPartView **)o->part)[0]->scale.z = 0.0f;
    ((ObjPartView **)o->part)[0]->f90 = link;
    {
        ObjPartView **pp = (ObjPartView **)o->part;
        link = (*pp++)->f50;
        p = *pp;
    }
    obj_part_set_model((ObjPart *)p, g_spr_bank_player_fx + (signed char)(owner->slot * 24), 6);
    p->active = 0;
    p->flags = 0x41F;
    p->scale.y = p->scale.z = 1.0f;
    p->scale.x = 1.0f;
    o->owner = owner;
    o->count_a = arg;
    memset((Sub *)&o->rec, 0, sizeof(Sub));
    (*(Sub *)&o->rec).f0e = 0;
    (*(Sub *)&o->rec).f0f = 0;
    (*(Sub *)&o->rec).f10 = 8;
    fx_spawn_boss_segment_flash(o);
}

void fx_follow_owner_boss_segment_flash(GameObject *o)
{
    Sub *sub = &(*(Sub *)&o->owner->rec);
    o->pos = sub->pos;
    o->timer = sub->f0d;
}

int fx_is_owner_ending_boss_segment_flash(GameObject *o)
{
    GameObject *owner = o->owner;
    if (owner->state >= 2)
        return 1;
    return 0;
}
