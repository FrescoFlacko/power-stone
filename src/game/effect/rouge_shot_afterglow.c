/* @unit 0c03cf50-0c03d0d4 -extra=a=400 */

#include "game/globals.h"

extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern void obj_part_change_model(ObjPart *p, void *res, signed char id);

void fx_tick_rouge_shot_afterglow(GameObject *o);

void fx_spawn_rouge_shot_afterglow(GameObject *owner, int variant)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        o->update = fx_tick_rouge_shot_afterglow;
        o->kind = variant;
        o->rot = owner->rot;
        o->scale.x = o->scale.y = o->scale.z = 0.099999994f;
        o->pos = owner->pos;
        o->owner = owner;
        o->part[0]->active = 1;
        o->part[0]->flags = 31;
        obj_part_set_model(o->part[0],
                           ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * 24), 38);
        o->part[0]->scale.x = o->scale.x;
        o->part[0]->scale.y = o->scale.y;
        o->part[0]->scale.z = o->scale.z;
    }
}

void fx_anim_flipbook_rouge_shot_afterglow(GameObject *o)
{
    if (--o->count_b < 0) {
        o->count_b = 4;
        if (++o->count_c > 7) {
            o->count_c = 0;
        }
        obj_part_change_model(o->part[0], ((char *)g_spr_bank_player_fx) + (signed char)(o->slot * 24),
                     o->count_c + 38);
    }
}

void fx_tick_rouge_shot_afterglow(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 30;
    case 1:
        fx_anim_flipbook_rouge_shot_afterglow(o);
        if (--o->timer < 0) {
            o->state++;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}
