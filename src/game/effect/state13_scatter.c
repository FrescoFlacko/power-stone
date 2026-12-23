/* @unit 0c04a4c4-0c04a8ec -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_g_res_kyoutsuu
#include "game/globals.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
typedef struct {
    signed char timer[8];
    signed char frame[8];
    signed char idx; /* 0x10 */
    signed char count;
    signed char done;
} Work;
extern char g_res_kyoutsuu[];
extern void *memset(void *, int, unsigned int);
extern float math_rand_float(void);
extern void obj_part_change_model(ObjPart *part, void *res, char id);
extern void fx_tick_state13_scatter(GameObject *o);

#define RAND(n) ((unsigned int)(math_rand_float() * 255.0f) % (n))

void fx_spawn_state13_scatter(signed char id)
{
    GameObject *o;
    signed char i;
    ObjPart *p;

    if ((o = obj_create(5, 1, 8, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = id;
        o->flags = 15;
        o->prio = 1;
        o->update = fx_tick_state13_scatter;
        o->attach_mtx = 0;
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        obj_part_set_model(o->part[7], g_res_kyoutsuu, 98);
        o->part[7]->active = 1;
        o->part[7]->flags = 5;
        for (i = 0; i < 7; i++) {
            p = o->part[i];
            p->active = 0;
            p->flags = 33;
        }
    }
}

void fx_tick_state13_scatter(GameObject *o)
{
    Work *w;
    ObjPart *p;
    int i;

    w = (Work *)((signed char *)&o->rec);
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 8;
        memset(w, 0, 20);
    case 1:
        p = o->part[7];
        thunk_math_mat_get_translate(&PLAYER(o->slot)->body[PLAYER(o->slot)->power_form][4],
                                     &p->pos);
        p->pos.y += 40.0f;
        p->rot.y = (unsigned short)(p->rot.y + 0xFC00);
        if (--o->timer == 0) {
            o->timer = 1;
            p = o->part[w->idx];
            if (!p->active && !w->done) {
                o->timer = 8;
                p->active = 1;
                w->frame[w->idx] = 0;
                w->timer[w->idx] = 4;
                obj_part_change_model(p, g_res_kyoutsuu, w->frame[w->idx] + 101);
                thunk_math_mat_get_translate(&PLAYER(o->slot)->body[PLAYER(o->slot)->power_form][4],
                                             &p->pos);
                p->pos.x += (float)RAND(60) - 30.0f;
                p->pos.y += (float)RAND(40) + 30.0f;
                p->pos.z += (float)RAND(60) - 30.0f;
                w->idx = (w->idx + 1) % 6;
                w->count++;
            }
        }
        for (i = 0; i < 7; i++) {
            if (0U) {
                w->frame[i]++;
                w->frame[i]++;
            }
            p = o->part[i];
            if (p->active) {
                if (!--w->timer[i]) {
                    w->timer[i] = 4;
                    if (++w->frame[i] > 3) {
                        p->active = 0;
                        w->count--;
                    } else {
                        obj_part_change_model(p, g_res_kyoutsuu, w->frame[i] + 101);
                    }
                }
            }
        }
        if (PLAYER(o->slot)->state_id != 13 && !w->done) {
            w->done = 1;
            o->part[7]->active = 0;
        }
        if (w->done && !w->count) {
            o->state = 2;
        }
        break;
    case 2:
    case 3:
        obj_destroy(o);
        break;
    }
}
