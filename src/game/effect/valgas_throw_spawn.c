/* @unit 0c0c82b8-0c0c8460 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*24))
typedef struct {
    float x, y;
    signed char s, sub, on, pad;
} PartWork;

void fx_thrown_object_create(GameObject *owner, unsigned char kind)
{
    GameObject *o;
    ObjPart *part;
    PartWork *w;
    int i;

    if ((o = obj_create(1, 1, 6, 0)) == 0) {
        return;
    }
    o->active = 1;
    o->slot = owner->slot;
    o->visible = 1;
    o->flags = 15;
    o->prio = 25;
    o->update = fx_thrown_object_update;
    o->pos = owner->pos;
    o->rot = owner->rot;
    o->owner = owner;
    o->special_flag = 2;
    o->count_a = kind;
    o->scale.x = o->scale.y = o->scale.z = 1.5f;
    for (i = 0; i < 3; i++) {
        part = o->part[i];
        obj_part_set_model(part, SPR(owner->slot), 28);
        part->active = 0;
        part->flags = 0x29;
    }
    part = o->part[3];
    obj_part_set_model(part, SPR(owner->slot), 12);
    part->active = 0;
    part->flags = 0x23F;
    *(Vec3 *)&part->color.r = k_fx_thrown_object_color;
    for (i = 4; i < 6; i++) {
        part = o->part[i];
        obj_part_set_model(part, SPR(owner->slot), 32);
        part->active = 1;
        part->flags = 0x239;
        part->scale = k_fx_thrown_object_scale;
        w = (PartWork *)&part->rvel;
        memset(w, 0, 12);
        w->on = 1;
        w->s = 0;
        w->x = 0.0f;
        w->y = 0.79999995f;
    }
}
