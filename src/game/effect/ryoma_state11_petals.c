/* @unit 0c0342a0-0c034530 -extra=a=400 */
#include "game/globals.h"

extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern float math_rand_float(void);
extern float math_sin_angle16(int a);
extern float math_cos_angle16(int a);
extern void math_vec3_add(Vec3 *d, Vec3 *a, Vec3 *b);
#define RAND(n) ((unsigned int)(math_rand_float() * 255.0f) % (n))
void fx_tick_ryoma_state11_petals(GameObject *o);

void fx_spawn_ryoma_state11_petals(GameObject *owner)
{
    GameObject *o;
    ObjPart *p;
    int i, a;
    float s, c;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->flags = 15;
        o->owner = owner;
        if (owner->slot)
            o->prio = 4;
        else
            o->prio = 2;
        o->update = fx_tick_ryoma_state11_petals;
        o->rot = owner->rot;
        o->pos = owner->pos;
        o->pos.y += 50.0f + 20.0f * RAND(20);
        a = RAND(16) << 12;
        s = math_sin_angle16(a);
        c = math_cos_angle16(a);
        o->pos.x += 150.0f * s;
        o->pos.z += 150.0f * c;
        o->vel.y = -2.0f;
        a = RAND(16) << 10;
        s = math_sin_angle16(a);
        c = math_cos_angle16(a);
        o->vel.x = -(s * 2.0f);
        o->vel.z = -(c * 2.0f);
        for (i = 0; i < o->nparts; i++) {
            p = o->part[i];
            p->active = 1;
            p->flags = 15;
            obj_part_set_model(p, ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * 24),
                               k_ryoma_petal_models[0]);
        }
    }
}

void fx_tick_ryoma_state11_petals(GameObject *o)
{
    if (((Fighter *)o->owner)->state_id != 21) {
        obj_destroy(o);
        return;
    }
    switch (o->state) {
    case 0:
        o->state++;
    case 1:
        math_vec3_add(&o->pos, &o->pos, &o->vel);
        o->rot.x += 0x38E;
        o->rot.y += 0x71C;
        o->rot.z += 0xAAA;
        if (o->pos.y <= 0.0f)
            o->state++;
        break;
    default:
        obj_destroy(o);
        break;
    }
}
