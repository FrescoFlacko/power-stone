/* @unit 0c04b1f0-0c04b428 -macsave=1 -extra=a=400 */
#include "game/globals.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern float math_rand_float(void);
extern void fx_tick_state23_ring(GameObject *o);
void fx_tick_state23_ring_group(GameObject *o);
void fx_spawn_state23_ring(GameObject *owner, signed char kind, signed char index);

void fx_spawn_state23_ring_group(GameObject *owner)
{
    GameObject *o;

    if ((o = obj_create(6, 1, 0, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 0;
        o->timer = 0;
        o->update = fx_tick_state23_ring_group;
        o->owner = owner;
    }
}

void fx_tick_state23_ring_group(GameObject *o)
{
    int i;

    if (o->timer == 0) {
        for (i = 0; i < 5; i++) {
            fx_spawn_state23_ring(o->owner, 0, i);
        }
    }
    if (o->timer == 0) {
        fx_spawn_state23_ring(o->owner, 1, 0);
    }
    if (o->timer == 3) {
        fx_spawn_state23_ring(o->owner, 1, 0);
    }
    if (o->timer == 6) {
        fx_spawn_state23_ring(o->owner, 1, 0);
    }
    if (o->timer == 9) {
        fx_spawn_state23_ring(o->owner, 1, 0);
    }
    if (o->timer == 12) {
        fx_spawn_state23_ring(o->owner, 1, 0);
    }
    if (o->timer >= 24) {
        obj_destroy(o);
    }
    o->timer++;
}

void fx_spawn_state23_ring(GameObject *owner, signed char kind, signed char index)
{
    GameObject *o;

    if ((o = obj_create(6, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->state = 0;
        o->sub = 0;
        o->timer = 0;
        o->count_a = 0;
        o->kind = kind;
        o->flags = 0x21F;
        o->prio = 32;
        o->update = fx_tick_state23_ring;
        o->attach_mtx = 0;
        o->owner = owner;
        o->scale = k_state23_ring_scale;
        o->tint = k_state23_ring_scale;
        obj_part_set_model(o->part[0], g_res_kyoutsuu, kind + 70);
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
        o->part[0]->pos.y = index * 50;
        o->part[0]->rot.y =
            (owner->rot.y + (int)((float)((unsigned int)(math_rand_float() * 255.0f) % 18 * 20) *
                                  65536.0f / 360.0f)) &
            0xFFFF;
    }
}
