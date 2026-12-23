/* @unit 0c05eea0-0c05f6d8 @bss 0c494b18-0c494d1c -macsave=1 -extra=a=400 -nosize */
#include "game/game.h"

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
    float f0;
    float f4;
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

void fxslot_init_all(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        g_fxslots[i].ambience = k_light_slot_ambience[i];
    }
    fxslot_clear_all();
}

LightSlot *fxslot_start(signed char idx, unsigned char prio, signed char p3, int fixed, float scale,
                        Color *color, LightKey *keys)
{
    LightSlot *s = &g_fxslots[idx];

    if (prio >= s->prio) {
        s->active = 1;
        s->kind = 0;
        s->prio = prio;
        s->key = 1;
        s->fixed = fixed;
        s->keys = (void *)keys;
        s->scale = scale;
        if (keys != 0) {
            s->time = keys[s->key].arg;
        }
        s->timer = 0;
        (*(Color *)&s->color) = *color;
        s->slot = p3;
    }
    return s;
}

void fxslot_start_player_light(signed char player_idx)
{
    signed char slots[2];
    signed char id;
    int n;
    signed char *slot;
    signed char *b;
    int c;

    b = slots;
    *(B2 *)&slots = k_light_player_slots;
    id = k_light_index_by_form[(g_players[player_idx].chara << 1) + g_players[player_idx].power_form];
    if (slot = b + player_idx, id == -1) {
        fxslot_start(*slot, 128, 3, 0, 1.0f, &k_light_white[0], k_light_keys_player[0]);
        g_fxslots[*slot].kind = 1;
    } else if (id == -2) {
        fxslot_start(*slot, 128, 3, 0, 1.0f, &k_light_white[0],
                     k_light_keys_player_by_stage[k_light_player_keys_by_stage.v[g_stage_id]]);
        g_fxslots[*slot].kind = 0;
    } else {
        fxslot_start(*slot, 128, 3, 0, 1.0f, &k_light_white[0], k_light_keys_player[id]);
        g_fxslots[*slot].kind = 0;
    }
}

void fxslot_start_stage_light(signed char stage_id, int unused)
{
    signed char id;

    id = k_light_stage_defs[stage_id][0];
    if (id >= 0) {
        if (id == 0) {
            fxslot_start(0, 128, k_light_stage_defs[stage_id][1], 0, 1.0f, &k_light_white[0],
                         k_light_keys_stage[0]);
            g_fxslots[0].kind = 1;
        } else {
            fxslot_start(0, 128, k_light_stage_defs[stage_id][1], 0, 1.0f, &k_light_white[0],
                         k_light_keys_stage[id]);
        }
    } else {
        g_fxslots[0].active = 0;
    }
    g_fxslots[0].ambience = k_light_stage_ambience[stage_id];
}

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

void gfx_fog_set_ramp(float f4, float f5, int color)
{
    int i;
    int n;
    float tmp;

    tmp = f4 / 16384.0f;
    n = (int)(128.0f - math_signed_sqrt(f5 / tmp));
    n &= 0x7F;
    for (i = 0; i < n; i++) {
        g_fog_table_none[i] = 1.0f - (float)i / (float)n;
    }
    for (i = n; i < 129; i++) {
        g_fog_table_none[i] = 0.0f;
    }
    thunk_kmSetFogTable(g_fog_table_none);
    gfx_set_fog_color(color);
    gfx_set_fog_density_float(f4);
}

void fxslot_setup_scene_lights(signed char mode, signed char stage_id)
{
    B4 tbl;

    tbl = k_light_scene_flags;
    fxslot_clear_all();
    switch (mode) {
    case 1:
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
    case 2:
        fxslot_start_stage_light(stage_id, 0);
        fxslot_start_player_light(0);
        fxslot_start_player_light(1);
        g_fxslots[3].active = 0;
        g_fxslots[4].active = 0;
        g_fxslots[6].active = 0;
        g_fxslots[7].active = 0;
        fxslot_start(5, 128, 3, 0, 1.0f, &k_light_white[0], k_light_keys_stage[0]);
        g_fxslots[5].kind = 1;
        if ((*(FogParam *)((char *)k_fog_params_by_stage + (unsigned char)(stage_id * 12))).f0 >= 0.0f) {
            gfx_fog_set_ramp(
                (*(FogParam *)((char *)k_fog_params_by_stage + (unsigned char)(stage_id * 12))).f0,
                (*(FogParam *)((char *)k_fog_params_by_stage + (unsigned char)(stage_id * 12))).f4,
                (*(FogParam *)((char *)k_fog_params_by_stage + (unsigned char)(stage_id * 12))).color);
            return;
        } else {
            gfx_fog_disable();
            return;
        }
    case 3:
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

LightSlot *fxslot_start_keyed_light(unsigned char prio, signed char p3, short n, int fixed, float scale,
                        Color *color)
{
    LightKey *keys = k_light_keys_all[n];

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
    return fxslot_start(g_light_free_slot, prio, p3, fixed, scale, color, keys);
}

LightSlot *fxslot_start_keyed_light_preset(unsigned char prio, signed char p3, short n, int fixed, float scale,
                        signed char c)
{
    return fxslot_start_keyed_light(prio, p3, n, fixed, scale, &k_light_preset_colors[c]);
}

LightSlot *fxslot_start_point_light(unsigned char prio, signed char p3, Color *color, Vec3 *pos, float scale,
                        short time)
{
    Vec3 zero;
    LightSlot *s;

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
    s = fxslot_start(g_light_free_slot, prio, p3, 0, scale, color, 0);
    s->pos = *pos;
    s->time = time;
    s->pos_vel = zero;
    s->target = zero;
    s->target_vel = zero;
}

void fxslot_start_point_light_preset(signed char c, Vec3 *pos, short time, float scale)
{
    fxslot_start_point_light(128, 0, &k_light_preset_colors[c], pos, scale, time);
}
