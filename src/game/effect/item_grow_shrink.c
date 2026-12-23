/* @unit 0c0454b4-0c04571c -macsave=1 -extra=a=400 */

#include "game/globals.h"

extern GameObject *obj_create(int, int, int, int);
extern void obj_part_set_model(ObjPart *, void *, char);
extern void obj_destroy(GameObject *);

void fx_tick_item_grow_shrink(GameObject *o);

void fx_spawn_item_grow_shrink(Vec3 *pos, signed char arg)
{
    GameObject *o;
    ObjPart *part;

    if ((o = obj_create(6, 1, 2, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = 2;
        o->flags = 0x21;
        o->prio = 0x20;
        o->update = fx_tick_item_grow_shrink;
        o->pos = *pos;
        o->attach_mtx = 0;
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;

        part = o->part[0];
        obj_part_set_model(part, g_res_kyoutsuu, arg * 2 + 111);
        part->active = 1;
        part->pos.z = 50.0f;
        part->flags = 25;
        part->scale.x = part->scale.y = part->scale.z = 0.125f;

        part = o->part[1];
        obj_part_set_model(part, g_res_kyoutsuu, arg * 2 + 112);
        part->active = 1;
        part->pos.z = 51.0f;
        part->flags = 0x211;
        part->scale.x = part->scale.y = part->scale.z = 0.125f;
        (*(Vec3 *)&part->color.r) = k_item_grow_color;
    }
}

void fx_tick_item_grow_shrink(GameObject *o)
{
    ObjPart *p0 = o->part[0];
    ObjPart *p1 = o->part[1];
    int alive = 2;

    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 1;
    case 1:
        p0->rot.z = (unsigned short)(p0->rot.z + 0xf8e4);
        switch (o->sub) {
        case 0:
            p0->scale.x += 0.333333313f;
            p0->scale.y += 0.333333313f;
            p0->scale.z += 0.333333313f;
            if (p0->scale.x >= 1.0f) {
                o->sub++;
            }
            break;
        case 1:
            p0->scale.x -= 0.099999994f;
            p0->scale.y -= 0.099999994f;
            p0->scale.z -= 0.099999994f;
            if (p0->scale.x <= 0.0f) {
                o->sub++;
                p0->active = 0;
            }
            break;
        case 2:
            alive--;
            break;
        }
        p1->scale.x += 0.099999994f;
        p1->scale.y += 0.099999994f;
        p1->scale.z += 0.099999994f;
        switch (o->step) {
        case 0:
            if (--o->timer == 0) {
                o->step++;
            }
            break;
        case 1:
            p1->color.r -= 0.125f;
            p1->color.g -= 0.125f;
            p1->color.b -= 0.125f;
            if (p1->color.r <= 0.0f) {
                o->step++;
                p1->active = 0;
            }
            break;
        case 2:
            alive--;
            break;
        }
        if (alive == 0) {
            o->state++;
        }
        break;
    case 2:
        o->state++;
        break;
    case 3:
        obj_destroy(o);
        break;
    }
}
