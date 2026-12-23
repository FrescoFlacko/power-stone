/* @unit 0c042514-0c042728 -extra=a=400 */

#include "game/globals.h"

extern GameObject *obj_create(int, int, int, int);
extern void obj_destroy(GameObject *);
extern void obj_part_set_model(ObjPart *, void *, int);

void fx_tick_falling_sprite_kind85(GameObject *o);

void fx_spawn_falling_sprite_kind85(Vec3 *pos, int angle)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->flags = 31;
        o->prio = 1;
        o->rot.x = o->rot.z = 0;
        o->update = fx_tick_falling_sprite_kind85;
        o->pos = *pos;
        o->rot.y = angle;
        o->part[0]->active = 1;
        o->part[0]->flags = 31;
        obj_part_set_model(o->part[0], g_res_kyoutsuu, 85);
    }
}

void fx_integrate_scale_falling_sprite_kind85(GameObject *o)
{
    o->scale.x += o->vel.x;
    o->scale.y += o->vel.y;
    o->scale.z += o->vel.z;
    o->vel.x += o->acc.x;
    o->vel.y += o->acc.y;
    o->vel.z += o->acc.z;
}

void fx_tick_falling_sprite_kind85(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 30;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->vel.x = o->vel.y = o->vel.z = 0.5f;
        o->acc.x = o->acc.y = o->acc.z = 0.0f;
    case 1:
        fx_integrate_scale_falling_sprite_kind85(o);
        if (--o->timer == 28) {
            o->state++;
            o->vel.x = 0.149999991f;
            o->vel.y = 0.0f;
            o->vel.z = 0.149999991f;
            o->acc.x = -0.0199999996f;
            o->acc.y = -0.00399999972f;
            o->acc.z = -0.0199999996f;
            o->flags |= 0x400;
            o->alpha = 1.0f;
        }
        break;
    case 2:
        fx_integrate_scale_falling_sprite_kind85(o);
        if (o->vel.x <= 0.0f) {
            o->vel.x = 0.0f;
            o->acc.x = 0.0f;
        }
        if (o->vel.z <= 0.0f) {
            o->vel.z = 0.0f;
            o->acc.z = 0.0f;
        }
        if (o->scale.y <= 0.0f) {
            o->scale.y = 0.0f;
            o->vel.y = 0.0f;
            o->acc.y = 0.0f;
        }
        o->alpha += -0.0357142836f;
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
