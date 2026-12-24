/* @unit 0c042514-0c042728 -extra=a=400 */

#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int, int, int, int);
extern void obj_destroy(GameObject *);
extern void obj_part_set_model(ObjPart *, void *, int);

void fx_tick_falling_sprite_kind85(GameObject *o);

void fx_spawn_falling_sprite_kind85(Vec3 *pos, int angle)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHT_SCENE;
        obj->rot.x = obj->rot.z = 0;
        obj->update = fx_tick_falling_sprite_kind85;
        obj->pos = *pos;
        obj->rot.y = angle;
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE;
        obj_part_set_model(obj->part[0], g_res_kyoutsuu, 85);
    }
}

/* Applies scale velocity and acceleration to this effect */
void fx_integrate_scale_falling_sprite_kind85(GameObject *obj)
{
    obj->scale.x += obj->vel.x;
    obj->scale.y += obj->vel.y;
    obj->scale.z += obj->vel.z;
    obj->vel.x += obj->acc.x;
    obj->vel.y += obj->acc.y;
    obj->vel.z += obj->acc.z;
}

void fx_tick_falling_sprite_kind85(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 30;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->vel.x = obj->vel.y = obj->vel.z = 0.5f;
        obj->acc.x = obj->acc.y = obj->acc.z = 0.0f;
    case 1:
        fx_integrate_scale_falling_sprite_kind85(obj);
        if (--obj->timer == 28) {
            obj->state++;
            obj->vel.x = 0.149999991f;
            obj->vel.y = 0.0f;
            obj->vel.z = 0.149999991f;
            obj->acc.x = -0.0199999996f;
            obj->acc.y = -0.00399999972f;
            obj->acc.z = -0.0199999996f;
            obj->flags |= DRAW_ALPHA;
            obj->alpha = 1.0f;
        }
        break;
    case 2:
        fx_integrate_scale_falling_sprite_kind85(obj);
        if (obj->vel.x <= 0.0f) {
            obj->vel.x = 0.0f;
            obj->acc.x = 0.0f;
        }
        if (obj->vel.z <= 0.0f) {
            obj->vel.z = 0.0f;
            obj->acc.z = 0.0f;
        }
        if (obj->scale.y <= 0.0f) {
            obj->scale.y = 0.0f;
            obj->vel.y = 0.0f;
            obj->acc.y = 0.0f;
        }
        obj->alpha += -0.0357142836f;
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
