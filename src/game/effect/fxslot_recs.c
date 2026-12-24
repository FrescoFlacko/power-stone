/* @unit 0c05eea0-0c05f6d8 @bss 0c494b18-0c494d1c -macsave=1 -extra=a=400 -nosize */
#include "game/game.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    unsigned char cmd;
    signed char arg;
    char p2[2];
    float power;
    Vec3 pos;
    Vec3 target;
} LightKey;

typedef struct {
    signed char v[2];
} B2;
typedef struct {
    signed char v[4];
} B4;
typedef struct {
    float start;
    float end;
    int color;
} FogParam;

extern LightSlot g_fxslots[8];
extern Fighter g_players[2];
extern signed char g_stage_id;
extern int g_light_dim_timer;
extern int g_light_dim_time;
extern signed char g_light_free_slot;
extern float k_light_slot_ambience[8];
extern B2 k_light_player_slots;
extern B4 k_light_scene_flags;
extern FogParam k_fog_params_by_stage[];
extern signed char k_light_index_by_form[];
extern Color k_light_preset_colors[];
extern Vec3 k_light_zero_vec;
extern LightKey *k_light_keys_all[];
extern LightKey *k_light_keys_scene[];
extern LightKey *k_light_keys_player[];
extern Color k_light_white[];
extern struct {
    signed char v[16];
} k_light_player_keys_by_stage;
extern LightKey *k_light_keys_player_by_stage[];
extern signed char k_light_stage_defs[][2];
extern LightKey *k_light_keys_stage[];
extern float k_light_stage_ambience[];
static float g_fog_table_none[129];

extern void thunk_kmSetFogTable(float *);
extern void gfx_set_fog_color(int);
extern void gfx_set_fog_density(int);
extern float math_signed_sqrt(float);
extern void gfx_set_fog_density_float(float);

void fxslot_clear_all(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        g_fxslots[i].active = 0;
        g_fxslots[i].prio = 0;
    }
    g_light_dim_time = 0;
    g_light_dim_timer = 0;
}

/* Initialises all light slots */
void fxslot_init_all(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        g_fxslots[i].ambience = k_light_slot_ambience[i];
    }
    fxslot_clear_all();
}

LightSlot *fxslot_start(signed char idx, unsigned char prio, signed char slot, int fixed,
                        float scale, Color *color, LightKey *keys)
{
    LightSlot *light = &g_fxslots[idx];

    if (prio >= light->prio) {
        light->active = 1;
        light->kind = 0;
        light->prio = prio;
        light->key = 1;
        light->fixed = fixed;
        light->keys = (void *)keys;
        light->scale = scale;
        if (keys != 0) {
            light->time = keys[light->key].arg;
        }
        light->timer = 0;
        (*(Color *)&light->color) = *color;
        light->slot = slot;
    }
    return light;
}

/* Starts a light bound to a fighter */
void fxslot_start_player_light(signed char player_idx)
{
    signed char slots[2];
    signed char light_id;
    int unused_n;
    signed char *slot;
    signed char *slot_base;
    int unused_c;

    slot_base = slots;
    *(B2 *)&slots = k_light_player_slots;
    light_id = k_light_index_by_form[(g_players[player_idx].chara << 1) +
                                     g_players[player_idx].power_form];
    if (slot = slot_base + player_idx, light_id == -1) {
        fxslot_start(*slot, 128, 3, 0, 1.0f, &k_light_white[0], k_light_keys_player[0]);
        g_fxslots[*slot].kind = 1;
    } else if (light_id == -2) {
        fxslot_start(*slot, 128, 3, 0, 1.0f, &k_light_white[0],
                     k_light_keys_player_by_stage[k_light_player_keys_by_stage.v[g_stage_id]]);
        g_fxslots[*slot].kind = 0;
    } else {
        fxslot_start(*slot, 128, 3, 0, 1.0f, &k_light_white[0], k_light_keys_player[light_id]);
        g_fxslots[*slot].kind = 0;
    }
}

