/* @unit 0c04b1f0-0c04b428 -macsave=1 -extra=a=400 */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern float math_rand_float(void);
extern void fx_tick_state23_ring(GameObject *o);
void fx_tick_state23_ring_group(GameObject *o);
void fx_spawn_state23_ring(GameObject *owner, signed char kind, signed char index);

/* Spawns the hidden controller for the ring effect of player state 23. */
void fx_spawn_state23_ring_group(GameObject *owner)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_DELAYED, 1, 0, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 0;
        obj->timer = 0;
        obj->update = fx_tick_state23_ring_group;
        obj->owner = owner;
    }
}

/* On the first frame spawns five stacked rings of kind 0, then one ring of kind 1 on frames 0, 3,
   6, 9 and 12. */
void fx_tick_state23_ring_group(GameObject *obj)
{
    int i;

    if (obj->timer == 0) {
        for (i = 0; i < 5; i++) {
            fx_spawn_state23_ring(obj->owner, 0, i);
        }
    }
    if (obj->timer == 0) {
        fx_spawn_state23_ring(obj->owner, 1, 0);
    }
    if (obj->timer == 3) {
        fx_spawn_state23_ring(obj->owner, 1, 0);
    }
    if (obj->timer == 6) {
        fx_spawn_state23_ring(obj->owner, 1, 0);
    }
    if (obj->timer == 9) {
        fx_spawn_state23_ring(obj->owner, 1, 0);
    }
    if (obj->timer == 12) {
        fx_spawn_state23_ring(obj->owner, 1, 0);
    }
    if (obj->timer >= 24) {
        obj_destroy(obj);
    }
    obj->timer++;
}

/* Spawns one ring at the owner, turned by a random multiple of 20 degrees. index raises it in
   steps of 50 units. */
void fx_spawn_state23_ring(GameObject *owner, signed char kind, signed char index)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_DELAYED, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->state = 0;
        obj->sub = 0;
        obj->timer = 0;
        obj->count_a = 0;
        obj->kind = kind;
        obj->flags = DRAW_POS_ROT_SCALE | DRAW_TINT;
        obj->prio = LIGHT_STEADY;
        obj->update = fx_tick_state23_ring;
        obj->attach_mtx = 0;
        obj->owner = owner;
        obj->scale = k_state23_ring_scale;
        obj->tint = k_state23_ring_scale;
        obj_part_set_model(obj->part[0], g_res_kyoutsuu, kind + 70);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
        obj->part[0]->pos.y = index * 50;
        obj->part[0]->rot.y =
            (owner->rot.y + (int)((float)((unsigned int)(math_rand_float() * RAND_SPAN) % 18 * 20) *
                                  ANGLE_TURN / DEGREES_TURN)) &
            0xFFFF;
    }
}
