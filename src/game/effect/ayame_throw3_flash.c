/* @unit 0c0396bc-0c039828 -extra=a=400 */

#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
void fx_tick_ayame_throw3_flash(GameObject *o);

/* Spawns one tinted billboard at pos for the throw. */
void fx_spawn_ayame_throw3_flash(GameObject *owner, Vec3 *pos)
{
    GameObject *obj;
    ObjPart *part;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = owner->slot;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->timer = 0;
        obj->count_a = 0;
        obj->owner = owner;
        obj->pos = *pos;
        obj->rot = k_ayame_throw3_flash_rot;
        obj->scale = k_ayame_throw3_flash_scale;
        obj->attach_mtx = 0;
        obj->update = fx_tick_ayame_throw3_flash;
        for (i = 0; i < 1; i++) {
            part = obj->part[i];
            obj_part_set_model(
                part, ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * SPR_BANK_SIZE),
                7);
            part->active = 1;
            part->flags = DRAW_SCALE | DRAW_BILLBOARD | DRAW_TINT;
            part->color.r = 1.0f;
            part->color.g = 1.0f;
            part->color.b = 1.0f;
        }
    }
}

/* Stretches the billboard taller and thinner while it darkens, and destroys it after ten frames. */
void fx_tick_ayame_throw3_flash(GameObject *obj)
{
    ObjPart *part;
    int i;

    switch (obj->state) {
    case 0:
        for (i = 0; i < 1; i++) {
            part = obj->part[i];
            part->scale.x -= 0.099999994f;
            part->scale.y += 0.19999999f;
            part->color.r -= 0.099999994f;
            part->color.g -= 0.099999994f;
            part->color.b -= 0.099999994f;
            if (part->color.r <= 0.0f) {
                part->color.r = 0.0f;
            }
            if (part->color.g <= 0.0f) {
                part->color.g = 0.0f;
            }
            if (part->color.b <= 0.0f) {
                part->color.b = 0.0f;
            }
        }
        if (++obj->timer >= 10) {
            obj->state++;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
