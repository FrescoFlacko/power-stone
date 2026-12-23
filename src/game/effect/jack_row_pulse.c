/* @unit 0c0387ec-0c038a0c -extra=a=400 */
#define OWN_game_should_end_effects
#include "game/globals.h"
#include "game/protos.h"

extern int game_should_end_effects(GameObject *o);

void fx_spawn_jack_row_pulse(GameObject *owner)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = owner->slot;
        o->update = fx_tick_jack_row_pulse;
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
        obj_part_set_model(o->part[0],
                           ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * 24), 10);
        o->part[0]->active = 1;
        o->part[0]->flags = 31;
        o->part[0]->pos.x = 0.0f;
        o->part[0]->pos.y = 0.0f;
        o->part[0]->pos.z = 0.0f;
        o->part[0]->scale.x = 0.0f;
        o->part[0]->scale.y = 0.0f;
        o->part[0]->scale.z = 0.0f;
        o->part[0]->rot.x = 0;
        o->part[0]->rot.y = 0;
        o->part[0]->rot.z = 0;
    }
}

void fx_tick_jack_row_pulse(GameObject *o)
{
    if (game_should_end_effects(o)) {
        o->state = 6;
    }
    switch (o->state) {
    case 0:
        o->part[0]->scale.x += 0.01f;
        o->part[0]->scale.z += 0.01f;
        o->timer = 20;
        o->state++;
        break;
    case 1:
        o->part[0]->scale.y += 0.099999994f;
        if (--o->timer == 0) {
            o->timer = 10;
            o->state++;
        }
        break;
    case 2:
        o->part[0]->scale.x += 0.099999994f;
        o->part[0]->scale.y -= 0.14999999f;
        o->part[0]->scale.z += 0.099999994f;
        o->part[0]->rot.y += 182;
        if (--o->timer == 0) {
            o->state++;
        }
        break;
    case 3:
        o->part[0]->rot.y += 182;
        if (o->owner->state > 3) {
            o->timer = 10;
            o->state++;
        }
        break;
    case 4:
        o->part[0]->rot.y += 182;
        o->part[0]->scale.y -= 0.049999997f;
        if (--o->timer == 0) {
            o->state++;
        }
        break;
    case 5:
    case 6:
        obj_destroy(o);
        break;
    }
}
