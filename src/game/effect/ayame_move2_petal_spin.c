/* @unit 0c03af38-0c03b1ec -extra=a=400 */
#include "game/globals.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern int math_rand_next(void);
void fx_tick_ayame_move2_petal_spin(GameObject *o);

void fx_spawn_ayame_move2_petal_spin(Vec3 *pos, char id)
{
    GameObject *o;
    ObjPart *p;
    int i;

    if ((o = obj_create(5, 1, 10, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = id;
        o->flags = 0x405;
        o->prio = 25;
        o->state = 0;
        o->sub = 0;
        o->timer = 0;
        o->count_a = 0;
        o->alpha = 1.0f;
        o->pos = *pos;
        o->rot = k_ayame_move2_petal_spin_rot;
        o->scale = k_ayame_move2_petal_spin_scale;
        o->attach_mtx = 0;
        o->update = fx_tick_ayame_move2_petal_spin;
        for (i = 0; i < 10; i++) {
            p = o->part[i];
            obj_part_set_model(p, ((char *)g_spr_bank_player_fx) + (signed char)(id * 24), 0);
            p->active = 1;
            p->flags = 7;
        }
    }
}

void fx_tick_ayame_move2_petal_spin(GameObject *o)
{
    ObjPart *p;
    int i;

    o->scale.x *= 1.04999995f;
    o->scale.y *= 1.04999995f;
    o->scale.z *= 1.04999995f;
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 0;
        for (i = 0; i < 10; i++) {
            o->part[i]->pos.x = (float)(math_rand_next() % 50) + -25.0f;
            o->part[i]->pos.y = (float)(math_rand_next() % 200) + 0.0f;
            o->part[i]->pos.z = (float)(math_rand_next() % 50) + -25.0f;
        }
        break;
    case 1:
        o->rot.y += 910;
        for (i = 0; i < 10; i++) {
            p = o->part[i];
            p->pos.x *= 1.0999999f;
            p->pos.y -= 0.5f;
            p->pos.z *= 1.0999999f;
            p->rot.x += 2731;
            p->rot.y += 5461;
        }
        o->timer++;
        if (o->timer >= 30) {
            o->alpha -= 0.0333333313f;
            if (o->alpha <= 0.0f) {
                o->alpha = 0.0f;
            }
        }
        if (++o->timer >= 60) {
            o->state++;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}
