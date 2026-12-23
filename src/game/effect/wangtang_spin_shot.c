/* @unit 0c036180-0c036598 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*24))

void fx_spawn_player_fan_piece(GameObject *owner, unsigned char n)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = owner->slot;
        o->update = fx_tick_wangtang_spin_shot;
        o->flags = 15;
        o->prio = 25;
        o->owner = owner;
        o->count_c = n;
        o->vel.x = 0.0f;
        o->vel.y = 0.0f;
        o->vel.z = 0.0f;
        o->pos.x = owner->pos.x;
        o->pos.y = owner->pos.y;
        o->pos.z = owner->pos.z;
        o->rot.x = owner->rot.x + (int)((float)n * 0.0f / 360.0f);
        o->rot.y = owner->rot.y + (int)((float)n * 7864320.0f / 360.0f);
        o->rot.z = owner->rot.z + (int)((float)n * 0.0f / 360.0f);
        o->part[0]->active = 1;
        o->part[0]->flags = 31;
        obj_part_set_model(o->part[0], SPR(owner->slot), 6);
        if (0U) {
        }
    }
}

#define FOLLOW(o)                                                    \
    (o)->pos.x = (o)->owner->pos.x;                                  \
    (o)->pos.y = (o)->owner->pos.y;                                  \
    (o)->pos.z = (o)->owner->pos.z;                                  \
    (o)->rot.x += (int)((float)(o)->count_c * 6553.59961f / 360.0f); \
    (o)->rot.y += (int)((float)(o)->count_c * 65536.0f / 360.0f);    \
    (o)->rot.z += (int)((float)(o)->count_c * 32768.0f / 360.0f)
#define PLACE(o)                                                                        \
    (o)->part[0]->pos.x =                                                               \
        -((o)->owner->scale.x * math_sin_angle16(-(o)->part[0]->rot.x + 0x14000) *      \
          math_cos_angle16(-(o)->part[0]->rot.y + 0x14000) * 50.0f);                    \
    (o)->part[0]->pos.y =                                                               \
        (o)->owner->scale.y * math_cos_angle16(-(o)->part[0]->rot.x + 0x14000) * 50.0f; \
    (o)->part[0]->pos.z =                                                               \
        -((o)->owner->scale.z * math_sin_angle16(-(o)->part[0]->rot.x + 0x14000) *      \
          math_sin_angle16(-(o)->part[0]->rot.y + 0x14000) * 50.0f)

void fx_tick_wangtang_spin_shot(GameObject *o)
{
    if (game_should_end_effects()) {
        o->state = 4;
    }
    switch (o->state) {
    case 0:
        o->part[0]->scale.x = 0.099999994f;
        o->part[0]->scale.y = 0.099999994f;
        o->part[0]->scale.z = 2.0f;
        o->hit_on[2] = 1;
        o->timer = 240;
        o->state++;
    case 1:
        FOLLOW(o);
        o->part[0]->scale.x += 0.005f;
        o->part[0]->scale.y += 0.005f;
        o->part[0]->scale.z += (float)o->count_c / 100.0f + 0.099999994f;
        PLACE(o);
        if (!(((Fighter *)o->owner->owner->owner)->held & 0x400)) {
            o->state++;
        }
        break;
    case 2:
        FOLLOW(o);
        PLACE(o);
        if (o->nwalls) {
            o->timer = 10;
            o->state++;
        }
        if (--o->timer == 0) {
            o->timer = 10;
            o->state++;
        }
        break;
    case 3:
    case 4:
        obj_destroy(o);
        break;
    }
}
