/* @unit 0c0382a8-0c038418 -extra=a=400 */

#include "game/globals.h"
#include "game/protos.h"

#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*24))

void fx_spawn_jack_model_row(GameObject *owner)
{
    GameObject *o;
    int i;

    if ((o = obj_create(5, 1, 2, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = owner->slot;
        o->update = fx_tick_jack_model_row;
        o->owner = owner;
        o->flags = 15;
        o->prio = 25;
        o->pos.x = owner->pos.x;
        o->pos.y = owner->pos.y + 4.0f;
        o->pos.z = owner->pos.z;
        o->rot.x = owner->rot.x;
        o->rot.y = owner->rot.y;
        o->rot.z = owner->rot.z;
        o->scale.x = owner->scale.x;
        o->scale.y = owner->scale.y;
        o->scale.z = owner->scale.z;
        for (i = 0; i < 2; i++) {
            obj_part_set_model(o->part[i], SPR(owner->slot), 6 + i * 3);
            o->part[i]->active = 1;
            o->part[i]->flags = 0x41F;
            o->part[i]->pos.x = 0.0f;
            o->part[i]->pos.y = 0.0f - (float)i * 1.0f;
            o->part[i]->pos.z = 0.0f;
            o->part[i]->scale.x = 1.0f;
            o->part[i]->scale.y = 1.0f;
            o->part[i]->scale.z = 1.0f;
            o->part[i]->rot.x = 0;
            o->part[i]->rot.y = 0;
            o->part[i]->rot.z = 0;
        }
    }
}
