/* @unit 0c038640-0c0387ec -extra=a=400 */
#define OWN_game_should_end_effects
#include "game/globals.h"
#include "game/protos.h"

#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*24))
extern int game_should_end_effects(GameObject *o);

void fx_spawn_jack_owner_marker(GameObject *owner)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = owner->slot;
        o->update = fx_tick_jack_owner_marker;
        o->owner = owner;
        o->flags = 15;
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
        obj_part_set_model(o->part[0], SPR(owner->slot), 6);
        o->part[0]->active = 1;
        o->part[0]->flags = 0x41F;
        o->part[0]->pos.x = 0.0f;
        o->part[0]->pos.y = 0.0f;
        o->part[0]->pos.z = 0.0f;
        o->part[0]->scale.x = 1.0f;
        o->part[0]->scale.y = 1.0f;
        o->part[0]->scale.z = 1.0f;
        o->part[0]->rot.x = 0;
        o->part[0]->rot.y = 0;
        o->part[0]->rot.z = 0;
        o->part[0]->color.a = 1.0f;
    }
}

void fx_tick_jack_owner_marker(GameObject *o)
{
    if (game_should_end_effects(o)) {
        o->state = 4;
    }
    switch (o->state) {
    case 0:
        o->timer = 40;
        o->state++;
    case 1:
        o->part[0]->pos.y += 5.0f;
        if (--o->timer == 0) {
            o->state++;
        }
        break;
    case 2:
        o->part[0]->pos.y += 5.0f;
        o->part[0]->color.a -= 0.049999997f;
        if (o->part[0]->color.a < 0.0f) {
            o->state++;
        }
        break;
    case 3:
    case 4:
        obj_destroy(o);
        break;
    }
}
