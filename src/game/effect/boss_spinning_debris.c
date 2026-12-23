/* @unit 0c0416d8-0c041820 -extra=a=400 */

#define OWN_game_should_end_effects
#include "game/globals.h"
#include "game/protos.h"

extern int game_should_end_effects(GameObject *o);

void fx_spawn_boss_spinning_debris(GameObject *owner)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        o->update = fx_tick_boss_spinning_debris;
        o->pos = owner->pos;
        o->rot = owner->rot;
        o->vel.x = o->vel.y = o->vel.z = 0.0f;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        obj_part_set_model(o->part[0],
                           ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * 24), 0);
        o->part[0]->active = 1;
        o->part[0]->flags = 0x41f;
        o->part[0]->color.a = 1.0f;
        o->part[0]->rot.x += 0x4000;
        o->owner = owner;
        o->state = 0;
        o->count_a = 4;
    }
}

void fx_tick_boss_spinning_debris(GameObject *o)
{
    if (game_should_end_effects(o) == 1) {
        o->state = -1;
    }
    switch (o->state) {
    case 0:
        if ((o->part[0]->color.a = (float)o->count_a / 4.0f) <= 0.0f) {
            o->part[0]->color.a = 0.0f;
            o->state++;
        }
        o->count_a--;
        break;
    default:
        obj_destroy(o);
        break;
    }
}
