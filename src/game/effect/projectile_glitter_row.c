/* @unit 0c0498c4-0c049b7c -extra=a=400 */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
typedef struct {
    signed char frame[8];
    signed char wait[8];
    signed char next; /* 0x10 */
    signed char count; /* 0x11 */
    signed char stop; /* 0x12 */
    signed char f13;
} Work;
extern int game_should_end_effects(GameObject *o);
extern void obj_part_change_model(ObjPart *p, void *res, char id);
extern void *memset(void *p, int v, unsigned int n);
void fx_tick_projectile_glitter_row(GameObject *o);

/* Spawns eight hidden glitter sprites that a projectile leaves behind as it flies. */
void fx_spawn_projectile_glitter_row(GameObject *owner)
{
    register GameObject *obj;
    register ObjPart *part;
    signed char i;
    Vec3 unused_v;

    if ((obj = obj_create(OBJ_CLASS_DELAYED, 1, 8, 0))) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = 2;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHT_STEADY;
        obj->update = fx_tick_projectile_glitter_row;
        obj->attach_mtx = 0;
        obj->rot.z = 0;
        obj->rot.y = 0;
        obj->rot.x = 0;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->owner = owner;
        for (i = 0; i < 8; i++) {
            obj_part_set_model(obj->part[i], g_res_kyoutsuu, 92);
            part = obj->part[i];
            part->active = 0;
            part->flags = DRAW_POS | DRAW_SCALE | DRAW_BILLBOARD;
            part->scale.x = part->scale.y = part->scale.z = 4.0f;
        }
    }
}

/* Drops a sprite at the projectile's position every second frame and plays its four models at four
   frames each. It stops dropping them when the projectile lands or changes step, and ends when the
   last one has played. */
void fx_tick_projectile_glitter_row(GameObject *obj)
{
    GameObject *owner;
    Work *work;
    ObjPart *part;
    signed char i;

    if (game_should_end_effects(obj)) {
        obj_destroy(obj);
        return;
    }
    work = (Work *)((char *)obj + 0x308);
    owner = (GameObject *)obj->owner;
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 2;
        memset(work, 0, 20);
    case 1:
        if (--obj->timer == 0 && !work->stop) {
            obj->timer = 1;
            part = obj->part[work->next];
            if (!part->active) {
                obj->timer = 2;
                part->active = 1;
                part->pos = owner->pos;
                work->frame[work->next] = 0;
                work->wait[work->next] = 4;
                obj_part_change_model(part, g_res_kyoutsuu, work->frame[work->next] + 92);
                work->next = (work->next + 1) & 7;
                work->count++;
            }
        }
        for (i = 0; i < 8; i++) {
            part = obj->part[i];
            if (part->active) {
                if (--work->wait[i] == 0) {
                    work->wait[i] = 4;
                    if (++work->frame[i] > 3) {
                        part->active = 0;
                        work->count--;
                    } else {
                        obj_part_change_model(part, g_res_kyoutsuu, work->frame[i] + 92);
                    }
                }
            }
        }
        if (owner->ground_contact > 0.0f && !work->stop) {
            work->stop = 1;
        }
        if (owner->step && !work->stop) {
            work->stop = 1;
        }
        /* never runs: steers SHC's register and scheduling choices (README.md) */
        if (0U) {
            owner = (GameObject *)obj->owner;
        }
        if (!work->count && work->stop) {
            obj->state = 2;
        }
        break;
    case 2:
    case 3:
        obj_destroy(obj);
        break;
    }
}
