/* @unit 0c03dfd0-0c03e354 -macsave=1 -extra=a=400 */

#define OWN_g_players
#include "game/globals.h"

typedef struct {
    short timer;
} PartWork;

extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern void math_vec3_add(Vec3 *out, Vec3 *a, Vec3 *b);
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern float math_rand_float(void);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);
extern char g_players[];

#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))

void fx_tick_valgas_debris(GameObject *o);

void fx_spawn_valgas_debris(GameObject *owner, short timer)
{
    GameObject *o;
    ObjPart *p;
    int i;

    if ((o = obj_create(6, 1, 10, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->flags = 33;
        o->prio = 25;
        o->update = fx_tick_valgas_debris;
        o->pos = owner->pos;
        o->scale = k_valgas_debris_scale;
        o->rot = k_valgas_debris_rot;
        o->attach_mtx = 0;
        o->owner = owner;
        o->timer = timer;
        o->count_a = 1;
        o->count_b = 0;
        for (i = 0; i < 10; i++) {
            p = o->part[i];
            p->active = 0;
            obj_part_set_model(p, ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * 24),
                               24);
            p->flags = 63;
        }
    }
}

signed char fx_shrink_parts_valgas_debris(GameObject *o)
{
    int i;
    int count = 0;
    ObjPart *p;
    PartWork *w;

    for (i = 0; i < o->nparts; i++) {
        p = o->part[i];
        if (p->active) {
            w = (PartWork *)((char *)&p->rvel);
            if (--w->timer == 0) {
                p->active = 0;
                continue;
            }
            count++;
            math_vec3_add(&p->pos, &p->pos, &p->vel);
            p->scale.x -= 0.08333332837f;
            p->scale.y -= 0.08333332837f;
        }
    }
    return count;
}

void fx_tick_valgas_debris(GameObject *o)
{
    ObjPart *p;
    PartWork *w;
    int ang;

    p = o->part[0];
    p->scale.z += 0.5f;
    if (((Fighter *)o->owner)->state_id != 11) {
        o->state = 2;
    }
    thunk_math_mat_get_translate(&PLAYER(o->slot)->body[PLAYER(o->slot)->power_form][0], &o->pos);
    switch (o->state) {
    case 0:
        if (--o->count_a == 0) {
            p = o->part[o->count_b];
            if (p->active) {
                o->count_a = 1;
            } else {
                o->count_a = 1;
                o->count_b = (o->count_b + 1) % 10;
                p->active = 1;
                p->scale = k_valgas_debris_scale;
                p->pos.z = 100.0f;
                ang = (int)((float)(((unsigned int)(math_rand_float() * 255.0f) % 32) * 2048U) *
                            65536.0f / 360.0f);
                p->pos.x = math_cos_angle16(ang) * 100.0f;
                p->pos.y = math_sin_angle16(ang) * 100.0f;
                w = (PartWork *)((char *)&p->rvel);
                w->timer = 10;
                p->vel.x = -(p->pos.x / 10.0f);
                p->vel.y = -(p->pos.y / 10.0f);
                p->vel.z = -(p->pos.z / 10.0f);
            }
        }
        fx_shrink_parts_valgas_debris(o);
        if (--o->timer == 0) {
            o->state++;
        }
        break;
    case 1:
        if (!fx_shrink_parts_valgas_debris(o)) {
            o->state++;
        }
        break;
    case 2:
        obj_destroy(o);
        break;
    }
}
