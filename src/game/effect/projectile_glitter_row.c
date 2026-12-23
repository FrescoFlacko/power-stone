/* @unit 0c0498c4-0c049b7c -extra=a=400 */
#include "game/globals.h"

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

void fx_spawn_projectile_glitter_row(GameObject *owner)
{
    register GameObject *o;
    register ObjPart *p;
    signed char i;
    Vec3 v;

    if ((o = obj_create(6, 1, 8, 0))) {
        o->active = 1;
        o->visible = 1;
        o->slot = 2;
        o->flags = 15;
        o->prio = 32;
        o->update = fx_tick_projectile_glitter_row;
        o->attach_mtx = 0;
        o->rot.z = 0;
        o->rot.y = 0;
        o->rot.x = 0;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->owner = owner;
        for (i = 0; i < 8; i++) {
            obj_part_set_model(o->part[i], g_res_kyoutsuu, 92);
            p = o->part[i];
            p->active = 0;
            p->flags = 49;
            p->scale.x = p->scale.y = p->scale.z = 4.0f;
        }
    }
}

void fx_tick_projectile_glitter_row(GameObject *o)
{
    GameObject *q;
    Work *w;
    ObjPart *p;
    signed char i;

    if (game_should_end_effects(o)) {
        obj_destroy(o);
        return;
    }
    w = (Work *)((char *)o + 0x308);
    q = (GameObject *)o->owner;
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 2;
        memset(w, 0, 20);
    case 1:
        if (--o->timer == 0 && !w->stop) {
            o->timer = 1;
            p = o->part[w->next];
            if (!p->active) {
                o->timer = 2;
                p->active = 1;
                p->pos = q->pos;
                w->frame[w->next] = 0;
                w->wait[w->next] = 4;
                obj_part_change_model(p, g_res_kyoutsuu, w->frame[w->next] + 92);
                w->next = (w->next + 1) & 7;
                w->count++;
            }
        }
        for (i = 0; i < 8; i++) {
            p = o->part[i];
            if (p->active) {
                if (--w->wait[i] == 0) {
                    w->wait[i] = 4;
                    if (++w->frame[i] > 3) {
                        p->active = 0;
                        w->count--;
                    } else {
                        obj_part_change_model(p, g_res_kyoutsuu, w->frame[i] + 92);
                    }
                }
            }
        }
        if (q->ground_contact > 0.0f && !w->stop) {
            w->stop = 1;
        }
        if (q->step && !w->stop) {
            w->stop = 1;
        }
        if (0U) {
            q = (GameObject *)o->owner;
        }
        if (!w->count && w->stop) {
            o->state = 2;
        }
        break;
    case 2:
    case 3:
        obj_destroy(o);
        break;
    }
}
