/* @unit 0c042728-0c043384 -macsave=1 -extra=a=400 */
/* Burst effects: spawn helpers for trails, sparks and rings, the shared burst slot and its update. */

#define OWN_g_frame_counter
#define OWN_g_players
#define OWN_g_res_kyoutsuu
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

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
    Vec3 start_pos;
    GameObject *effect;
    FxFloats *work;

    start_pos = *pos;
    if ((effect = fx_spawn_burst_slot(2, 1, 1, &start_pos, 0,
                                      &k_burst_ring_accel[g_frame_counter & 3])) != 0) {
        effect->part[0]->color.a = 1.0f;
        effect->part[0]->color.r = k_fx_spawn_table_burst_color[color].x;
        effect->part[0]->color.g = k_fx_spawn_table_burst_color[color].y;
        effect->part[0]->color.b = k_fx_spawn_table_burst_color[color].z;
        work = &(*(FxFloats *)&effect->rec);
        work->size = size;
    }
}

void fx_spawn_periodic_trail(Vec3 *pos, int unused, register unsigned short time, char slot)
{
    Vec3 start_pos;
    GameObject *effect;

    if (time % k_burst_trail_interval_by_char[g_players[slot].chara] == 0) {
        start_pos = *pos;
        math_vec3_add(&start_pos, &start_pos,
                      &k_fx_spawn_periodic_trail_offset[g_tick_counter >> 1 & 7]);
        if ((effect = fx_spawn_burst_slot(2, 1, 1, &start_pos, &k_burst_trail_zero_vel,
                                          &k_burst_trail_accel[g_tick_counter & 3])) != 0) {
            if (!time) {
                (*(FxFloats *)&effect->rec).size = 3.0f;
            } else {
                if (((*(FxFloats *)&effect->rec).size = time / 2.0f) > 2.0f)
                    (*(FxFloats *)&effect->rec).size = 2.0f;
            }
            effect->part[0]->color.a = 1.0f;
            effect->part[0]->color.r = 1.0f;
            effect->part[0]->color.g = 1.0f;
            effect->part[0]->color.b = 1.0f;
        }
    }
}

void fx_spawn_effect_at_point(char owner, Vec3 *pos)
{
    Vec3 start_pos;
    GameObject *effect;
    FxFloats *work;

    start_pos = *pos;
    math_vec3_add(&start_pos, &start_pos,
                  &k_fx_spawn_effect_at_point_offset[g_tick_counter >> 1 & 7]);
    if ((effect = fx_spawn_burst_slot(owner, 1, 1, &start_pos, 0,
                                      &k_burst_point_accel[g_tick_counter & 3])) != 0) {
        work = &(*(FxFloats *)&effect->rec);
        effect->part[0]->color.a = 1.0f;
        effect->part[0]->color.r = 1.0f;
        effect->part[0]->color.g = 1.0f;
        effect->part[0]->color.b = 1.0f;
        work->size = 1.0f;
    }
}

/* Spawns one dark translucent smoke puff */
void fx_spawn_dark_smoke_puff(char owner, Vec3 *pos)
{
    GameObject *effect;
    FxFloats *work;

    if ((effect = fx_spawn_burst_slot(owner, 1, 1, pos, 0,
                                      &k_burst_smoke_accel[g_tick_counter & 3])) != 0) {
        work = &(*(FxFloats *)&effect->rec);
        effect->part[0]->color.a = 0.5f;
        effect->part[0]->color.r = 0.19999999f;
        effect->part[0]->color.g = 0.19999999f;
        effect->part[0]->color.b = 0.19999999f;
        work->size = (unsigned int)(math_rand_float() * RAND_SPAN) % 11 / 10.0f + 2.0f;
    }
}

