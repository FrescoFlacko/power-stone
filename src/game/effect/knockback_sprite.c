/* @unit 0c044250-0c044408 -extra=a=400 */

#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int, int, int, int);
extern void obj_destroy(GameObject *);
extern void obj_part_set_model(ObjPart *, void *, int);

void fx_tick_knockback_sprite(GameObject *o);

void fx_spawn_knockback_sprite(Vec3 *pos, int angle)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        obj->prio = LIGHT_SCENE;
        obj->rot.x = obj->rot.z = 0;
        obj->update = fx_tick_knockback_sprite;
        obj->pos = *pos;
        obj->rot.y = angle;
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
        obj_part_set_model(obj->part[0], g_res_kyoutsuu, 83);
    }
}

/* Applies scale velocity and acceleration to this effect */
void fx_integrate_scale_knockback_sprite(GameObject *obj)
{
    obj->scale.x += obj->vel.x;
    obj->scale.y += obj->vel.y;
    obj->scale.z += obj->vel.z;
    obj->vel.x += obj->acc.x;
    obj->vel.y += obj->acc.y;
    obj->vel.z += obj->acc.z;
}

void fx_tick_knockback_sprite(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 15;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->vel.x = obj->vel.y = 0.299999982f;
        obj->vel.z = 0.0f;
        obj->acc.x = obj->acc.y = -0.0199999996f;
        obj->acc.z = 0.0f;
        obj->alpha = 1.0f;
    case 1:
        fx_integrate_scale_knockback_sprite(obj);
        if (obj->vel.x <= 0.0f) {
            obj->vel.x = 0.0f;
            obj->acc.x = 0.0f;
        }
        if (obj->vel.y <= 0.0f) {
            obj->vel.y = 0.0f;
            obj->acc.y = 0.0f;
        }
        if (obj->vel.z <= 0.0f) {
            obj->vel.z = 0.0f;
            obj->acc.z = 0.0f;
        }
        obj->alpha += -0.0666666627f;
        if (--obj->timer == 0) {
            obj->state++;
            obj->alpha = 0.0f;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
