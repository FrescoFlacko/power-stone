/* @unit 0c045968-0c045f9c -extra=a=400 */

#include "game/globals.h"

typedef struct {
    float scroll;
    signed char slot;
    signed char timer;
} Work;

extern int g_screen_fade_rgb[3];
extern int g_res_capcom_logo;
extern void math_vec3_add(Vec3 *d, Vec3 *a, Vec3 *b);
extern float math_sin_angle16(int a);
extern float math_cos_angle16(int a);
extern void obj_part_change_model(ObjPart *p, void *res, int id);
extern void obj_destroy(GameObject *o);
extern void mdl_vtx_iter_begin(void *, void *);
extern int mdl_vtx_iter_next(void);
extern void mdl_vtx_get_uv(float *, float *);
extern void mdl_vtx_set_uv(float *, float *);

void fx_scroll_model_uv_capcom_logo_burst(GameObject *o)
{
    ObjPart **pp;
    Work *w = &(*(Work *)&o->rec);
    float u, v;

    mdl_vtx_iter_begin(((void *)pp[5]->model), ((void *)(pp = o->part)[0]->model));
    w->scroll -= 0.0666666552f;
    while (mdl_vtx_iter_next() == 0) {
        mdl_vtx_get_uv(&u, &v);
        u += w->scroll;
        mdl_vtx_set_uv(&u, &v);
    }
}

void fx_emit_trail_part_capcom_logo_burst(GameObject *o)
{
    Work *w = &(*(Work *)&o->rec);
    ObjPart *p;
    ObjPart *q;

    if (--w->timer == 0) {
        p = o->part[w->slot + 6];
        if (p->active) {
            w->timer = 1;
        } else {
            w->timer = 2;
            w->slot = (w->slot + 1) % 2;
            q = o->part[3];
            p->active = 1;
            p->pos = q->pos;
            p->rot = q->rot;
            p->flags |= 0x400;
            p->color.a = 1.0f;
        }
    }
}

void fx_fade_trail_parts_capcom_logo_burst(GameObject *o)
{
    ObjPart *p;
    int i;

    for (i = 6; i < 8; i++) {
        p = o->part[i];
        if (p->active) {
            if ((p->color.a -= 0.099999994f) <= 0.0f) {
                p->active = 0;
            }
        }
    }
}

void fx_tick_capcom_logo_burst(GameObject *o)
{
    ObjPart *p;
    float d;
    int *q;

    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 20;
        p = o->part[0];
        p->active = 1;
        p->flags |= 0xC00;
        p->vel.x = -19.5f;
        p->vel.z = 19.5499992f;
        p->vel.y = 0.0f;
        p->color.a = 1.0f;
        break;
    case 1:
        p = o->part[0];
        math_vec3_add(&p->pos, &p->pos, &p->vel);
        if (--o->timer == 0) {
            o->state++;
            o->timer = 10;
            p->rvel.y = -1638;
        }
        fx_scroll_model_uv_capcom_logo_burst(o);
        break;
    case 2:
        p = o->part[0];
        p->rot.y += p->rvel.y;
        p->pos.x += math_sin_angle16(p->rot.y - 0x4000) * 10.0f;
        p->pos.z += math_cos_angle16(p->rot.y - 0x4000) * 10.0f;
        if (p->pos.z >= 500.0f)
            p->pos.z = 500.0f;
        if (--o->timer == 0) {
            o->state++;
            o->timer = 30;
            p->vel.x = -(p->pos.x / 30.0f);
            p->vel.z = -(p->pos.z / 30.0f);
            p->vel.y = 0.0f;
            p->rvel.y = -1911;
        }
        fx_scroll_model_uv_capcom_logo_burst(o);
        break;
    case 3:
        p = o->part[0];
        math_vec3_add(&p->pos, &p->pos, &p->vel);
        p->rot.y += p->rvel.y;
        if (--o->timer == 0) {
            o->state++;
            o->timer = 20;
            p->pos = k_capcom_logo_burst_pos_zero;
            p->pos.z = 0.0f;
            p->rot = k_capcom_logo_burst_tick_rot;
            o->part[2]->active = 1;
            o->part[2]->flags |= 0x400;
            o->part[2]->color.a = 0.0f;
        }
        fx_scroll_model_uv_capcom_logo_burst(o);
        break;
    case 4:
        o->part[0]->color.a -= 0.049999997f;
        o->part[2]->color.a += 0.049999997f;
        if (--o->timer == 0) {
            o->state++;
            o->part[0]->active = 0;
            o->part[2]->color.a = 1.0f;
            o->part[3]->active = 1;
            o->part[3]->vel.y = -20.0f;
            o->timer = 10;
        }
        break;
    case 5:
        p = o->part[3];
        p->pos.y += p->vel.y;
        if (--o->timer == 0) {
            o->state++;
            p->pos.y = 0.0f;
            o->timer = 0;
        }
        break;
    case 6:
        d = k_capcom_burst_shake[o->timer];
        o->part[2]->pos.y -= d;
        o->part[3]->pos.y += d * 2.0f;
        o->timer++;
        if (!d) {
            o->state++;
            o->part[2]->pos.y = 0.0f;
            o->part[3]->pos.y = 0.0f;
            o->part[3]->vel.z = -49.8999977f;
            o->timer = 10;
        }
        break;
    case 7:
        if (--o->timer == 0) {
            o->state++;
            o->timer = 10;
        }
        break;
    case 8:
        p = o->part[3];
        p->pos.z += p->vel.z;
        fx_emit_trail_part_capcom_logo_burst(o);
        fx_fade_trail_parts_capcom_logo_burst(o);
        if (--o->timer == 0) {
            o->state++;
            p->pos.z = 0.099999994f;
            o->part[1]->active = 1;
            o->part[1]->scale.z = 1.0f;
            o->part[1]->vel.z = -0.0166666657f;
            o->part[1]->flags |= 0x410;
            o->part[1]->color.a = 0.0f;
            o->part[1]->pos.z = 41.0f;
            o->part[4]->active = 1;
            o->part[4]->flags |= 0x400;
            o->part[4]->color.a = 1.0f;
            o->count_a = 40;
            o->part[3]->active = 0;
        }
        break;
    case 9:
        fx_fade_trail_parts_capcom_logo_burst(o);
        q = g_screen_fade_rgb;
        if (q[0] != -1) {
            q[0] += 0x11111111;
            g_screen_fade_rgb[1] += 0x11111111;
            g_screen_fade_rgb[2] += 0x11111111;
            if (g_screen_fade_rgb[0] == -1) {
                o->part[3]->active = 1;
                obj_part_change_model(o->part[3], &g_res_capcom_logo, 6);
                o->part[2]->active = 0;
            }
        }
        if (o->part[1]->color.a != 1.0f) {
            if ((o->part[1]->color.a += 0.0625f) >= 1.0f)
                o->part[1]->color.a = 1.0f;
        }
        if (o->count_a) {
            o->count_a--;
        } else if (o->part[4]->color.a > 0.0f) {
            if ((o->part[4]->color.a -= 0.0625f) <= 0.0f)
                o->part[4]->color.a = 0.0f;
        }
        p = o->part[1];
        if ((p->scale.z += p->vel.z) <= 0.0f) {
            o->state++;
            p->active = 0;
        }
        break;
    case 10:
        break;
    case 11:
        obj_destroy(o);
        break;
    }
}
