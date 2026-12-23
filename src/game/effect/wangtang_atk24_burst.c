/* @unit 0c036598-0c0367e4 -extra=a=400 */
#include "game/globals.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern int game_should_end_effects(void);
extern float math_rand_float(void);
extern void fx_tick_wangtang_atk24_burst(GameObject *o);

void fx_spawn_wangtang_atk24_burst(GameObject *owner, signed char kind)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = owner->slot;
        o->update = fx_tick_wangtang_atk24_burst;
        o->owner = owner;
        o->flags = 15;
        o->prio = 25;
        o->pos.x = owner->pos.x;
        o->pos.y = owner->pos.y;
        o->pos.z = owner->pos.z;
        o->rot.x = 0;
        o->rot.y = 0;
        o->rot.z = 0;
        o->count_c = (unsigned char)kind;
        o->part[0]->active = 1;
        o->part[0]->flags = 31;
        obj_part_set_model(
            o->part[0], ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * 24), kind + 1);
        if (0U)
            o->visible = 1;
    }
}

void fx_tick_wangtang_atk24_burst(GameObject *o)
{
    if (game_should_end_effects()) {
        o->state = 5;
    }
    switch (o->state) {
    case 0:
        o->part[0]->scale.x = 0.0f;
        o->part[0]->scale.y = 1.0f;
        o->part[0]->scale.z = 0.0f;
        o->timer = 10;
        o->state++;
    case 1:
        o->part[0]->scale.x = o->part[0]->scale.z += 0.099999994f;
        o->pos.x = o->owner->pos.x;
        o->pos.y = o->owner->pos.y;
        o->pos.z = o->owner->pos.z;
        o->rot.y += 0x182D;
        if (--o->timer == 0) {
            o->state++;
        }
        break;
    case 2:
        if (o->count_c == 3) {
            o->part[0]->scale.x = o->part[0]->scale.z =
                (float)((unsigned int)(math_rand_float() * 255.0f) % 60) / 100.0f + 0.7f;
        }
        o->pos.x = o->owner->pos.x;
        o->pos.y = o->owner->pos.y;
        o->pos.z = o->owner->pos.z;
        o->rot.y += 0x182D;
        if (o->owner->step2 > 2 || ((signed char *)o->owner)[0x71BA] != 11) {
            o->timer = 10;
            o->state++;
        }
        break;
    case 3:
        o->part[0]->scale.x = o->part[0]->scale.z -= 0.099999994f;
        o->pos.x = o->owner->pos.x;
        o->pos.y = o->owner->pos.y;
        o->pos.z = o->owner->pos.z;
        o->rot.y += 0x182D;
        if (--o->timer == 0) {
            o->state++;
        }
        break;
    case 4:
    case 5:
        obj_destroy(o);
        break;
    }
}
