/* @unit 0c03743c-0c0375d4 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*24))

void fx_spawn_wangtang_shot_trail(GameObject *owner)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) == 0)
        return;
    o->active = 1;
    o->visible = 1;
    o->slot = owner->slot;
    o->update = fx_tick_wangtang_shot_trail;
    o->flags = 15;
    o->prio = 25;
    o->owner = owner;
    o->pos.x = owner->pos.x;
    o->pos.y = owner->pos.y;
    o->pos.z = owner->pos.z;
    o->rot.x = owner->rot.x;
    o->rot.y = owner->rot.y;
    o->rot.z = owner->rot.z;
    o->vel.x = 0.0f;
    o->vel.y = 0.0f;
    o->vel.z = 0.0f;
    obj_part_set_model(o->part[0], ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * 24),
                       5);
    o->part[0]->active = 1;
    o->part[0]->flags = 0x1F;
    o->part[0]->scale.x = 1.5f;
    o->part[0]->scale.y = 1.5f;
    o->part[0]->scale.z = 1.5f;
}

void fx_tick_wangtang_shot_trail(GameObject *o)
{
    if (game_should_end_effects()) {
        o->state = 4;
    }
    switch (o->state) {
    case 0:
        o->timer = 1;
        o->state++;
    case 1:
        if (--o->timer == 0) {
            o->part[0]->flags = 0x41F;
            o->part[0]->color.a = 1.0f;
            o->timer = 30;
            o->state++;
        }
        break;
    case 2:
        o->part[0]->scale.x += 0.099999994f;
        o->part[0]->scale.y += 0.099999994f;
        {
            ObjPart **q = &o->part[0];
            (*q)->color.a -= 0.033333331f;
        }
        if (--o->timer == 0) {
            o->state++;
        }
        break;
    case 3:
    case 4:
        obj_destroy(o);
        break;
    }
}
