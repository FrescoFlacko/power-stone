/* @unit 0c0454b4-0c04571c -macsave=1 -extra=a=400 */

#include "game/globals.h"
#include "../include/ps1_constants.h"

extern GameObject *obj_create(int, int, int, int);
extern void obj_part_set_model(ObjPart *, void *, char);
extern void obj_destroy(GameObject *);

void fx_tick_item_grow_shrink(GameObject *o);

/* Spawns the two-part pickup flash at pos; arg picks the model pair. */
void fx_spawn_item_grow_shrink(Vec3 *pos, signed char arg)
{
    GameObject *obj;
    ObjPart *part;

    if ((obj = obj_create(OBJ_CLASS_DELAYED, 1, 2, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = 2;
        obj->flags = DRAW_POS | DRAW_BILLBOARD;
        obj->prio = 0x20;
        obj->update = fx_tick_item_grow_shrink;
        obj->pos = *pos;
        obj->attach_mtx = 0;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;

        part = obj->part[0];
        obj_part_set_model(part, g_res_kyoutsuu, arg * 2 + 111);
        part->active = 1;
        part->pos.z = 50.0f;
        part->flags = DRAW_POS | DRAW_ROT_Z | DRAW_SCALE;
        part->scale.x = part->scale.y = part->scale.z = 0.125f;

        part = obj->part[1];
        obj_part_set_model(part, g_res_kyoutsuu, arg * 2 + 112);
        part->active = 1;
        part->pos.z = 51.0f;
        part->flags = DRAW_POS | DRAW_SCALE | DRAW_TINT;
        part->scale.x = part->scale.y = part->scale.z = 0.125f;
        (*(Vec3 *)&part->color.r) = k_item_grow_color;
    }
}

/* Spins part 0 while it grows to full size and shrinks away, and lets part 1 keep growing as its
   tint darkens. The effect ends when both are gone. */
void fx_tick_item_grow_shrink(GameObject *obj)
{
    ObjPart *spinner = obj->part[0];
    ObjPart *grower = obj->part[1];
    int alive = 2;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 1;
    case 1:
        spinner->rot.z = (unsigned short)(spinner->rot.z + 0xf8e4);
        switch (obj->sub) {
        case 0:
            spinner->scale.x += 0.333333313f;
            spinner->scale.y += 0.333333313f;
            spinner->scale.z += 0.333333313f;
            if (spinner->scale.x >= 1.0f) {
                obj->sub++;
            }
            break;
        case 1:
            spinner->scale.x -= 0.099999994f;
            spinner->scale.y -= 0.099999994f;
            spinner->scale.z -= 0.099999994f;
            if (spinner->scale.x <= 0.0f) {
                obj->sub++;
                spinner->active = 0;
            }
            break;
        case 2:
            alive--;
            break;
        }
        grower->scale.x += 0.099999994f;
        grower->scale.y += 0.099999994f;
        grower->scale.z += 0.099999994f;
        switch (obj->step) {
        case 0:
            if (--obj->timer == 0) {
                obj->step++;
            }
            break;
        case 1:
            grower->color.r -= 0.125f;
            grower->color.g -= 0.125f;
            grower->color.b -= 0.125f;
            if (grower->color.r <= 0.0f) {
                obj->step++;
                grower->active = 0;
            }
            break;
        case 2:
            alive--;
            break;
        }
        if (alive == 0) {
            obj->state++;
        }
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        obj_destroy(obj);
        break;
    }
}
