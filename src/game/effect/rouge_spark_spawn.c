/* @unit 0c03b86c-0c03ba28 -macsave=1 -extra=a=400 */
#define OWN_g_players
#include "game/globals.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern float math_rand_float(void);
extern void fx_tick_rouge_spark_burst(GameObject *o);

GameObject *fx_spawn_rouge_spark_burst(owner)
GameObject *owner;
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        o->update = fx_tick_rouge_spark_burst;
        o->pos = owner->pos;
        (*(Vec3 *)&o->rot) = (*(Vec3 *)&owner->rot);
        o->scale.x = o->scale.y = o->scale.z = 0.099999994f;
        thunk_math_mat_get_translate(
            &PLAYER(owner->slot)->body[PLAYER(owner->slot)->power_form][12], &o->pos);
        o->part[0]->active = 1;
        o->part[0]->flags = 575;
        obj_part_set_model(o->part[0],
                           ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * 24),
                           (unsigned int)(math_rand_float() * 255.0f) % 16 + 10);
        o->part[0]->scale.x = o->scale.x;
        o->part[0]->scale.y = o->scale.y;
        o->part[0]->scale.z = o->scale.z;
        o->part[0]->color.a = 1.0f;
        o->part[0]->color.r = 1.0f;
        o->part[0]->color.g = 1.0f;
        o->part[0]->color.b = 1.0f;
        o->owner = owner;
    }
    return o;
}

void fx_spawn_rouge_spark_burst_set(GameObject *owner, signed char variant)
{
    int i;
    GameObject *e;

    for (i = 0; i < 6; i++) {
        if ((e = fx_spawn_rouge_spark_burst(owner, variant)) != 0)
            e->kind = i;
    }
}
