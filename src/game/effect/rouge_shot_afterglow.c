/* @unit 0c03cf50-0c03d0d4 -extra=a=400 */

#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern void obj_part_change_model(ObjPart *p, void *res, signed char id);

void fx_tick_rouge_shot_afterglow(GameObject *o);

void fx_spawn_rouge_shot_afterglow(GameObject *owner, int variant)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_rouge_shot_afterglow;
        obj->kind = variant;
        obj->rot = owner->rot;
        obj->scale.x = obj->scale.y = obj->scale.z = 0.099999994f;
        obj->pos = owner->pos;
        obj->owner = owner;
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE;
        obj_part_set_model(
            obj->part[0],
            ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * SPR_BANK_SIZE), 38);
        obj->part[0]->scale.x = obj->scale.x;
        obj->part[0]->scale.y = obj->scale.y;
        obj->part[0]->scale.z = obj->scale.z;
    }
}

/* Advances the 8-frame flipbook of this effect */
void fx_anim_flipbook_rouge_shot_afterglow(GameObject *obj)
{
    if (--obj->count_b < 0) {
        obj->count_b = 4;
        if (++obj->count_c > 7) {
            obj->count_c = 0;
        }
        obj_part_change_model(
            obj->part[0], ((char *)g_spr_bank_player_fx) + (signed char)(obj->slot * SPR_BANK_SIZE),
            obj->count_c + 38);
    }
}

void fx_tick_rouge_shot_afterglow(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 30;
    case 1:
        fx_anim_flipbook_rouge_shot_afterglow(obj);
        if (--obj->timer < 0) {
            obj->state++;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
