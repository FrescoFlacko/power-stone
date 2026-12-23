/* @unit 0c03cb28-0c03cc48 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    unsigned char active; /* 0x00 */
    unsigned char f1;
    short flags; /* 0x02 */
    Vec3 pos; /* 0x04 */
    Rot3 rot; /* 0x10 */
    Vec3 scale; /* 0x1C */
    Vec3 f28; /* 0x28 */
    Rot3 f34; /* 0x34 */
    float a, r, g, b; /* 0x40 */
    float mtx[16]; /* 0x50 */
    void *f90; /* 0x90 */
    char p94[0x9C - 0x94];
    void *f9c; /* 0x9C */
    int fa0;
} ObjPartView;
#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*24))
extern void fx_tick_rouge_aura(GameObject *o);
extern void obj_part_set_model_only(ObjPartView *part, void *res, int id);

void fx_spawn_rouge_aura(GameObject *owner, int kind)
{
    GameObject *o;
    ObjPartView *p;
    float s;

    if ((o = obj_create(5, 1, 1, 1)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->flags = 31;
        o->prio = 32;
        o->update = fx_tick_rouge_aura;
        o->pos = owner->pos;
        o->slot = owner->slot;
        o->kind = kind;
        o->rot = owner->rot;
        s = 0.099999994f;
        switch (kind) {
        case 0:
        case 1:
            o->scale.x = o->scale.y = o->scale.z = 0.14999999f;
            break;
        case 2:
        case 3:
        default:
            o->scale.x = o->scale.y = o->scale.z = s;
            break;
        }
        o->owner = owner;
        p = ((ObjPartView **)o->part)[0];
        p->active = 1;
        p->flags = 31;
        obj_part_set_model_only(p, SPR(owner->slot), 0);
        memcpy((void *)(((int)&p[1] + 4) & ~7), p->f9c, 0x698);
        p->f9c = (void *)(((int)&p[1] + 4) & ~7);
        p->scale.x = p->scale.y = p->scale.z = 1.0f;
    }
}
