/* @unit 0c042728-0c043384 -macsave=1 -extra=a=400 */
/* Burst effects: spawn helpers for trails, sparks and rings, the shared burst slot and its update. */

#define OWN_g_frame_counter
#define OWN_g_players
#define OWN_g_res_kyoutsuu
#include "game/globals.h"

typedef struct {
    float f0;
    float size; /* 04 */
    float f8;
    float fc;
    float grow; /* 10 */
} FxFloats;

typedef struct {
    signed char frame[8];
    signed char time[8];
    float grow; /* 10 */
} FxAnim;

typedef struct {
    float side, ahead;
} Ring;

extern Fighter g_players[2];
extern int g_frame_counter;
extern ResModel g_res_kyoutsuu;
extern Ring k_burst_ring_dirs[16];

extern GameObject *obj_create(int cls, int kind, int parts, int size);
extern void obj_destroy(GameObject *);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void obj_part_change_model(ObjPart *, void *, int);
extern void fx_tick_burst_slot(GameObject *);
extern void math_vec3_add(Vec3 *out, Vec3 *a, Vec3 *b);
extern float math_rand_float(void);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);

GameObject *fx_spawn_burst_slot(char owner, char count, char kind, Vec3 *pos, Vec3 *vel, Vec3 *acc);

void fx_spawn_table_burst(Vec3 *pos, char color, float size)
{
    Vec3 p;
    GameObject *fx;
    FxFloats *w;

    p = *pos;
    if ((fx = fx_spawn_burst_slot(2, 1, 1, &p, 0, &k_burst_ring_accel[g_frame_counter & 3])) != 0) {
        fx->part[0]->color.a = 1.0f;
        fx->part[0]->color.r = k_fx_spawn_table_burst_color[color].x;
        fx->part[0]->color.g = k_fx_spawn_table_burst_color[color].y;
        fx->part[0]->color.b = k_fx_spawn_table_burst_color[color].z;
        w = &(*(FxFloats *)&fx->rec);
        w->size = size;
    }
}

void fx_spawn_periodic_trail(Vec3 *pos, int unused, register unsigned short time, char id)
{
    Vec3 p;
    GameObject *fx;

    if (time % k_burst_trail_interval_by_char[g_players[id].chara] == 0) {
        p = *pos;
        math_vec3_add(&p, &p, &k_fx_spawn_periodic_trail_offset[g_tick_counter >> 1 & 7]);
        if ((fx = fx_spawn_burst_slot(2, 1, 1, &p, &k_burst_trail_zero_vel,
                                      &k_burst_trail_accel[g_tick_counter & 3])) != 0) {
            if (!time) {
                (*(FxFloats *)&fx->rec).size = 3.0f;
            } else {
                if (((*(FxFloats *)&fx->rec).size = time / 2.0f) > 2.0f)
                    (*(FxFloats *)&fx->rec).size = 2.0f;
            }
            fx->part[0]->color.a = 1.0f;
            fx->part[0]->color.r = 1.0f;
            fx->part[0]->color.g = 1.0f;
            fx->part[0]->color.b = 1.0f;
        }
    }
}

void fx_spawn_effect_at_point(char owner, Vec3 *pos)
{
    Vec3 p;
    GameObject *fx;
    FxFloats *w;

    p = *pos;
    math_vec3_add(&p, &p, &k_fx_spawn_effect_at_point_offset[g_tick_counter >> 1 & 7]);
    if ((fx = fx_spawn_burst_slot(owner, 1, 1, &p, 0, &k_burst_point_accel[g_tick_counter & 3])) != 0) {
        w = &(*(FxFloats *)&fx->rec);
        fx->part[0]->color.a = 1.0f;
        fx->part[0]->color.r = 1.0f;
        fx->part[0]->color.g = 1.0f;
        fx->part[0]->color.b = 1.0f;
        w->size = 1.0f;
    }
}

