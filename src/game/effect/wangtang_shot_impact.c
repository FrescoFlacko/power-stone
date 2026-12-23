/* @unit 0c0367e4-0c036a6c -extra=a=400 */
#include "game/globals.h"

extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern int game_should_end_effects(void);
extern float math_sin_angle16(int a);
extern float math_cos_angle16(int a);
void obj_tick_wangtang_shot_impact(GameObject *o);

void obj_spawn_wangtang_shot_impact(GameObject *owner, char k)
{
    GameObject *o;
    float s;

    if ((o = obj_create(1, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = owner->slot;
        o->update = obj_tick_wangtang_shot_impact;
        o->owner = owner;
        o->flags = 15;
        o->prio = 25;
        o->pos.x = owner->pos.x;
        o->pos.y = owner->pos.y;
        o->pos.z = owner->pos.z;
        o->rot.x = owner->rot.x;
        o->rot.y = owner->rot.y;
        o->rot.z = owner->rot.z;
        s = k == 0 ? 1.5f : 2.25f;
        obj_part_set_model(o->part[0],
                           ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * 24), 6);
        o->part[0]->active = 1;
        o->part[0]->flags = 31;
        o->part[0]->scale.x = s;
        o->part[0]->scale.y = s;
        o->part[0]->scale.z = 0.0f;
    }
}

void obj_tick_wangtang_shot_impact(GameObject *o)
{
    ObjPart **pp;

    if (game_should_end_effects())
        o->state = 4;
    switch (o->state) {
    case 0:
        o->vel.x =
            math_sin_angle16(0x14000 - o->rot.x) * math_cos_angle16(0x14000 - o->rot.y) * 50.0f;
        o->vel.y = math_cos_angle16(0x14000 - o->rot.x) * 50.0f;
        o->vel.z =
            math_sin_angle16(0x14000 - o->rot.x) * math_sin_angle16(0x14000 - o->rot.y) * 50.0f;
        o->special_flag = 2;
        o->timer = 60;
        o->state++;
    case 1:
        if (o->nwalls || --o->timer == 0) {
            o->pos.x -= o->vel.x;
            o->pos.y += o->vel.y;
            o->pos.z -= o->vel.z;
            pp = o->part;
            (*pp)->scale.z -= 0.024999999f;
            o->timer = 60;
            o->state++;
        } else {
            o->pos.x += o->vel.x;
            o->pos.y -= o->vel.y;
            o->pos.z += o->vel.z;
            pp = o->part;
            (*pp)->scale.z += 0.024999999f;
        }
        break;
    case 2:
        pp = o->part;
        (*pp)->scale.z -= 0.024999999f;
        if (o->part[0]->scale.z < 0.0f || --o->timer == 0)
            o->state++;
        break;
    case 3:
    case 4:
        obj_destroy(o);
        break;
    }
}
