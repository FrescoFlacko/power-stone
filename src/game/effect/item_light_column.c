/* @unit 0c04463c-0c044e38 -extra=a=400 -macsave=1 */
#include "game/globals.h"

typedef struct Obj Obj;
struct Obj {
    unsigned char active, visible, f2;
    signed char id;
    signed char kind;
    unsigned char prio;
    short flags;
    signed char phase, f9, fa, fb, fc;
    char p0d[0x10 - 0x0D];
    void (*update)(Obj *);
    char p14[0x1C - 0x14];
    Obj *owner;
    Vec3 pos;
    Rot3 rot;
    Vec3 vel;
    Vec3 acc;
    Vec3 scale;
    float alpha;
    char p60[0x6C - 0x60];
    char f6c[0xEC - 0x6C];
    short fec, fee, ff0, ff2;
    char pf4[0x101 - 0xF4];
    signed char f101, f102, f103, f104, f105, f106, f107, f108;
    char p109[0x118 - 0x109];
    int f118;
    char p11c[0x2D9 - 0x11C];
    signed char f2d9, f2da;
    char p2db[0x2E0 - 0x2DB];
    ObjPart *part[10];
    float y0;
    char p30c[0x314 - 0x30C];
    signed char f314;
};
typedef struct {
    float y0;
    signed char idx, timer;
} Emitter;
extern GameObject *obj_create(int, int, int, int);
extern GameObject *obj_create_beside(int, GameObject *, int, int, int);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void fx_tick_item_ring_column(Obj *o);
extern void fx_tick_item_light_column(Obj *o);
extern float math_rand_float(void);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);
extern void obj_destroy(GameObject *);

