/* @unit 0c0380d4-0c0382a8 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*24))

void fx_spawn_jack_blade_spin_flash(GameObject *owner)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = owner->slot;
        o->update = fx_tick_jack_blade_spin_flash;
        o->owner = owner;
        o->flags = 31;
        o->prio = 25;
        o->pos.x = owner->pos.x;
        o->pos.y = owner->pos.y;
        o->pos.z = owner->pos.z;
        o->rot.x = owner->rot.x;
        o->rot.y = owner->rot.y;
        o->rot.z = owner->rot.z;
        o->scale.x = owner->scale.x;
        o->scale.y = owner->scale.y;
        o->scale.z = owner->scale.z;
        obj_part_set_model(o->part[0], SPR(owner->slot), 1);
        o->part[0]->active = 1;
        o->part[0]->flags = 31;
        o->part[0]->scale.x = 2.0f;
        o->part[0]->scale.y = 1.7999999f;
        o->part[0]->scale.z = 1.7999999f;
        o->part[0]->rot.x = 0;
        o->part[0]->rot.y = 0;
        o->part[0]->rot.z = 0;
    }
}

void fx_tick_jack_blade_spin_flash(GameObject *o)
{
    if (game_should_end_effects())
        o->state = 3;
    switch (o->state) {
    case 0:
        o->timer = 20;
        o->state++;
    case 1:
        o->pos.x += (o->owner->pos.x - o->pos.x) / (30.0f - o->timer);
        o->pos.y += (o->owner->pos.y - o->pos.y) / (30.0f - o->timer);
        o->pos.z += (o->owner->pos.z - o->pos.z) / (30.0f - o->timer);
        o->rot.x += 9102;
        if (!--o->timer)
            o->state++;
        break;
    case 2:
    case 3:
        obj_destroy(o);
        break;
    }
}
