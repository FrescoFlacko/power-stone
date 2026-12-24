/* @unit 0c03d0d4-0c03d254 -extra=a=400 */

#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*SPR_BANK_SIZE))

void fx_spawn_rouge_part_flash(GameObject *owner, Vec3 *pos, int timer, int kind)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_rouge_part_flash;
        obj->kind = kind;
        obj->rot = owner->rot;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->pos = *pos;
        obj->owner = owner;
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE;
        obj_part_set_model(obj->part[0], SPR(owner->slot), 0);
        obj->part[0]->scale.x = obj->scale.x;
        obj->part[0]->scale.y = obj->scale.y;
        obj->part[0]->scale.z = obj->scale.z;
        obj->timer = timer;
    }
}

/* Advances the 8-frame flipbook of this effect */
void fx_anim_flipbook_rouge_part_flash(GameObject *obj)
{
    if (--obj->count_b < 0) {
        obj->count_b = 4;
        if (++obj->count_c > 7) {
            obj->count_c = 0;
        }
        obj_part_change_model(obj->part[0], SPR(obj->slot), obj->count_c);
    }
}

void fx_tick_rouge_part_flash(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
    case 1:
        fx_anim_flipbook_rouge_part_flash(obj);
        if (--obj->timer < 0) {
            obj->state++;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
