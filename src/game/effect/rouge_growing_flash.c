/* @unit 0c03c724-0c03c904 -extra=a=400 */
#include "game/globals.h"

#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*24))
extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
void fx_tick_rouge_growing_flash(GameObject *o);

void fx_spawn_rouge_growing_flash(GameObject *owner, Vec3 *pos)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        o->update = fx_tick_rouge_growing_flash;
        o->scale.x = o->scale.y = o->scale.z = 0.19999999f;
        o->owner = owner;
        o->pos = *pos;
        o->part[0]->active = 1;
        o->part[0]->flags = 575;
        obj_part_set_model(o->part[0], SPR(owner->slot), 9);
        o->part[0]->scale.x = 0.099999994f;
        o->part[0]->scale.y = 0.099999994f;
        o->part[0]->scale.z = 0.099999994f;
        o->part[0]->color.r = 1.0f;
        o->part[0]->color.g = 1.0f;
        o->part[0]->color.b = 1.0f;
    }
}

void fx_tick_rouge_growing_flash(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 30;
    case 1:
        if (--o->timer < 0) {
            o->state++;
            o->timer = 15;
        }
        o->part[0]->scale.x += 0.02f;
        o->part[0]->scale.y += 0.02f;
        o->part[0]->scale.z += 0.02f;
        break;
    case 2:
        if (!--o->timer)
            o->state++;
        o->part[0]->color.r -= 0.099999994f;
        o->part[0]->color.g -= 0.099999994f;
        o->part[0]->color.b -= 0.099999994f;
        if (o->part[0]->color.r < 0.0f)
            o->part[0]->color.r = 0.0f;
        if (o->part[0]->color.g < 0.0f)
            o->part[0]->color.g = 0.0f;
        if (o->part[0]->color.b < 0.0f)
            o->part[0]->color.b = 0.0f;
        break;
    default:
        obj_destroy(o);
        break;
    }
}