void fx_spawn_eight_point_effect(char slot, Vec3 *pos)
{
    Vec3 points[8];
    signed char i;
    signed char off;
    signed char base;
    GameObject *effect;
    FxFloats *work;

    off = (g_tick_counter & 2) << 1;
    if (g_players[slot].chara == CHARA_GUNROCK || g_players[slot].chara == CHARA_GARUDA ||
        g_players[slot].chara == CHARA_KRAKEN || g_players[slot].chara == CHARA_VALGAS)
        base = 12;
    else
        base = 0;
    for (i = 0; i < 8; i++) {
        points[i] = *pos;
        math_vec3_add(&points[i], &points[i],
                      &k_fx_spawn_eight_point_effect_offset[(off + i) + base]);
    }
    if ((effect = fx_spawn_burst_slot(slot, 8, 2, points, &k_burst_ring_vel[off],
                                      &k_burst_ring_accel[g_tick_counter & 7])) != 0) {
        work = &(*(FxFloats *)&effect->rec);
        if (g_players[slot].chara == CHARA_GUNROCK || g_players[slot].chara == CHARA_GARUDA ||
            g_players[slot].chara == CHARA_KRAKEN || g_players[slot].chara == CHARA_VALGAS)
            work->grow = 1.1999999f;
        else
            work->grow = 1.0f;
        effect->timer = g_players[slot].surface_type;
    }
}

void fx_spawn_double_ring(char slot, Vec3 *pos)
{
    Vec3 points[8];
    int ang = g_players[slot].rot.y + ANGLE_90;
    float radius = k_burst_ring_radius_by_char[g_players[slot].chara];
    float *ring = (float *)k_burst_ring_dirs;
    Vec3 *acc = k_burst_ring_accel;
    int rings_left;
    int i;
    GameObject *effect;
    FxFloats *work;

    for (rings_left = 2; rings_left > 0; rings_left--) {
        for (i = 0; i < 8; i++) {
            points[i] = *pos;
            points[i].x += math_sin_angle16(ang) * (ring[1] * radius * 5.0f / 8.0f) -
                           math_cos_angle16(ang) * ring[0] * radius;
            points[i].z += math_cos_angle16(ang) * (ring[1] * radius * 5.0f / 8.0f) +
                           math_sin_angle16(ang) * ring[0] * radius;
            points[i].y += 16.0f;
            ring += 2;
        }
        if ((effect = fx_spawn_burst_slot(slot, 8, 2, points, k_burst_ring_vel, acc)) != 0) {
            work = &(*(FxFloats *)&effect->rec);
            if (g_players[slot].chara == CHARA_GUNROCK || g_players[slot].chara == CHARA_GARUDA ||
                g_players[slot].chara == CHARA_KRAKEN || g_players[slot].chara == CHARA_VALGAS)
                work->grow = 1.1999999f;
            else
                work->grow = 1.0f;
            effect->timer = g_players[slot].surface_type;
        }
    }
}

void fx_spawn_spark_rings(char slot, Vec3 *pos, float lift, float radius)
{
    Vec3 points[8];
    int ang = g_players[slot].rot.y + ANGLE_90;
    float *ring = (float *)k_burst_ring_dirs;
    float rise = lift * 16.0f;
    Vec3 *acc = k_burst_ring_accel;
    int rings_left;
    int i;
    GameObject *effect;
    FxFloats *work;

    for (rings_left = 2; rings_left > 0; rings_left--) {
        for (i = 0; i < 8; i++) {
            points[i] = *pos;
            points[i].x +=
                math_sin_angle16(ang) * ring[1] * radius - math_cos_angle16(ang) * ring[0] * radius;
            points[i].z +=
                math_cos_angle16(ang) * ring[1] * radius + math_sin_angle16(ang) * ring[0] * radius;
            points[i].y += rise;
            ring += 2;
        }
        if ((effect = fx_spawn_burst_slot(slot, 8, 0, points, k_burst_ring_vel, acc)) != 0) {
            work = &(*(FxFloats *)&effect->rec);
            work->grow = lift;
        }
    }
}