void fx_spawn_dark_smoke_puff(char owner, Vec3 *pos)
{
    GameObject *fx;
    FxFloats *w;

    if ((fx = fx_spawn_burst_slot(owner, 1, 1, pos, 0, &k_burst_smoke_accel[g_tick_counter & 3])) != 0) {
        w = &(*(FxFloats *)&fx->rec);
        fx->part[0]->color.a = 0.5f;
        fx->part[0]->color.r = 0.19999999f;
        fx->part[0]->color.g = 0.19999999f;
        fx->part[0]->color.b = 0.19999999f;
        w->size = (unsigned int)(math_rand_float() * 255.0f) % 11 / 10.0f + 2.0f;
    }
}

void fx_spawn_eight_point_effect(char id, Vec3 *pos)
{
    Vec3 p[8];
    signed char i;
    signed char off;
    signed char base;
    GameObject *fx;
    FxFloats *w;

    off = (g_tick_counter & 2) << 1;
    if (g_players[id].chara == 4 || g_players[id].chara == 5 || g_players[id].chara == 8 ||
        g_players[id].chara == 9)
        base = 12;
    else
        base = 0;
    for (i = 0; i < 8; i++) {
        p[i] = *pos;
        math_vec3_add(&p[i], &p[i], &k_fx_spawn_eight_point_effect_offset[(off + i) + base]);
    }
    if ((fx = fx_spawn_burst_slot(id, 8, 2, p, &k_burst_ring_vel[off],
                                  &k_burst_ring_accel[g_tick_counter & 7])) != 0) {
        w = &(*(FxFloats *)&fx->rec);
        if (g_players[id].chara == 4 || g_players[id].chara == 5 || g_players[id].chara == 8 ||
            g_players[id].chara == 9)
            w->grow = 1.1999999f;
        else
            w->grow = 1.0f;
        fx->timer = g_players[id].surface_type;
    }
}

void fx_spawn_double_ring(char id, Vec3 *pos)
{
    Vec3 p[8];
    int ang = g_players[id].rot.y + 0x4000;
    float s = k_burst_ring_radius_by_char[g_players[id].chara];
    float *ring = (float *)k_burst_ring_dirs;
    Vec3 *acc = k_burst_ring_accel;
    int n;
    int i;
    GameObject *fx;
    FxFloats *w;

    for (n = 2; n > 0; n--) {
        for (i = 0; i < 8; i++) {
            p[i] = *pos;
            p[i].x += math_sin_angle16(ang) * (ring[1] * s * 5.0f / 8.0f) -
                      math_cos_angle16(ang) * ring[0] * s;
            p[i].z += math_cos_angle16(ang) * (ring[1] * s * 5.0f / 8.0f) +
                      math_sin_angle16(ang) * ring[0] * s;
            p[i].y += 16.0f;
            ring += 2;
        }
        if ((fx = fx_spawn_burst_slot(id, 8, 2, p, k_burst_ring_vel, acc)) != 0) {
            w = &(*(FxFloats *)&fx->rec);
            if (g_players[id].chara == 4 || g_players[id].chara == 5 || g_players[id].chara == 8 ||
                g_players[id].chara == 9)
                w->grow = 1.1999999f;
            else
                w->grow = 1.0f;
            fx->timer = g_players[id].surface_type;
        }
    }
}

void fx_spawn_spark_rings(char id, Vec3 *pos, float lift, float s)
{
    Vec3 p[8];
    int ang = g_players[id].rot.y + 0x4000;
    float *ring = (float *)k_burst_ring_dirs;
    float up = lift * 16.0f;
    Vec3 *acc = k_burst_ring_accel;
    int n;
    int i;
    GameObject *fx;
    FxFloats *w;

    for (n = 2; n > 0; n--) {
        for (i = 0; i < 8; i++) {
            p[i] = *pos;
            p[i].x += math_sin_angle16(ang) * ring[1] * s - math_cos_angle16(ang) * ring[0] * s;
            p[i].z += math_cos_angle16(ang) * ring[1] * s + math_sin_angle16(ang) * ring[0] * s;
            p[i].y += up;
            ring += 2;
        }
        if ((fx = fx_spawn_burst_slot(id, 8, 0, p, k_burst_ring_vel, acc)) != 0) {
            w = &(*(FxFloats *)&fx->rec);
            w->grow = lift;
        }
    }
}

