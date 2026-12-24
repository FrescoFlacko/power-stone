/* @unit 0c0c7aa0-0c0c7c2c -extra=a=400 */

#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"


/* Spawns one of Valgas's lightning bursts with attack record 122. It cannot hit until it has been
   placed. */
void fx_burst_create(GameObject *owner, unsigned char arg1)
{
    GameObject *obj;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 2, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS | DRAW_BILLBOARD;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_burst_update;
        obj->pos = owner->pos;
        obj->rot = owner->rot;
        obj->scale = k_fx_burst_scale;
        obj->special_flag = 2;
        obj->owner = owner;
        obj->count_c = arg1;
        obj->hit_a = 0;
        obj->hit_b = 0;
        obj_set_record_char(obj, 122);
        obj->hit_on[0] = 1;
        obj->hit_on[1] = 1;
        obj->hit_on[2] = 1;
        for (i = 0; i < 2; i++) {
            obj_part_set_model(
                obj->part[i],
                ((char *)g_spr_bank_player_fx) + (signed char)(obj->slot * SPR_BANK_SIZE), 33);
            obj->part[i]->active = 1;
            obj->part[i]->flags = DRAW_POS_ROT_SCALE | DRAW_TINT;
            obj->part[i]->pos = k_fx_burst_pos;
            obj->part[i]->rot = k_fx_burst_rot;
            obj->part[i]->scale = k_fx_burst_scale;
            (*(Vec3 *)&obj->part[i]->color.r) = k_fx_burst_scale;
            obj->part[i]->color.r = obj->part[i]->color.b = obj->part[i]->color.g = 1.0f;
        }
    }
}