/* Starts a light of the stage */
void fxslot_start_stage_light(signed char stage_id, int unused)
{
    signed char light_id;

    light_id = k_light_stage_defs[stage_id][0];
    if (light_id >= 0) {
        if (light_id == 0) {
            fxslot_start(0, 128, k_light_stage_defs[stage_id][1], 0, 1.0f, &k_light_white[0],
                         k_light_keys_stage[0]);
            g_fxslots[0].kind = 1;
        } else {
            fxslot_start(0, 128, k_light_stage_defs[stage_id][1], 0, 1.0f, &k_light_white[0],
                         k_light_keys_stage[light_id]);
        }
    } else {
        g_fxslots[0].active = 0;
    }
    g_fxslots[0].ambience = k_light_stage_ambience[stage_id];
}

/* Turns the fog off */
void gfx_fog_disable(void)
{
    int i;

    for (i = 0; i < 129; i++) {
        g_fog_table_none[i] = 0.0f;
    }
    thunk_kmSetFogTable(g_fog_table_none);
    gfx_set_fog_color(0x00101010);
    gfx_set_fog_density(0x0000FF09);
}

/* Sets the default fog density ramp */
void gfx_fog_set_default_ramp(void)
{
    int i;

    for (i = 0; i < 8.0f; i++) {
        g_fog_table_none[i] = 1.0f;
    }
    for (i = 8; i < 112.0f; i++) {
        g_fog_table_none[i] = 1.0f - (float)(i - 8.0f) / 104.0f;
    }
    for (i = 112; i < 129; i++) {
        g_fog_table_none[i] = 0.0f;
    }
    thunk_kmSetFogTable(g_fog_table_none);
    gfx_set_fog_color(0x008DA295);
    gfx_set_fog_density(0x0000FF0E);
}

/* Sets a fog density ramp */
void gfx_fog_set_ramp(float start, float end, int color)
{
    int i;
    int count;
    float unit;

    unit = start / 16384.0f;
    count = (int)(128.0f - math_signed_sqrt(end / unit));
    count &= 0x7F;
    for (i = 0; i < count; i++) {
        g_fog_table_none[i] = 1.0f - (float)i / (float)count;
    }
    for (i = count; i < 129; i++) {
        g_fog_table_none[i] = 0.0f;
    }
    thunk_kmSetFogTable(g_fog_table_none);
    gfx_set_fog_color(color);
    gfx_set_fog_density_float(start);
}

/* Sets up the lights of a scene */
void fxslot_setup_scene_lights(signed char mode, signed char stage_id)
{
    B4 flags;

    flags = k_light_scene_flags;
    fxslot_clear_all();
    switch (mode) {
    case SCENE_LIGHTS_SELECT:
        switch (stage_id) {
        case 0:
        case 1:
        default:
            fxslot_start(0, 128, 3, 0, 1.0f, &k_light_white[0], k_light_keys_scene[0]);
            g_fxslots[1].active = 0;
            g_fxslots[2].active = 0;
            g_fxslots[3].active = 0;
            g_fxslots[4].active = 0;
            g_fxslots[6].active = 0;
            g_fxslots[7].active = 0;
            fxslot_start(5, 128, 3, 0, 1.0f, &k_light_white[0], k_light_keys_scene[0]);
            g_fxslots[5].kind = 1;
            break;
        }
        break;
    case SCENE_LIGHTS_MATCH:
        fxslot_start_stage_light(stage_id, 0);
        fxslot_start_player_light(0);
        fxslot_start_player_light(1);
        g_fxslots[3].active = 0;
        g_fxslots[4].active = 0;
        g_fxslots[6].active = 0;
        g_fxslots[7].active = 0;
        fxslot_start(5, 128, 3, 0, 1.0f, &k_light_white[0], k_light_keys_stage[0]);
        g_fxslots[5].kind = 1;
        if ((*(FogParam *)((char *)k_fog_params_by_stage + (unsigned char)(stage_id * 12))).start >=
            0.0f) {
            gfx_fog_set_ramp(
                (*(FogParam *)((char *)k_fog_params_by_stage + (unsigned char)(stage_id * 12)))
                    .start,
                (*(FogParam *)((char *)k_fog_params_by_stage + (unsigned char)(stage_id * 12))).end,
                (*(FogParam *)((char *)k_fog_params_by_stage + (unsigned char)(stage_id * 12)))
                    .color);
            return;
        } else {
            gfx_fog_disable();
            return;
        }
    case SCENE_LIGHTS_MENU:
        fxslot_start(0, 128, 3, 0, 1.0f, &k_light_white[0], k_light_keys_scene[0]);
        g_fxslots[0].kind = 1;
        g_fxslots[1].active = 0;
        g_fxslots[2].active = 0;
        g_fxslots[3].active = 0;
        g_fxslots[4].active = 0;
        g_fxslots[6].active = 0;
        g_fxslots[7].active = 0;
        fxslot_start(5, 128, 3, 0, 1.0f, &k_light_white[0], k_light_keys_scene[0]);
        goto set_k5;
    default:
        fxslot_start(0, 128, 3, 0, 1.0f, &k_light_white[0], k_light_keys_stage[0]);
        g_fxslots[0].kind = 1;
        fxslot_start_player_light(0);
        g_fxslots[1].kind = 1;
        fxslot_start_player_light(1);
        g_fxslots[2].kind = 1;
        g_fxslots[3].active = 0;
        g_fxslots[4].active = 0;
        g_fxslots[6].active = 0;
        g_fxslots[7].active = 0;
        fxslot_start(5, 128, 3, 0, 1.0f, &k_light_white[0], k_light_keys_stage[0]);
    set_k5:
        g_fxslots[5].kind = 1;
        break;
    }
    gfx_fog_disable();
}

