/* @unit 0c0bce68-0c0bcfbc -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"


void fx_spawn_19(GameObject *owner, char kind)
{
    GameObject *o;

    if ((o = obj_create(1, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        o->update = fx_update_19;
        o->pos = owner->pos;
        o->rot = owner->rot;
        o->vel.x = o->vel.y = o->vel.z = 0.0f;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->state = kind;
        o->sub = 0;
        switch (kind) {
        case 0:
            obj_part_set_model(o->part[0],
                               ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * 24), 3);
            o->part[0]->active = 1;
            o->part[0]->flags = 0x41F;
            o->part[0]->color.a = 1.0f;
            o->scale.x = 0.29999998f;
            o->scale.y = 0.29999998f;
            o->scale.z = 0.29999998f;
            o->pos.y += 50.0f;
            o->owner = owner;
            o->timer = 60;
            break;
        case 1:
            obj_part_set_model(o->part[0],
                               ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * 24), 4);
            o->part[0]->active = 1;
            o->part[0]->flags = 0x41F;
            o->part[0]->color.a = 1.0f;
            o->scale.x = 0.29999998f;
            o->scale.y = 0.29999998f;
            o->scale.z = 0.29999998f;
            o->owner = owner;
            o->timer = 60;
            break;
        }
    }
}
