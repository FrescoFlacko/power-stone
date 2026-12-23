/* @unit 0c05f6d8-0c05fc50 -extra=a=400 */
/* Stage light slots: keyframed intensity, normalised blending and layer lighting */
#include "game/globals.h"

typedef struct {
    float r, g, b;
} ColorView;
typedef struct {
    unsigned char cmd;
    signed char arg;
    char p2[2];
    float power;
    Vec3 pos;
    Vec3 target;
} LightKey;

extern void math_vec3_sub(Vec3 *, Vec3 *, Vec3 *);
extern void math_vec3_add(Vec3 *, Vec3 *, Vec3 *);
extern void math_vec3_mul_xyz(Vec3 *, float, float, float);
extern void math_vec3_normalize(Vec3 *);
extern void nlSetLightColor(float, float, float);
extern void nlSetLightDirection(Vec3 *);
extern void nlObjPutSetGlobalAmbience(float);

void fxslot_tick_keyed(LightSlot *s)
{
    LightKey *keys = (LightKey *)s->keys;
    Vec3 d;
    float t;

    s->timer++;
    if (s->timer >= s->time) {
        s->key++;
        switch (keys[s->key].cmd) {
        case 1:
            s->active = 0;
            s->prio = 0;
            return;
        case 2:
            s->key = keys[s->key].arg;
        case 0:
            s->time = keys[s->key].arg;
            s->timer = 0;
            break;
        }
    }
    t = (float)s->timer / (float)s->time;
    s->power = (keys[s->key].power - keys[s->key - 1].power) * t + keys[s->key - 1].power;
    if (s->fixed == 0) {
        math_vec3_sub(&d, &keys[s->key].pos, &keys[s->key - 1].pos);
        math_vec3_mul_xyz(&d, t, t, t);
        math_vec3_add(&s->pos, &keys[s->key - 1].pos, &d);
        math_vec3_sub(&d, &keys[s->key].target, &keys[s->key - 1].target);
        math_vec3_mul_xyz(&d, t, t, t);
        math_vec3_add(&s->target, &keys[s->key - 1].target, &d);
        math_vec3_sub(&s->dir, &s->pos, &s->target);
        math_vec3_normalize(&s->dir);
    }
}

void fxslot_tick_moving(LightSlot *s)
{
    float t;

    s->timer++;
    if (s->timer >= s->time) {
        s->active = 0;
        s->prio = 0;
        return;
    }
    t = 1.0f - (float)s->timer / (float)s->time;
    if (t < 0.0f)
        t = 0.0f;
    s->power = t;
    math_vec3_add(&s->pos, &s->pos, &s->pos_vel);
    math_vec3_add(&s->target, &s->target, &s->target_vel);
    math_vec3_sub(&s->dir, &s->pos, &s->target);
    math_vec3_normalize(&s->dir);
}

void cam_init_from_stage_block(LightSlot *s)
{
    s->power = 1.0f;
    s->pos = (*(CamRecord *)g_cam_records).eye[1];
    s->target = (*(CamRecord *)g_cam_records).look[1];
    math_vec3_sub(&s->dir, &s->pos, &s->target);
    s->dir.y = 0.0f;
    math_vec3_normalize(&s->dir);
    s->dir.y = 1.0f;
    math_vec3_normalize(&s->dir);
}

void fxslot_update_all(void)
{
    int n[2];
    LightSlot *s;
    LightSlot *q;
    float t;

    for (n[0] = 0; n[0] < 8; n[0]++) {
        s = &g_fxslots[n[0]];
        if (((signed char)s->active)) {
            switch (s->kind) {
            case 0:
                if (((LightKey *)s->keys))
                    fxslot_tick_keyed(s);
                else
                    fxslot_tick_moving(s);
                break;
            case 1:
                cam_init_from_stage_block(s);
                break;
            case 2:
                break;
            }
        }
        s->level = s->power * s->scale;
    }
    for (n[0] = 0; n[0] < 8; n[0]++) {
        s = &g_fxslots[n[0]];
        if (((signed char)s->active)) {
            for (n[1] = 0; n[1] < 8; n[1]++) {
                if (n[0] != n[1]) {
                    q = &g_fxslots[n[1]];
                    if (((signed char)q->active)) {
                        if (s->level > q->level) {
                            if (s->level == 0.0f)
                                continue;
                            q->level /= s->level;
                        }
                    }
                }
            }
        }
    }
    for (n[0] = 0; n[0] < 8; n[0]++) {
        s = &g_fxslots[n[0]];
        if (((signed char)s->active)) {
            s->out.x = (*(ColorView *)&s->color_goal).r * s->level;
            s->out.y = (*(ColorView *)&s->color_goal).g * s->level;
            s->out.z = (*(ColorView *)&s->color_goal).b * s->level;
        }
    }
    if (g_light_dim_timer) {
        if (g_game_paused == 0)
            g_light_dim_timer--;
        if (g_light_dim_timer < 30) {
            t = (float)(30 - g_light_dim_timer) / 30.0f;
            g_fxslots[0].out.x = g_light_dim_base + g_fxslots[0].out.x * t;
            if (g_fxslots[0].out.x > 1.0f)
                g_fxslots[0].out.x = 1.0f;
            g_fxslots[0].out.y = g_light_dim_base + g_fxslots[0].out.y * t;
            if (g_fxslots[0].out.y > 1.0f)
                g_fxslots[0].out.y = 1.0f;
            g_fxslots[0].out.z = g_light_dim_base + g_fxslots[0].out.z * t;
            if (g_fxslots[0].out.z > 1.0f)
                g_fxslots[0].out.z = 1.0f;
        } else {
            g_fxslots[0].out.x = g_light_dim_base;
            g_fxslots[0].out.y = g_light_dim_base;
            g_fxslots[0].out.z = g_light_dim_base;
        }
    }
}

void draw_set_layer_lighting(int mask)
{
    int m = mask;
    int i;

    for (i = 7; i >= 0; i--) {
        if (((unsigned char)m & 0x80) && ((signed char)g_fxslots[i].active)) {
            nlObjPutSetGlobalAmbience(g_fxslots[i].ambience);
            nlSetLightDirection(&g_fxslots[i].dir);
            nlSetLightColor(g_fxslots[i].out.x * 1.0f, g_fxslots[i].out.y * 1.0f,
                            g_fxslots[i].out.z * 1.0f);
            return;
        }
        m <<= 1;
    }
    nlSetLightColor(1.0f, 1.0f, 1.0f);
}

void fxslot_start_dim(int time)
{
    g_light_dim_time = time;
    g_light_dim_timer = time;
    g_light_dim_base = 0.19999999f;
}

void fxslot_stop_dim(void)
{
    g_light_dim_timer = 0;
}

void fxslot_start_long_dim(void)
{
    g_light_dim_timer = g_light_dim_time = 9999;
    g_light_dim_base = 0.5f;
}

void fxslot_stop_long_dim(void)
{
    g_light_dim_timer = 0;
}