/* Starts a light driven by colour keys */
LightSlot *fxslot_start_keyed_light(unsigned char prio, signed char slot, short key_set, int fixed,
                                    float scale, Color *color)
{
    LightKey *keys = k_light_keys_all[key_set];

    if (g_light_free_slot == 3) {
        g_light_free_slot = 4;
        if (g_fxslots[4].active && prio < g_fxslots[4].prio) {
            g_light_free_slot = 3;
            if (!g_fxslots[3].active || prio >= g_fxslots[3].prio) {
            } else {
                return 0;
            }
        }
    } else {
        g_light_free_slot = 3;
        if (g_fxslots[3].active && prio < g_fxslots[3].prio) {
            g_light_free_slot = 4;
            if (g_fxslots[4].active && prio < g_fxslots[4].prio) {
                return 0;
            }
        }
    }
    return fxslot_start(g_light_free_slot, prio, slot, fixed, scale, color, keys);
}

/* Starts a keyed light from a preset */
LightSlot *fxslot_start_keyed_light_preset(unsigned char prio, signed char slot, short key_set,
                                           int fixed, float scale, signed char preset)
{
    return fxslot_start_keyed_light(prio, slot, key_set, fixed, scale,
                                    &k_light_preset_colors[preset]);
}

/* Starts a moving point light */
LightSlot *fxslot_start_point_light(unsigned char prio, signed char slot, Color *color, Vec3 *pos,
                                    float scale, short time)
{
    Vec3 zero;
    LightSlot *light;

    zero = k_light_zero_vec;
    if (g_light_free_slot == 3) {
        g_light_free_slot = 4;
        if (g_fxslots[4].active && prio < g_fxslots[4].prio) {
            g_light_free_slot = 3;
            if (!g_fxslots[3].active || prio >= g_fxslots[3].prio) {
            } else {
                return 0;
            }
        }
    } else {
        g_light_free_slot = 3;
        if (g_fxslots[3].active && prio < g_fxslots[3].prio) {
            g_light_free_slot = 4;
            if (g_fxslots[4].active && prio < g_fxslots[4].prio) {
                return 0;
            }
        }
    }
    light = fxslot_start(g_light_free_slot, prio, slot, 0, scale, color, 0);
    light->pos = *pos;
    light->time = time;
    light->pos_vel = zero;
    light->target = zero;
    light->target_vel = zero;
}

/* Starts a point light from a preset */
void fxslot_start_point_light_preset(signed char preset, Vec3 *pos, short time, float scale)
{
    fxslot_start_point_light(128, 0, &k_light_preset_colors[preset], pos, scale, time);
}
