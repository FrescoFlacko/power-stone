/* @unit 0c044250-0c044408 -extra=a=400 */

#include "game/globals.h"

extern GameObject *obj_create(int, int, int, int);
extern void obj_destroy(GameObject *);
extern void obj_part_set_model(ObjPart *, void *, int);

void fx_tick_knockback_sprite(GameObject *o);

void fx_spawn_knockback_sprite(Vec3 *pos, int angle)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->flags = 0x41F;
        o->prio = 1;
        o->rot.x = o->rot.z = 0;
        o->update = fx_tick_knockback_sprite;
        o->pos = *pos;
        o->rot.y = angle;
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
        obj_part_set_model(o->part[0], g_res_kyoutsuu, 83);
    }
}

void fx_integrate_scale_knockback_sprite(GameObject *o)
{
    o->scale.x += o->vel.x;
    o->scale.y += o->vel.y;
    o->scale.z += o->vel.z;
    o->vel.x += o->acc.x;
    o->vel.y += o->acc.y;
    o->vel.z += o->acc.z;
}

void fx_tick_knockback_sprite(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 15;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->vel.x = o->vel.y = 0.299999982f;
        o->vel.z = 0.0f;
        o->acc.x = o->acc.y = -0.0199999996f;
        o->acc.z = 0.0f;
        o->alpha = 1.0f;
    case 1:
        fx_integrate_scale_knockback_sprite(o);
        if (o->vel.x <= 0.0f) {
            o->vel.x = 0.0f;
            o->acc.x = 0.0f;
        }
        if (o->vel.y <= 0.0f) {
            o->vel.y = 0.0f;
            o->acc.y = 0.0f;
        }
        if (o->vel.z <= 0.0f) {
            o->vel.z = 0.0f;
            o->acc.z = 0.0f;
        }
        o->alpha += -0.0666666627f;
        if (--o->timer == 0) {
            o->state++;
            o->alpha = 0.0f;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}
