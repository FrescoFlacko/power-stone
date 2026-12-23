/* @unit 0c039424-0c0396bc -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"


void fx_spawn_ayame_part_chain(GameObject *owner)
{
    GameObject *o;
    ObjPart *p;
    int i;

    if ((o = obj_create(5, 1, 10, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = owner->slot;
        o->flags = 15;
        o->prio = 25;
        o->step2 = o->step = o->sub = o->state = 0;
        o->timer = 0;
        o->count_a = 0;
        o->owner = owner;
        o->pos = k_ayame_part_chain_pos;
        o->rot = k_ayame_part_chain_rot;
        o->scale = k_ayame_part_chain_scale_one;
        o->vel = k_ayame_part_chain_pos;
        o->attach_mtx = 0;
        o->update = fx_tick_ayame_part_chain;
        for (i = 0; i < 10; i++) {
            p = o->part[i];
            obj_part_set_model(p, ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * 24),
                               6);
            p->active = 1;
            p->flags = 561;
            p->scale.x = k_ayame_part_chain_scale_b[i];
            p->scale.y = k_ayame_part_chain_scale_b[i];
            p->color.r = 1.0f;
            p->color.g = 1.0f;
            p->color.b = 1.0f;
        }
        o->part[0]->pos = owner->pos;
        for (i = 1; i < 10; i++)
            o->part[i]->pos = o->part[0]->pos;
    }
}

void fx_tick_ayame_part_chain(GameObject *o)
{
    int i;

    if (o->owner == 0) {
        obj_destroy(o);
        return;
    }
    switch (o->state) {
    case 0:
        for (i = 9; i >= 1; i--)
            o->part[i]->pos = o->part[i - 1]->pos;
        o->part[0]->pos = o->owner->pos;
        if (o->owner->state) {
            o->state++;
            o->timer = 0;
        }
        break;
    case 1:
        for (i = 0; i < 10; i++) {
            o->part[i]->color.r -= 0.049999997f;
            o->part[i]->color.g -= 0.049999997f;
            o->part[i]->color.b -= 0.049999997f;
            if (o->part[i]->color.r <= 0.0f)
                o->part[i]->color.r = 0.0f;
            if (o->part[i]->color.g <= 0.0f)
                o->part[i]->color.g = 0.0f;
            if (o->part[i]->color.b <= 0.0f)
                o->part[i]->color.b = 0.0f;
        }
        if (++o->timer >= 20)
            o->state++;
        break;
    default:
        obj_destroy(o);
        break;
    }
}