void fx_spawn_with_params(Vec3 *pos, float r, float g, float b, float size)
{
    Vec3 p;
    GameObject *fx;
    FxFloats *w;

    p = *pos;
    if ((fx = fx_spawn_burst_slot(0, 1, 1, &p, 0, &k_burst_ring_accel[g_frame_counter & 3])) != 0) {
        fx->part[0]->color.a = 1.0f;
        fx->part[0]->color.r = r;
        fx->part[0]->color.g = g;
        fx->part[0]->color.b = b;
        w = &(*(FxFloats *)&fx->rec);
        w->size = size;
    }
}

GameObject *fx_spawn_burst_slot(char owner, char count, char kind, Vec3 *pos, Vec3 *vel, Vec3 *acc)
{
    GameObject *fx;
    signed char i;

    if ((fx = obj_create(5, 1, count, 0)) != 0) {
        fx->active = 1;
        fx->slot = owner;
        fx->kind = kind;
        fx->flags = 15;
        fx->prio = 25;
        fx->update = fx_tick_burst_slot;
        fx->rot.x = fx->rot.y = fx->rot.z = 0;
        fx->scale.x = fx->scale.y = fx->scale.z = 1.0f;
        fx->attach_mtx = 0;
        for (i = 0; i < count; i++) {
            obj_part_set_model(fx->part[i], &g_res_kyoutsuu, 33);
            fx->part[i]->active = 0;
            fx->part[i]->flags = 1592;
            if (pos)
                fx->part[i]->pos = pos[i];
            else
                fx->part[i]->pos = k_burst_trail_zero_vel;
            if (vel)
                fx->part[i]->vel = vel[i];
            else
                fx->part[i]->vel = k_burst_trail_zero_vel;
            if (acc)
                (*(Vec3 *)&fx->part[i]->rvel) = acc[i];
            else
                (*(Vec3 *)&fx->part[i]->rvel) = k_burst_trail_zero_vel;
            fx->part[i]->rot.z = (unsigned int)(math_rand_float() * 255.0f) % 16 << 12;
        }
    }
    return fx;
}

void fx_tick_burst_smoke(GameObject *fx)
{
    FxAnim *w = (FxAnim *)&(*(FxFloats *)&fx->rec);
    ObjPart *p;
    int i;
    int live;

    switch (fx->state) {
    case 0:
        fx->state++;
        fx->visible = 1;
        for (i = 0; i < fx->nparts; i++) {
            w->frame[i] = 1;
            w->time[i] = 1;
            fx->part[i]->active = 1;
            fx->part[i]->color.a = 1.0f;
            fx->part[i]->color.r = 0.9f;
            fx->part[i]->color.g = 0.83f;
            fx->part[i]->color.b = 0.63f;
        }
        break;
    case 1:
        live = 0;
        for (i = 0; i < fx->nparts; i++) {
            p = fx->part[i];
            if (((signed char)p->active)) {
                live++;
                math_vec3_add(&p->vel, &p->vel, (Vec3 *)&p->rvel);
                math_vec3_add(&p->pos, &p->pos, &p->vel);
                if (--w->time[i] == 0) {
                    w->time[i] = 3;
                    obj_part_change_model(p, &g_res_kyoutsuu, w->frame[i] + 33);
                    if (++w->frame[i] >= 16)
                        p->active = 0;
                }
                if (w->frame[i] >= 8)
                    p->color.a = ((15.0f - w->frame[i]) * 3.0f + w->time[i]) / 24.0f;
                p->scale.x = p->scale.y = p->scale.z =
                    (w->grow + (w->frame[i] * 3.0f - w->time[i] + 3.0f) / 48.0f) * 0.79999995f;
            }
        }
        if (live == 0)
            fx->state++;
        break;
    case 2:
        fx->state++;
    case 3:
        obj_destroy(fx);
        break;
    }
}