void fx_spawn_with_params(Vec3 *pos, float red, float green, float blue, float size)
{
    Vec3 start_pos;
    GameObject *effect;
    FxFloats *work;

    start_pos = *pos;
    if ((effect = fx_spawn_burst_slot(0, 1, 1, &start_pos, 0,
                                      &k_burst_ring_accel[g_frame_counter & 3])) != 0) {
        effect->part[0]->color.a = 1.0f;
        effect->part[0]->color.r = red;
        effect->part[0]->color.g = green;
        effect->part[0]->color.b = blue;
        work = &(*(FxFloats *)&effect->rec);
        work->size = size;
    }
}

GameObject *fx_spawn_burst_slot(char owner, char count, char kind, Vec3 *pos, Vec3 *vel, Vec3 *acc)
{
    GameObject *effect;
    signed char i;

    if ((effect = obj_create(OBJ_CLASS_FX, 1, count, 0)) != 0) {
        effect->active = 1;
        effect->slot = owner;
        effect->kind = kind;
        effect->flags = DRAW_POS_ROT;
        effect->prio = LIGHTS_DEFAULT;
        effect->update = fx_tick_burst_slot;
        effect->rot.x = effect->rot.y = effect->rot.z = 0;
        effect->scale.x = effect->scale.y = effect->scale.z = 1.0f;
        effect->attach_mtx = 0;
        for (i = 0; i < count; i++) {
            obj_part_set_model(effect->part[i], &g_res_kyoutsuu, 33);
            effect->part[i]->active = 0;
            effect->part[i]->flags =
                DRAW_ROT_Z | DRAW_SCALE | DRAW_BILLBOARD | DRAW_TINT | DRAW_ALPHA;
            if (pos)
                effect->part[i]->pos = pos[i];
            else
                effect->part[i]->pos = k_burst_trail_zero_vel;
            if (vel)
                effect->part[i]->vel = vel[i];
            else
                effect->part[i]->vel = k_burst_trail_zero_vel;
            if (acc)
                (*(Vec3 *)&effect->part[i]->rvel) = acc[i];
            else
                (*(Vec3 *)&effect->part[i]->rvel) = k_burst_trail_zero_vel;
            effect->part[i]->rot.z = (unsigned int)(math_rand_float() * RAND_SPAN) % 16 << 12;
        }
    }
    return effect;
}

/* Burst slot variant 0: moving smoke flipbook parts */
void fx_tick_burst_smoke(GameObject *effect)
{
    FxAnim *anim = (FxAnim *)&(*(FxFloats *)&effect->rec);
    ObjPart *part;
    int i;
    int live;

    switch (effect->state) {
    case 0:
        effect->state++;
        effect->visible = 1;
        for (i = 0; i < effect->nparts; i++) {
            anim->frame[i] = 1;
            anim->time[i] = 1;
            effect->part[i]->active = 1;
            effect->part[i]->color.a = 1.0f;
            effect->part[i]->color.r = 0.9f;
            effect->part[i]->color.g = 0.83f;
            effect->part[i]->color.b = 0.63f;
        }
        break;
    case 1:
        live = 0;
        for (i = 0; i < effect->nparts; i++) {
            part = effect->part[i];
            if (((signed char)part->active)) {
                live++;
                math_vec3_add(&part->vel, &part->vel, (Vec3 *)&part->rvel);
                math_vec3_add(&part->pos, &part->pos, &part->vel);
                if (--anim->time[i] == 0) {
                    anim->time[i] = 3;
                    obj_part_change_model(part, &g_res_kyoutsuu, anim->frame[i] + 33);
                    if (++anim->frame[i] >= 16)
                        part->active = 0;
                }
                if (anim->frame[i] >= 8)
                    part->color.a = ((15.0f - anim->frame[i]) * 3.0f + anim->time[i]) / 24.0f;
                part->scale.x = part->scale.y = part->scale.z =
                    (anim->grow + (anim->frame[i] * 3.0f - anim->time[i] + 3.0f) / 48.0f) *
                    0.79999995f;
            }
        }
        if (live == 0)
            effect->state++;
        break;
    case 2:
        effect->state++;
    case 3:
        obj_destroy(effect);
        break;
    }
}
