/* @unit 0c0396bc-0c039828 -extra=a=400 */

#include "game/globals.h"

extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
void fx_tick_ayame_throw3_flash(GameObject *o);

void fx_spawn_ayame_throw3_flash(GameObject *owner, Vec3 *pos)
{
    GameObject *o;
    ObjPart *p;
    int i;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = owner->slot;
        o->flags = 15;
        o->prio = 25;
        o->state = 0;
        o->sub = 0;
        o->timer = 0;
        o->count_a = 0;
        o->owner = owner;
        o->pos = *pos;
        o->rot = k_ayame_throw3_flash_rot;
        o->scale = k_ayame_throw3_flash_scale;
        o->attach_mtx = 0;
        o->update = fx_tick_ayame_throw3_flash;
        for (i = 0; i < 1; i++) {
            p = o->part[i];
            obj_part_set_model(p, ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * 24),
                               7);
            p->active = 1;
            p->flags = 0x230;
            p->color.r = 1.0f;
            p->color.g = 1.0f;
            p->color.b = 1.0f;
        }
    }
}

void fx_tick_ayame_throw3_flash(GameObject *o)
{
    ObjPart *p;
    int i;

    switch (o->state) {
    case 0:
        for (i = 0; i < 1; i++) {
            p = o->part[i];
            p->scale.x -= 0.099999994f;
            p->scale.y += 0.19999999f;
            p->color.r -= 0.099999994f;
            p->color.g -= 0.099999994f;
            p->color.b -= 0.099999994f;
            if (p->color.r <= 0.0f) {
                p->color.r = 0.0f;
            }
            if (p->color.g <= 0.0f) {
                p->color.g = 0.0f;
            }
            if (p->color.b <= 0.0f) {
                p->color.b = 0.0f;
            }
        }
        if (++o->timer >= 10) {
            o->state++;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}
