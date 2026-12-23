/* @unit 0c0375d4-0c037848 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"


#define RAND_ANGLE() \
    ((int)((float)((unsigned int)(math_rand_float() * 255.0f) % 360) * 65536.0f / 360.0f))

void fx_spawn_wangtang_trail_puff(GameObject *owner)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) == 0)
        return;
    o->active = 1;
    o->visible = 1;
    o->slot = owner->slot;
    o->update = fx_tick_wangtang_trail_puff;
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
                       18);
    o->part[0]->active = 1;
    o->part[0]->flags = 0x41F;
    o->part[0]->scale.x = 0.0f;
    o->part[0]->scale.y = 0.0f;
    o->part[0]->scale.z = 0.0f;
    o->part[0]->rot.x = RAND_ANGLE();
    o->part[0]->rot.y = RAND_ANGLE();
    o->part[0]->rot.z = RAND_ANGLE();
    o->part[0]->color.a = 1.0f;
}

void fx_tick_wangtang_trail_puff(GameObject *o)
{
    if (game_should_end_effects()) {
        o->state = 3;
    }
    switch (o->state) {
    case 0:
        o->timer = 16;
        o->state++;
    case 1:
        o->part[0]->scale.x += 0.049999997f;
        o->part[0]->scale.y += 0.049999997f;
        o->part[0]->scale.z += 0.049999997f;
        if (--o->timer == 0) {
            o->state++;
        }
        break;
    case 2:
    case 3:
        obj_destroy(o);
        break;
    }
}
