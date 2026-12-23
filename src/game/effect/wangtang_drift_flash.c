/* @unit 0c0372a8-0c03743c -extra=a=400 */

#define OWN_game_should_end_effects
#include "game/globals.h"
#include "game/protos.h"

extern int game_should_end_effects(GameObject *o);


void fx_spawn_wangtang_drift_flash(GameObject *owner)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = owner->slot;
        o->update = fx_tick_wangtang_drift_flash;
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
        obj_part_set_model(o->part[0],
                           ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * 24), 15);
        o->part[0]->active = 1;
        o->part[0]->flags = 31;
    }
}

void fx_tick_wangtang_drift_flash(GameObject *o)
{
    if (game_should_end_effects(o)) {
        o->state = 4;
    }
    switch (o->state) {
    case 0:
        o->part[0]->scale.x = 1.0f;
        o->part[0]->scale.y = 1.0f;
        o->part[0]->scale.z = 1.0f;
        o->timer = 1;
        o->state++;
    case 1:
        if (--o->timer == 0) {
            o->part[0]->flags = 0x21f;
            o->part[0]->color.r = 1.0f;
            o->part[0]->color.g = 1.0f;
            o->part[0]->color.b = 1.0f;
            o->timer = 30;
            o->state++;
        }
        break;
    case 2:
        o->part[0]->color.r -= 0.0333333313f;
        o->part[0]->color.g -= 0.0333333313f;
        o->part[0]->color.b -= 0.0333333313f;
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
