/* @unit 0c03c904-0c03cb28 -macsave=1 -extra=a=400 */
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))

void fx_spawn_rouge_joint_flame(owner, k) GameObject *owner;
char k;
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        o->update = fx_tick_rouge_joint_flame;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->owner = owner;
        o->kind = k;
        thunk_math_mat_get_translate(
            &PLAYER(owner->owner->slot)->body[PLAYER(owner->owner->slot)->power_form][4], &o->pos);
        o->pos.y += 50.0f;
        o->rot.y = k * 0x4000;
        o->part[0]->active = 1;
        o->part[0]->flags = 31;
        obj_part_set_model(o->part[0],
                           ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * 24), 9);
        o->part[0]->scale.x = 0.099999994f;
        o->part[0]->scale.y = 0.099999994f;
        o->part[0]->scale.z = 0.099999994f;
    }
}

void fx_spawn_rouge_joint_flame_set(GameObject *owner)
{
    int i;

    for (i = 0; i < 4; i++)
        fx_spawn_rouge_joint_flame(owner, i);
}

void fx_tick_rouge_joint_flame(GameObject *o)
{
    if (!o->owner) {
        obj_destroy(o);
        return;
    }
    o->visible = o->owner->visible;
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 60;
        o->vel = o->pos;
    case 1:
        if (--o->timer < 0)
            o->state++;
        o->rot.y += 910;
        o->rot.y &= 0xFFFF;
        o->pos.x = o->vel.x + math_sin_angle16(o->rot.y) * 50.0f;
        o->pos.z = o->vel.z + math_cos_angle16(o->rot.y) * 50.0f;
        o->part[0]->rot.y += 3640;
        o->part[0]->rot.y &= 0xFFFF;
        break;
    default:
        obj_destroy(o);
        break;
    }
}
