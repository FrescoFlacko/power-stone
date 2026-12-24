/* @unit 0c05f6d8-0c05fc50 -extra=a=400 */
/* Stage light slots: keyframed intensity, normalised blending and layer lighting */
#include "game/globals.h"

/* Light key commands: a normal key, the end, a jump back to key `arg` */
#define LIGHT_KEY_STEP 0
#define LIGHT_KEY_END 1
#define LIGHT_KEY_LOOP 2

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

/* Tick of a keyed light slot */
void fxslot_tick_keyed(LightSlot *light)
{
    LightKey *keys = (LightKey *)light->keys;
    Vec3 delta;
    float ratio;

    light->timer++;
    if (light->timer >= light->time) {
        light->key++;
        switch (keys[light->key].cmd) {
        case LIGHT_KEY_END:
            light->active = 0;
            light->prio = 0;
            return;
        case LIGHT_KEY_LOOP:
            light->key = keys[light->key].arg;
        case LIGHT_KEY_STEP:
            light->time = keys[light->key].arg;
            light->timer = 0;
            break;
        }
    }
    ratio = (float)light->timer / (float)light->time;
    light->power =
        (keys[light->key].power - keys[light->key - 1].power) * ratio + keys[light->key - 1].power;
    if (light->fixed == 0) {
        math_vec3_sub(&delta, &keys[light->key].pos, &keys[light->key - 1].pos);
        math_vec3_mul_xyz(&delta, ratio, ratio, ratio);
        math_vec3_add(&light->pos, &keys[light->key - 1].pos, &delta);
        math_vec3_sub(&delta, &keys[light->key].target, &keys[light->key - 1].target);
        math_vec3_mul_xyz(&delta, ratio, ratio, ratio);
        math_vec3_add(&light->target, &keys[light->key - 1].target, &delta);
        math_vec3_sub(&light->dir, &light->pos, &light->target);
        math_vec3_normalize(&light->dir);
    }
}

/* Tick of a moving light slot */
void fxslot_tick_moving(LightSlot *light)
{
    float ratio;

    light->timer++;
    if (light->timer >= light->time) {
        light->active = 0;
        light->prio = 0;
        return;
    }
    ratio = 1.0f - (float)light->timer / (float)light->time;
    if (ratio < 0.0f)
        ratio = 0.0f;
    light->power = ratio;
    math_vec3_add(&light->pos, &light->pos, &light->pos_vel);
    math_vec3_add(&light->target, &light->target, &light->target_vel);
    math_vec3_sub(&light->dir, &light->pos, &light->target);
    math_vec3_normalize(&light->dir);
}

void cam_init_from_stage_block(LightSlot *light)
{
    light->power = 1.0f;
    light->pos = (*(CamRecord *)g_cam_records).eye[1];
    light->target = (*(CamRecord *)g_cam_records).look[1];
    math_vec3_sub(&light->dir, &light->pos, &light->target);
    light->dir.y = 0.0f;
    math_vec3_normalize(&light->dir);
    light->dir.y = 1.0f;
    math_vec3_normalize(&light->dir);
}

/* Updates all light slots */
void fxslot_update_all(void)
{
    int idx[2];
    LightSlot *light;
    LightSlot *other;
    float ratio;

    for (idx[0] = 0; idx[0] < 8; idx[0]++) {
        light = &g_fxslots[idx[0]];
        if (((signed char)light->active)) {
            switch (light->kind) {
            case 0:
                if (((LightKey *)light->keys))
                    fxslot_tick_keyed(light);
                else
                    fxslot_tick_moving(light);
                break;
            case 1:
                cam_init_from_stage_block(light);
                break;
            case 2:
                break;
            }
        }
        light->level = light->power * light->scale;
    }
    for (idx[0] = 0; idx[0] < 8; idx[0]++) {
        light = &g_fxslots[idx[0]];
        if (((signed char)light->active)) {
            for (idx[1] = 0; idx[1] < 8; idx[1]++) {
                if (idx[0] != idx[1]) {
                    other = &g_fxslots[idx[1]];
                    if (((signed char)other->active)) {
                        if (light->level > other->level) {
                            if (light->level == 0.0f)
                                continue;
                            other->level /= light->level;
                        }
                    }
                }
            }
        }
    }
    for (idx[0] = 0; idx[0] < 8; idx[0]++) {
        light = &g_fxslots[idx[0]];
        if (((signed char)light->active)) {
            light->out.x = (*(ColorView *)&light->color_goal).r * light->level;
            light->out.y = (*(ColorView *)&light->color_goal).g * light->level;
            light->out.z = (*(ColorView *)&light->color_goal).b * light->level;
        }
    }
    if (g_light_dim_timer) {
        if (g_game_paused == 0)
            g_light_dim_timer--;
        if (g_light_dim_timer < 30) {
            ratio = (float)(30 - g_light_dim_timer) / 30.0f;
            g_fxslots[0].out.x = g_light_dim_base + g_fxslots[0].out.x * ratio;
            if (g_fxslots[0].out.x > 1.0f)
                g_fxslots[0].out.x = 1.0f;
            g_fxslots[0].out.y = g_light_dim_base + g_fxslots[0].out.y * ratio;
            if (g_fxslots[0].out.y > 1.0f)
                g_fxslots[0].out.y = 1.0f;
            g_fxslots[0].out.z = g_light_dim_base + g_fxslots[0].out.z * ratio;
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
    int bits = mask;
    int i;

    for (i = 7; i >= 0; i--) {
        if (((unsigned char)bits & 0x80) && ((signed char)g_fxslots[i].active)) {
            nlObjPutSetGlobalAmbience(g_fxslots[i].ambience);
            nlSetLightDirection(&g_fxslots[i].dir);
            nlSetLightColor(g_fxslots[i].out.x * 1.0f, g_fxslots[i].out.y * 1.0f,
                            g_fxslots[i].out.z * 1.0f);
            return;
        }
        bits <<= 1;
    }
    nlSetLightColor(1.0f, 1.0f, 1.0f);
}

/* Starts dimming the scene lights */
void fxslot_start_dim(int time)
{
    g_light_dim_time = time;
    g_light_dim_timer = time;
    g_light_dim_base = 0.19999999f;
}

/* Stops dimming the scene lights */
void fxslot_stop_dim(void)
{
    g_light_dim_timer = 0;
}

/* Starts the long dimming of the scene lights */
void fxslot_start_long_dim(void)
{
    g_light_dim_timer = g_light_dim_time = 9999;
    g_light_dim_base = 0.5f;
}

/* Stops the long dimming of the scene lights */
void fxslot_stop_long_dim(void)
{
    g_light_dim_timer = 0;
}
