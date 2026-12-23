/* @unit 0c033990-0c033ba8 -extra=a=400 */
#include "game/globals.h"

extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
void fx_tick_ryoma_shot_hit_flash(GameObject *o);

void fx_spawn_ryoma_shot_hit_flash(GameObject *owner)
{
    GameObject *o;
    int i;

    if ((o = obj_create(5, 1, 2, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->flags = 0x41F;
        o->prio = 25;
        o->update = fx_tick_ryoma_shot_hit_flash;
        o->pos = owner->pos;
        o->scale.x = o->scale.z = 2.0f;
        o->scale.y = 1.0f;
        o->alpha = 1.0f;
        for (i = 0; i < o->nparts; i++) {
            ObjPart *part = o->part[i];

            part->active = 1;
            part->flags = 15;
            obj_part_set_model(part, ((char *)g_spr_bank_player_fx) + (signed char)(o->slot * 24),
                               i);
        }
    }
}

void fx_tick_ryoma_shot_hit_flash(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->pos.y += 200.0f;
        o->timer = 8;
        o->state++;
        o->sub = 0;
    case 1:
        switch (o->sub) {
        case 0:
            o->pos.y -= 50.0f;
            if (o->timer & 1) {
                o->part[1]->rot.y = 0;
            } else {
                o->part[1]->rot.y = 0x4000;
            }
            if (o->timer & 2) {
                o->scale.z = o->scale.x += 0.19999999f;
            } else {
                o->scale.z = o->scale.x -= 0.19999999f;
            }
            o->timer--;
            if (!o->timer) {
                o->timer = 5;
                o->sub++;
            }
            break;
        case 1:
            if (o->timer & 1) {
                o->part[1]->rot.y = 0;
            } else {
                o->part[1]->rot.y = 0x4000;
            }
            if (o->timer & 2) {
                o->scale.z = o->scale.x += 0.19999999f;
            } else {
                o->scale.z = o->scale.x -= 0.19999999f;
            }
            o->scale.z = o->scale.x += 0.79999995f;
            o->scale.y -= 0.099999994f;
            o->alpha -= 0.19999999f;
            o->timer--;
            if (o->timer == 0) {
                o->state++;
            }
            break;
        }
        break;
    case 2:
        obj_destroy(o);
        break;
    }
}
