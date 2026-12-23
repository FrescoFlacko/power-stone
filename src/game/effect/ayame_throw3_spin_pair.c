/* @unit 0c039aa0-0c039c6c -extra=a=400 */
#include "game/globals.h"

#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*24))
extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
void fx_tick_ayame_throw3_spin_pair(GameObject *o);

void fx_spawn_ayame_throw3_spin_pair(Vec3 *pos, char id)
{
    GameObject *o;
    ObjPart *p;
    int i;

    if ((o = obj_create(5, 1, 2, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = id;
        o->flags = 1;
        o->prio = 25;
        o->state = 0;
        o->sub = 0;
        o->timer = 0;
        o->count_a = 0;
        o->pos = *pos;
        o->rot = k_ayame_throw3_spin_pair_rot;
        o->scale = k_ayame_throw3_spin_pair_scale;
        o->attach_mtx = 0;
        o->update = fx_tick_ayame_throw3_spin_pair;
        for (i = 0; i < 2; i++) {
            p = o->part[i];
            obj_part_set_model(p, SPR(id), 21);
            p->active = 1;
            p->flags = 569;
            p->color.r = 1.0f;
            p->color.g = 1.0f;
            p->color.b = 1.0f;
        }
    }
}

void fx_tick_ayame_throw3_spin_pair(GameObject *o)
{
    int i;
    ObjPart *p;

    o->timer++;
    switch (o->state) {
    case 0:
        o->state++;
        break;
    case 1:
        for (i = 0; i < 2; i++) {
            p = o->part[i];
            if (i == 0)
                p->rot.z += 1456;
            else
                p->rot.z -= 1456;
            p->scale.x += 0.19999999f;
            p->scale.y += 0.19999999f;
            p->color.r -= 0.089999996f;
            p->color.g -= 0.089999996f;
            p->color.b -= 0.089999996f;
            if (p->color.r <= 0.0f)
                p->color.r = 0.0f;
            if (p->color.g <= 0.0f)
                p->color.g = 0.0f;
            if (p->color.b <= 0.0f)
                p->color.b = 0.0f;
        }
        if (o->timer >= 10)
            o->state++;
        break;
    default:
        obj_destroy(o);
        break;
    }
}
