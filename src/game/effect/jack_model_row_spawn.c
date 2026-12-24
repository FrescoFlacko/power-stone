/* @unit 0c0382a8-0c038418 -extra=a=400 */

#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*SPR_BANK_SIZE))

/* Spawns two flat transparent models under Jack, one unit apart. */
void fx_spawn_jack_model_row(GameObject *owner)
{
    GameObject *obj;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 2, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = owner->slot;
        obj->update = fx_tick_jack_model_row;
        obj->owner = owner;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->pos.x = owner->pos.x;
        obj->pos.y = owner->pos.y + 4.0f;
        obj->pos.z = owner->pos.z;
        obj->rot.x = owner->rot.x;
        obj->rot.y = owner->rot.y;
        obj->rot.z = owner->rot.z;
        obj->scale.x = owner->scale.x;
        obj->scale.y = owner->scale.y;
        obj->scale.z = owner->scale.z;
        for (i = 0; i < 2; i++) {
            obj_part_set_model(obj->part[i], SPR(owner->slot), 6 + i * 3);
            obj->part[i]->active = 1;
            obj->part[i]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
            obj->part[i]->pos.x = 0.0f;
            obj->part[i]->pos.y = 0.0f - (float)i * 1.0f;
            obj->part[i]->pos.z = 0.0f;
            obj->part[i]->scale.x = 1.0f;
            obj->part[i]->scale.y = 1.0f;
            obj->part[i]->scale.z = 1.0f;
            obj->part[i]->rot.x = 0;
            obj->part[i]->rot.y = 0;
            obj->part[i]->rot.z = 0;
        }
    }
}
