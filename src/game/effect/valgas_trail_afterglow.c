/* @unit 0c03ed0c-0c03ef18 -extra=a=400 */

#include "game/globals.h"

extern GameObject *obj_create(int, int, int, int);
extern void obj_destroy(GameObject *);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void fx_update_trail_chain(GameObject *);

void fx_tick_valgas_trail_afterglow(GameObject *o);

void fx_spawn_valgas_trail_afterglow(GameObject *owner)
{
    GameObject *o;
    ObjPart *p;
    int i;

    if ((o = obj_create(5, 1, 10, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        o->update = fx_tick_valgas_trail_afterglow;
        o->pos = owner->pos;
        o->rot = owner->rot;
        o->scale = k_valgas_trail_afterglow_scale_one;
        o->attach_mtx = 0;
        o->owner = owner;
        for (i = 0; i < 10; i++) {
            p = o->part[i];
            p->active = 0;
            obj_part_set_model(p, ((char *)g_spr_bank_player_fx) + (signed char)(o->slot * 24), 25);
            p->flags = 0x411;
            p->vel.x = (float)(i * 2);
            p->scale = k_valgas_trail_afterglow_scale_zero;
            p->pos.z = (float)i * 200.0f;
            p->color.a = 1.0f;
        }
    }
}

void fx_tick_valgas_trail_afterglow(GameObject *o)
{
    GameObject *owner;
    ObjPart *p;
    int i;
    int cnt;

    switch (o->state) {
    case 0:
        cnt = 0;
        for (i = 0; i < 10; i++) {
            p = o->part[i];
            if (p->vel.x != 0.0f || p->active != 0) {
                cnt++;
                if (p->vel.x) {
                    if (--p->vel.x == 0.0f) {
                        owner = o->owner;
                        if (owner->update == fx_update_trail_chain &&
                            (*((float *)&owner->count_b)) >= p->pos.z) {
                            p->active = 1;
                        }
                    }
                }
                if (p->vel.x == 0.0f && p->active != 0) {
                    p->scale.x += 0.099999994f;
                    p->scale.y += 0.099999994f;
                    if ((p->scale.z += 0.099999994f) >= 1.0f) {
                        if ((p->color.a -= 0.125f) <= 0.0f) {
                            p->active = 0;
                        }
                    }
                }
            }
        }
        if (cnt == 0) {
            o->state++;
        }
        break;
    case 1:
        obj_destroy(o);
        break;
    }
}
