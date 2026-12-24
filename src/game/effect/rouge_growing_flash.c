/* @unit 0c03c724-0c03c904 -extra=a=400 */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*SPR_BANK_SIZE))
extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
void fx_tick_rouge_growing_flash(GameObject *o);

/* Spawns one tinted billboard at pos. */
void fx_spawn_rouge_growing_flash(GameObject *owner, Vec3 *pos)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_rouge_growing_flash;
        obj->scale.x = obj->scale.y = obj->scale.z = 0.19999999f;
        obj->owner = owner;
        obj->pos = *pos;
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_BILLBOARD | DRAW_TINT;
        obj_part_set_model(obj->part[0], SPR(owner->slot), 9);
        obj->part[0]->scale.x = 0.099999994f;
        obj->part[0]->scale.y = 0.099999994f;
        obj->part[0]->scale.z = 0.099999994f;
        obj->part[0]->color.r = 1.0f;
        obj->part[0]->color.g = 1.0f;
        obj->part[0]->color.b = 1.0f;
    }
}

/* Grows the billboard for 30 frames, then darkens it over 15 and destroys it. */
void fx_tick_rouge_growing_flash(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 30;
    case 1:
        if (--obj->timer < 0) {
            obj->state++;
            obj->timer = 15;
        }
        obj->part[0]->scale.x += 0.02f;
        obj->part[0]->scale.y += 0.02f;
        obj->part[0]->scale.z += 0.02f;
        break;
    case 2:
        if (!--obj->timer)
            obj->state++;
        obj->part[0]->color.r -= 0.099999994f;
        obj->part[0]->color.g -= 0.099999994f;
        obj->part[0]->color.b -= 0.099999994f;
        if (obj->part[0]->color.r < 0.0f)
            obj->part[0]->color.r = 0.0f;
        if (obj->part[0]->color.g < 0.0f)
            obj->part[0]->color.g = 0.0f;
        if (obj->part[0]->color.b < 0.0f)
            obj->part[0]->color.b = 0.0f;
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