void fx_spawn_item_ring_column(Vec3 *pos)
{
    Obj *o;
    signed char i;

    if ((o = (Obj *)obj_create(6, 1, 10, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->id = 2;
        o->flags = 15;
        o->prio = 1;
        o->update = fx_tick_item_ring_column;
        o->f118 = 0;
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->pos = *pos;
        o->y0 = pos->y;
        o->pos.y += 500.0f;
        o->alpha = 1.0f;
        for (i = 0; i < 10; i++) {
            o->part[i]->active = 0;
        }
    }
}

void fx_spawn_item_light_column(Obj *owner)
{
    Obj *o;
    ObjPart *p;
    signed char i;

    if ((o = (Obj *)obj_create_beside(6, (GameObject *)owner, 1, 10, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->id = 2;
        o->flags = 33;
        o->prio = 1;
        o->update = fx_tick_item_light_column;
        o->f118 = 0;
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->pos = owner->pos;
        o->owner = owner;
        for (i = 0; i < 10; i++) {
            p = o->part[i];
            obj_part_set_model(p, g_res_kyoutsuu, 109);
            p->active = 0;
            p->flags = 4625;
            p->color.r = 1.0f;
            p->color.g = 1.0f;
            p->color.b = 1.0f;
            p->size = 2.0f;
        }
    }
}

void fx_move_rings_item_ring_column(Obj *o, Emitter *e)
{
    int i;
    ObjPart *p;

    for (i = 0; i < 4; i++) {
        p = o->part[i + 6];
        if (p->active) {
            p->scale.x += p->vel.x;
            p->scale.y += p->vel.x;
            p->scale.z += p->vel.x;
            if (p->scale.x >= 1.0f) {
                p->color.r = p->vel.y / 8.0f;
                p->color.g = p->vel.y / 8.0f;
                p->color.b = p->vel.y / 8.0f;
                if (--p->vel.y == 0.0f)
                    p->active = 0;
            }
            if (p->color.r > o->alpha) {
                p->color.r = o->alpha;
                p->color.g = o->alpha;
                p->color.b = o->alpha;
            }
        }
    }
}

void fx_emit_ring_item_ring_column(Obj *o, Emitter *e)
{
    ObjPart *p;

    if (!--e->timer) {
        p = o->part[e->idx + 6];
        if (!p->active) {
            e->timer = 15;
            obj_part_set_model(p, g_res_kyoutsuu, 108);
            p->active = 1;
            p->scale.x = p->scale.y = p->scale.z = 0.0f;
            p->flags = 4625;
            p->color.r = 1.0f;
            p->color.g = 1.0f;
            p->color.b = 1.0f;
            p->vel.x = 0.049999997f;
            p->vel.y = 8.0f;
            p->size = 2.0f;
            e->idx = (e->idx + 1) % 4;
        } else {
            e->timer = 1;
        }
    }
}

void fx_restart_ring_emitter_item_ring_column(Obj *o)
{
    Emitter *e = (Emitter *)&o->y0;

    e->idx = 0;
    e->timer = 1;
    fx_emit_ring_item_ring_column(o, e);
}

void fx_tick_item_ring_column_sequence(Obj *o)
{
    ObjPart *q;
    ObjPart *p;
    Emitter *e = (Emitter *)&o->y0;

    switch (o->f9) {
    case 0:
        q = o->part[9];
        switch (o->fa) {
        case 0:
            o->fa++;
            o->vel.y = -30.0f;
            o->acc.y = -1.0f;
            obj_part_set_model(q, g_res_kyoutsuu, 107);
            q->active = 1;
            q->flags = 17;
        case 1:
            o->pos.y += o->vel.y;
            o->vel.y += o->acc.y;
            if (o->pos.y <= e->y0) {
                o->fa++;
                o->pos.y = e->y0;
            }
            break;
        case 2:
            q->scale.y -= 0.099999994f;
            if (q->scale.y <= 0.0f) {
                o->f9++;
                o->fa = 0;
                o->fec = 60;
                fx_spawn_item_light_column(o);
                q->active = 0;
                fx_restart_ring_emitter_item_ring_column(o);
            }
            break;
        }
        break;
    case 1:
        fx_emit_ring_item_ring_column(o, e);
        fx_move_rings_item_ring_column(o, e);
        if (--o->fec == 0) {
            o->f9++;
            o->fa = 0;
            p = o->part[0];
            obj_part_set_model(p, g_res_kyoutsuu, 110);
            p->active = 1;
            p->scale.y = 1.0f;
            p->scale.z = 0.19999999f;
            p->scale.x = 0.19999999f;
            p->flags = 4625;
            p->color.r = o->alpha;
            p->color.g = o->alpha;
            p->color.b = o->alpha;
            p->vel.y = 20.0f;
            p->size = 6.0f;
        }
        break;
    case 2:
        fx_emit_ring_item_ring_column(o, e);
        fx_move_rings_item_ring_column(o, e);
        p = o->part[0];
        p->scale.x += 0.19999999f;
        p->scale.z += 0.19999999f;
        if (p->scale.x >= 4.0f)
            o->f9++;
        break;
    case 3:
        fx_emit_ring_item_ring_column(o, e);
        fx_move_rings_item_ring_column(o, e);
        p = o->part[0];
        p->scale.x += 0.099999994f;
        p->scale.z += 0.099999994f;
        p->color.r = o->alpha;
        p->color.g = o->alpha;
        p->color.b = o->alpha;
        if ((o->alpha -= 0.049999997f) <= 0.0f)
            o->phase = 2;
        break;
    }
}

void fx_tick_item_ring_column(Obj *o)
{
    switch (o->phase) {
    case 0:
        o->phase++;
    case 1:
        fx_tick_item_ring_column_sequence(o);
        break;
    case 2:
        o->phase++;
        break;
    case 3:
        obj_destroy((GameObject *)o);
        break;
    }
}

void fx_tick_item_light_column(Obj *o)
{
    ObjPart *p;
    int i;
    float v;

    switch (o->phase) {
    case 0:
        o->phase++;
        o->fec = 1;
        o->fee = 0;
    case 1:
        if (--o->fec == 0) {
            o->fec = 1;
            p = o->part[o->fee];
            if (!p->active) {
                p->active = 1;
                p->color.a = 1.0f;
                p->pos = k_item_light_column_pos;
                p->rot.y = ((unsigned int)(math_rand_float() * 255.0f) % 32) << 11;
                v = ((unsigned int)(math_rand_float() * 255.0f) % 16 + 5) / 10.0f;
                p->scale.x = p->scale.y = p->scale.z = v;
                p->vel.y = (unsigned int)(math_rand_float() * 255.0f) % 10 + 14.0f;
                p->rvel.y = -1;
                v = (unsigned int)(math_rand_float() * 255.0f) % 6 + 2;
                p->vel.x = math_cos_angle16(0x14000 - p->rot.y) * v;
                p->vel.z = math_sin_angle16(0x14000 - p->rot.y) * v;
                o->fec = 6;
                o->fee = (o->fee + 1) % 10;
            }
        }
        for (i = 0; i < 10; i++) {
            p = o->part[i];
            if (p->active) {
                p->pos.x += p->vel.x;
                p->pos.z += p->vel.z;
                p->pos.y += p->vel.y;
                p->vel.y += p->rvel.y;
                p->color.r = o->owner->alpha;
                p->color.g = o->owner->alpha;
                p->color.b = o->owner->alpha;
                if (p->pos.y < 0.0f)
                    p->active = 0;
            }
        }
        if (o->owner->phase >= 2)
            o->phase++;
        break;
    case 2:
        o->phase++;
    case 3:
        obj_destroy((GameObject *)o);
        break;
    }
}
