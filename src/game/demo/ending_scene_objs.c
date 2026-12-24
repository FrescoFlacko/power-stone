/* @unit 0c01628c-0c017240 -extra=a=400 -macsave=1 */
/* Ending scene: its sprites (static, falling, scrolling, waving) and the frame that runs them */
#include "game/game.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    float x, y, z;
} Vec3View;
typedef struct {
    int x, y, z;
} Rot3View;
typedef struct {
    unsigned char active; /* 0x00 */
    unsigned char f01;
    short flags; /* 0x02 */
    Vec3View pos; /* 0x04 */
    Rot3View rot; /* 0x10 */
    Vec3View scale; /* 0x1C */
    Vec3View vel; /* 0x28 */
    Vec3View rvel; /* 0x34 */
    float a, r, g, b; /* 0x40 */
    float mtx[16]; /* 0x50 */
    int f90; /* 0x90 */
    char p94[0x9C - 0x94];
    void *model; /* 0x9C */
} ObjPartView;
typedef struct Obj Obj;
struct Obj {
    unsigned char active; /* 0x000 */
    unsigned char visible; /* 0x001 */
    unsigned char cls;
    signed char id; /* 0x003 */
    signed char kind; /* 0x004 */
    unsigned char prio; /* 0x005 */
    short flags; /* 0x006 */
    signed char state; /* 0x008 */
    signed char sub; /* 0x009 */
    signed char step; /* 0x00A */
    signed char fb; /* 0x00B */
    signed char fc;
    signed char fd;
    signed char fe; /* 0x00E */
    signed char ff; /* 0x00F */
    void (*update)(Obj *); /* 0x010 */
    char p14[0x1C - 0x14];
    Obj *owner; /* 0x01C */
    Vec3View pos; /* 0x020 */
    Rot3View rot; /* 0x02C */
    Vec3View vel; /* 0x038 */
    Vec3View acc; /* 0x044 */
    Vec3View scale; /* 0x050 */
    float alpha; /* 0x05C */
    Vec3View tint; /* 0x060 */
    char p6c[0xEC - 0x6C];
    short timer; /* 0x0EC */
    short count_a;
    short count_b;
    short ff2;
    char pf4[0x101 - 0xF4];
    signed char f101, f102, f103, f104, f105, f106, f107, f108, f109, f10a;
    char p10b[0x118 - 0x10B];
    int f118; /* 0x118 */
    char p11c[0x2A8 - 0x11C];
    signed char f2a8; /* 0x2A8 */
    char p2a9[0x2D8 - 0x2A9];
    signed char f2d8; /* 0x2D8 */
    signed char f2d9, f2da, f2db;
    signed char nparts; /* 0x2DC */
    char p2dd[0x2E0 - 0x2DD];
    ObjPartView *part[10]; /* 0x2E0 */
    signed char f308[8]; /* 0x308 */
};
typedef struct {
    char p0[4];
    union {
        unsigned char st[2];
        struct {
            unsigned char f4, phase;
        } b;
        unsigned char ub[8];
        signed char sb[8];
    } u;
    char pc[14 - 12];
    short scene_frame;
    short wait;
    char p12[0x12B - 0x12];
    signed char debug_pause;
    signed char pause_latched, slow_rate, slow_count;
    char p12f[0x13E - 0x12F];
    signed char viewer_step;
} GameWorkView;
typedef struct {
    char p0[8];
    unsigned short hold;
    char p0a[2];
    unsigned short trig;
    char p0e[6];
} PadStateView;
typedef struct {
    unsigned int r, g, b;
} Rgb;
typedef struct {
    int time; /* 0x00 */
    int mode; /* 0x04 */
    Vec3View pos; /* 0x08 */
    Rot3View rot; /* 0x14 */
} WaveKey;
typedef struct {
    char p0[0x80];
    void *f80;
} Mdl;
extern Obj *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(Obj *o);
extern void obj_part_set_model(ObjPartView *part, void *res, char id);
extern GameWorkView g_game_work;
extern short g_ending_scene_timer[];
extern char g_res_ending_b[];
extern int k_ending_pair_sprites[], k_ending_uv_scroll_sprites[];
extern void obj_part_set_model_with_pose(ObjPartView *part, void *res, unsigned int id);
extern void mdl_vtx_iter_begin(void *mdl, void *work);
extern int mdl_vtx_iter_next(void);
extern void mdl_vtx_get_uv(float *u, float *v);
extern void mdl_vtx_set_uv(float *u, float *v);
extern PadStateView g_pad_state[2];
extern Rgb g_screen_fade_rgb[];
extern WaveKey k_ending_wave_keys[];
extern int k_ending_wave_sprites[], k_ending_falling_sprites[];
extern float k_ending_falling_signs[], k_ending_spawn_falling_group_scale[];
extern Vec3View k_ending_spawn_vtx_wave_pos[4];
extern Rot3View k_ending_spawn_vtx_wave_rot[4];
extern int g_res_ending_models;
extern void math_vec3_add(Vec3View *out, Vec3View *a, Vec3View *b);
extern void math_vec3i_add(Rot3View *out, Rot3View *a, Rot3View *b);
extern void math_vec3_mul_xyz(Vec3View *v, float x, float y, float z);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);
extern void mdl_vtx_get_pos(Vec3View *v);
extern void mdl_vtx_set_pos(Vec3View *v);
extern void game_reset_objects(void);
extern void ui_fade_start(int a, int b, int c, int d);
extern void fxslot_setup_scene_lights(int a, int b);
extern void bgm_stop_streams(void);
extern void bgm_play_ending_start(void);
extern void cam_force_mode(int mode, int a, int b);
extern void staffroll_create(void);
extern void fx_spawn_bgm_volume_fader(int a, int b, int c, int d);
extern void cam_update_view_matrices(void);
extern void fxslot_update_all(void);
extern void obj_tick_class(int cls);
extern void obj_update_matrices_class(int cls);
extern signed char g_ending_character;
extern void res_switch_scene(int);
extern void game_draw_frame(void);
extern signed char testmode_check_exit_combo(void);

void ending_obj_init_basic(Obj *obj)
{
    obj->active = 1;
    obj->id = 2;
    obj->visible = 1;
    obj->flags = DRAW_POS_ROT;
    obj->prio = LIGHT_STEADY;
    obj->pos.x = obj->pos.y = obj->pos.z = 0.0f;
    obj->rot.x = obj->rot.y = obj->rot.z = 0;
}

void ending_obj_set_sprite(ObjPartView *part, int model_id)
{
    part->active = 1;
    part->f01 = 0;
    part->flags = DRAW_POS_ROT_SCALE;
    obj_part_set_model_with_pose(part, g_res_ending_b, model_id);
}

void ending_tick_scale_slide_pair(Obj *obj)
{
    ObjPartView *part;

    switch (obj->state) {
    case 0:
        obj->state++;
        break;
    }
    switch (obj->sub) {
    case 0:
        if (g_ending_scene_timer[0] >= 5040)
            obj->sub++;
        break;
    default:
        part = obj->part[1];
        part->pos.y -= 1.0f;
        part = obj->part[0];
        part->pos.y += 1.0f;
        if (part->pos.y >= 300.0f)
            obj_destroy(obj);
    }
    if (g_game_work.u.b.phase > 1)
        obj_destroy(obj);
}

void ending_spawn_sprite_pair(void)
{
    Obj *obj;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 2, 0)) != 0) {
        ending_obj_init_basic(obj);
        obj->update = ending_tick_scale_slide_pair;
        for (i = 0; i < obj->nparts; i++)
            ending_obj_set_sprite(obj->part[i], k_ending_pair_sprites[i]);
    }
}

void ending_tick_uv_scroll(Obj *obj)
{
    ObjPartView *part = obj->part[0];
    float tex_u, tex_v;
    void *model;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 0;
        part->vel.y = 0.01f;
        obj->pos.x = -100.0f;
        break;
    }
    if (obj->timer) {
        mdl_vtx_iter_begin(model, model = part->model);
        while (!mdl_vtx_iter_next()) {
            mdl_vtx_get_uv(&tex_u, &tex_v);
            tex_v -= 10.0f;
            mdl_vtx_set_uv(&tex_u, &tex_v);
        }
        obj->timer = 0;
    }
    if (g_game_work.scene_frame >= 1230.0f && g_game_work.scene_frame <= 1250.0f)
        part->vel.y += 0.00049999996f;
    mdl_vtx_iter_begin(model, model = part->model);
    while (!mdl_vtx_iter_next()) {
        mdl_vtx_get_uv(&tex_u, &tex_v);
        tex_v += part->vel.y;
        if (tex_v > 10.0f)
            obj->timer = 1;
        mdl_vtx_set_uv(&tex_u, &tex_v);
    }
    obj->pos.x += 0.030030029f;
    switch (obj->sub) {
    case 0:
        if (g_game_work.scene_frame >= 6380)
            obj->sub++;
        break;
    case 1:
        obj->pos.y -= 6.0f;
        if (g_game_work.scene_frame >= 6480)
            obj->sub++;
        break;
    default:
        obj->pos.y -= 12.0f;
        break;
    }
    if (g_game_work.u.b.phase > 1)
        obj_destroy(obj);
}

void ending_spawn_uv_scroll(void)
{
    Obj *obj;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 3, 0)) != 0) {
        ending_obj_init_basic(obj);
        obj->update = ending_tick_uv_scroll;
        for (i = 0; i < obj->nparts; i++)
            ending_obj_set_sprite(obj->part[i], k_ending_uv_scroll_sprites[i]);
    }
}

/* Flies a model through the staff roll along timed keys, either at constant speed or with
   acceleration, bobs it, and waves the vertices of part 2. Pressing B and Y together makes it loop
   once. */
void ending_tick_vtx_wave(Obj *obj)
{
    ObjPartView *part;
    ObjPartView *other_part;
    Vec3View vertex;
    void *unused_model;
    int i;
    int ang;
    float duration;
    float delta;
    float start_vel;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 0;
        obj->count_a = 0;
        obj->count_b = 0;
        break;
    }
    part = obj->part[0];
    if (g_game_work.scene_frame >= k_ending_wave_keys[obj->timer].time) {
        obj->timer++;
        if (k_ending_wave_keys[obj->timer].mode == -1) {
            obj_destroy(obj);
            return;
        }
        duration = k_ending_wave_keys[obj->timer].time - k_ending_wave_keys[obj->timer - 1].time;
        ((Rot3View *)&part->rvel)->x =
            (k_ending_wave_keys[obj->timer].rot.x - obj->rot.x) / duration;
        ((Rot3View *)&part->rvel)->y =
            (k_ending_wave_keys[obj->timer].rot.y - obj->rot.y) / duration;
        ((Rot3View *)&part->rvel)->z =
            (k_ending_wave_keys[obj->timer].rot.z - obj->rot.z) / duration;
        if (k_ending_wave_keys[obj->timer].mode == 1) {
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U) {
            }
            obj->vel.x = (k_ending_wave_keys[obj->timer].pos.x - obj->pos.x) / duration;
            obj->vel.y = (k_ending_wave_keys[obj->timer].pos.y - obj->pos.y) / duration;
            obj->vel.z = (k_ending_wave_keys[obj->timer].pos.z - obj->pos.z) / duration;
            obj->acc.x = 0.0f;
            obj->acc.y = 0.0f;
            obj->acc.z = 0.0f;
        } else {
            delta = k_ending_wave_keys[obj->timer].pos.x - obj->pos.x;
            start_vel = obj->vel.x;
            obj->acc.x = (delta - duration * start_vel * 2.0f) / (duration * duration);
            delta = k_ending_wave_keys[obj->timer].pos.y - obj->pos.y;
            start_vel = obj->vel.y;
            obj->acc.y = (delta - duration * start_vel * 2.0f) / (duration * duration);
            delta = k_ending_wave_keys[obj->timer].pos.z - obj->pos.z;
            start_vel = obj->vel.z;
            obj->acc.z = (delta - duration * start_vel * 2.0f) / (duration * duration);
        }
    }
    /* always runs: steers SHC's register and scheduling choices (README.md) */
    if (1U) {
    } else {
        return;
    }
    math_vec3_add(&obj->vel, &obj->vel, &obj->acc);
    math_vec3_add(&obj->pos, &obj->pos, &obj->vel);
    math_vec3i_add(&obj->rot, &obj->rot, (Rot3View *)&part->rvel);
    if (g_game_work.scene_frame & 0x40)
        obj->pos.y += 0.14999999f;
    else
        obj->pos.y -= 0.14999999f;
    if (((g_pad_state[0].trig & BTN_B) && (g_pad_state[0].trig & BTN_Y)) ||
        ((g_pad_state[1].trig & BTN_B) && (g_pad_state[1].trig & BTN_Y))) {
        if (!obj->count_a && g_ending_scene_timer[0] > 780 && g_ending_scene_timer[0] < 4380) {
            obj->count_a = 1;
            other_part = obj->part[1];
            ((Rot3View *)&other_part->rvel)->x = obj->rot.x;
            other_part->vel.y = obj->pos.y;
            other_part->vel.z = obj->pos.z;
        }
    }
    if (obj->count_a) {
        obj->count_a++;
        if (obj->count_a >= 61) {
            obj->count_a = 0;
            obj->count_b = 0;
            other_part = obj->part[1];
            obj->rot.x = ((Rot3View *)&other_part->rvel)->x;
            obj->pos.y = other_part->vel.y;
            obj->pos.z = other_part->vel.z;
        } else {
            obj->pos.y += math_sin_angle16(obj->count_b) * 30.0f;
            obj->pos.z -= math_cos_angle16(obj->count_b) * 30.0f;
            obj->count_b += 0x444;
            obj->rot.x += 0x444;
        }
    }
    other_part = obj->part[2];
    mdl_vtx_iter_begin(((void **)g_res_ending_models)[32], other_part->model);
    ang = g_game_work.scene_frame << 12;
    while (!mdl_vtx_iter_next()) {
        mdl_vtx_get_pos(&vertex);
        vertex.y += math_cos_angle16(ang) * vertex.z / 14.0f;
        mdl_vtx_set_pos(&vertex);
        ang += 0xE38;
    }
    if (g_game_work.scene_frame >= 6600) {
        for (i = 0; i < obj->nparts; i++) {
            part = obj->part[i];
            part->rot.z -= 655;
        }
    }
    part = obj->part[3];
    part->rot.z += 182;
    /* never runs: steers SHC's register and scheduling choices (README.md) */
    if (0U) {
    }
    part->active = g_game_work.scene_frame & 1;
    if (g_game_work.u.st[1] > 1)
        obj_destroy(obj);
}

void ending_spawn_vtx_wave(void)
{
    Obj *obj;
    ObjPartView *part;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 4, 0)) != 0) {
        ending_obj_init_basic(obj);
        obj->update = ending_tick_vtx_wave;
        obj->pos = k_ending_wave_keys[0].pos;
        obj->rot = k_ending_wave_keys[0].rot;
        for (i = 0; i < obj->nparts; i++) {
            part = obj->part[i];
            ending_obj_set_sprite(part, k_ending_wave_sprites[i]);
            part->pos = k_ending_spawn_vtx_wave_pos[i];
            part->rot = k_ending_spawn_vtx_wave_rot[i];
        }
    }
}

/* Fades a full-screen ending sprite to or from black */
void ending_tick_scene_fade(Obj *obj)
{
    ObjPartView *part = obj->part[0];

    switch (obj->state) {
    case 0:
        obj->state++;
        switch (obj->kind) {
        case 0:
            part->r = part->g = part->b = 1.0f;
            break;
        default:
            part->r = part->g = part->b = 0.0f;
            break;
        }
        break;
    }
    switch (obj->kind) {
    case 0:
        part->b -= 0.0055555552f;
        if (part->b <= 0.0f) {
            obj_destroy(obj);
            return;
        }
        part->r = part->g = part->b;
        /* always runs: steers SHC's register and scheduling choices (README.md) */
        if (1U) {
        } else {
            return;
        }
        break;
    default:
        part->b += 0.022222221f;
        if (part->b >= 1.0f) {
            obj_destroy(obj);
            return;
        }
        part->r = part->g = part->b;
        break;
    }
}

/* Spawns the full-screen fade sprite of the ending scene */
void ending_spawn_scene_fade(int kind)
{
    Obj *obj;
    ObjPartView *part;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        ending_obj_init_basic(obj);
        obj->update = ending_tick_scene_fade;
        obj->kind = kind;
        for (i = 0; i < obj->nparts; i++) {
            part = obj->part[i];
            ending_obj_set_sprite(part, 18);
            part->flags |= DRAW_TINT;
            part->scale.x = part->scale.y = 2.0f;
        }
    }
}

/* Moves the nine-part ending sprite group and scrolls it down near the end */
void ending_tick_falling_group(Obj *obj)
{
    ObjPartView *part;
    float sign;
    int i;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->pos.x = 17.015705f;
        obj->pos.y = 238.21989f;
        obj->pos.z = -10.0f;
        break;
    }
    obj->pos.x += 0.0025549105f;
    switch (obj->sub) {
    case 0:
        if (g_game_work.scene_frame >= 6380)
            obj->sub++;
        break;
    case 1:
        obj->pos.y -= 0.51047117f;
        if (g_game_work.scene_frame >= 6480)
            obj->sub++;
        break;
    default:
        obj->pos.y -= 1.0209423f;
        break;
    }
    for (i = 0; i < obj->nparts; i++) {
        part = obj->part[i];
        part->pos = obj->pos;
        part->pos.z = 0.0f;
        sign = k_ending_falling_signs[i];
        math_vec3_mul_xyz(&part->pos, sign, sign, sign);
    }
    if (g_game_work.u.st[1] > 1)
        obj_destroy(obj);
}

/* Spawns the nine-part ending sprite group */
void ending_spawn_falling_group(void)
{
    Obj *obj;
    ObjPartView *part;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 9, 0)) != 0) {
        ending_obj_init_basic(obj);
        obj->update = ending_tick_falling_group;
        for (i = 0; i < obj->nparts; i++) {
            part = obj->part[i];
            ending_obj_set_sprite(part, k_ending_falling_sprites[i]);
            part->scale.x = part->scale.y = k_ending_spawn_falling_group_scale[i];
        }
    }
}

/* Tick of the static ending sprite 31 (only leaves its first state) */
void ending_tick_static_sprite_31(Obj *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        break;
    }
}

/* Spawns the static ending sprite with image 31 */
void ending_spawn_static_sprite_31(void)
{
    Obj *obj;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        ending_obj_init_basic(obj);
        obj->update = ending_tick_static_sprite_31;
        for (i = 0; i < obj->nparts; i++)
            ending_obj_set_sprite(obj->part[i], 31);
    }
}

/* Tick of the static ending sprite 35 (only leaves its first state) */
void ending_tick_static_sprite_35(Obj *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        break;
    }
}

/* Spawns the static ending sprite with image 35 */
void ending_spawn_static_sprite_35(void)
{
    Obj *obj;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        ending_obj_init_basic(obj);
        obj->update = ending_tick_static_sprite_35;
        for (i = 0; i < obj->nparts; i++)
            ending_obj_set_sprite(obj->part[i], 35);
    }
}

/* Runs the staff roll. The roll lasts 6,616 frames, or until START; then comes the end picture for
   up to 360 frames, a second picture and a white fade to the next mode. Phase 255 leaves early for
   the ending viewer. */
void ending_scene_main(void)
{
    Rgb *fade;

    if (g_game_work.debug_pause)
        return;
    if (g_game_work.slow_count)
        return;
    switch (g_game_work.u.st[1]) {
    case 0:
        g_game_work.u.st[1]++;
        fade = g_screen_fade_rgb;
        fade->r = fade->g = fade->b = 0x7F7FFF;
        g_game_work.wait = g_game_work.scene_frame = 0;
        game_reset_objects();
        ui_fade_start(FADE_WHITE, FADE_FLAT, FADE_IN, 30);
        fxslot_setup_scene_lights(SCENE_LIGHTS_MENU, 0);
        bgm_stop_streams();
        bgm_play_ending_start();
        cam_force_mode(CAM_MODE_FIXED, 0, CAM_PRIORITY_MENU);
        ending_spawn_sprite_pair();
        ending_spawn_uv_scroll();
        ending_spawn_vtx_wave();
        ending_spawn_scene_fade(0);
        ending_spawn_falling_group();
        staffroll_create();
    case 1:
        g_game_work.scene_frame++;
        if (g_game_work.scene_frame == 6616)
            ending_spawn_scene_fade(1);
        if (g_game_work.scene_frame >= 6659)
            g_game_work.u.st[1]++;
        if ((g_pad_state[0].trig & BTN_START) || (g_pad_state[1].trig & BTN_START)) {
            g_game_work.u.st[1] = 3;
            fade = g_screen_fade_rgb;
            fade->r = fade->g = fade->b = 0;
            game_reset_objects();
            ending_spawn_scene_fade(0);
            ending_spawn_static_sprite_31();
            g_game_work.scene_frame = 0;
            fx_spawn_bgm_volume_fader(0, 0, 60, 1);
        }
        break;
    case 2:
        g_game_work.u.st[1]++;
        fade = g_screen_fade_rgb;
        fade->r = fade->g = fade->b = 0;
        ending_spawn_scene_fade(0);
        ending_spawn_static_sprite_31();
        g_game_work.scene_frame = 0;
    case 3:
        g_game_work.scene_frame++;
        if (g_game_work.scene_frame >= 360 || (g_pad_state[0].trig & BTN_START) ||
            (g_pad_state[1].trig & BTN_START)) {
            if (!g_game_work.viewer_step)
                goto next;
            g_game_work.u.st[1] = 255;
            ui_fade_start(FADE_WHITE, FADE_FLAT, FADE_OUT, 21);
            g_game_work.scene_frame = 0;
        }
        break;
    case 4:
        g_game_work.scene_frame++;
        if (g_game_work.scene_frame >= 20) {
            g_game_work.u.st[1]++;
            game_reset_objects();
            ending_spawn_static_sprite_35();
            ui_fade_start(FADE_WHITE, FADE_FLAT, FADE_IN, 20);
            g_game_work.scene_frame = 0;
        }
        break;
    case 5:
        g_game_work.scene_frame++;
        if (g_game_work.scene_frame >= 120) {
        next:
            g_game_work.u.st[1]++;
            ui_fade_start(FADE_WHITE, FADE_FLAT, FADE_OUT, 21);
            g_game_work.scene_frame = 0;
        }
        break;
    case 6:
        g_game_work.scene_frame++;
        if (g_game_work.scene_frame >= 20) {
            game_reset_objects();
            g_game_work.u.st[0] = 5;
            g_game_work.u.st[1] = 0;
        }
        break;
    default:
        g_game_work.scene_frame++;
        if (g_game_work.scene_frame >= 20) {
            ui_fade_start(FADE_WHITE, FADE_FLAT, FADE_IN, 1);
            game_reset_objects();
            g_game_work.u.st[0] = 5;
            g_game_work.u.st[1] = 0;
        }
        break;
    }
    cam_update_view_matrices();
    fxslot_update_all();
    obj_tick_class(OBJ_CLASS_FX);
    obj_tick_class(OBJ_CLASS_DELAYED);
    obj_update_matrices_class(OBJ_CLASS_FX);
}

/* Runs the staff roll from test mode. Holding L on pad 2 pauses it and L+Y locks the pause. The
   step bytes are swapped around ending_scene_main so that both keep their own phase. The exit
   combo returns to the test menu. */
void ending_mode_frame(void)
{
    int phase;
#define pad g_pad_state
    Rgb *unused_fade;
    signed char unused_c;
    PadStateView *unused_pad;

    switch (g_game_work.u.ub[5]) {
    case 0:
        g_ending_character = 0;
        res_switch_scene(RES_SCENE_ENDING);
        g_game_work.u.sb[6] = 0;
        g_game_work.u.ub[5]++;
        break;
    }
    /* never runs: steers SHC's register and scheduling choices (README.md) */
    if (0U) {
    }
    if (g_game_work.pause_latched == 0) {
        if (pad[1].hold & BTN_L) {
            g_game_work.debug_pause = 1;
        } else {
            g_game_work.debug_pause = 0;
        }
    } else {
        if (pad[1].trig & BTN_Y) {
            g_game_work.debug_pause = 0;
        } else {
            g_game_work.debug_pause = 1;
        }
    }
    if ((pad[1].hold & BTN_L) && (pad[1].trig & BTN_Y)) {
        g_game_work.pause_latched = 1 - g_game_work.pause_latched;
    }
    if (pad[1].trig & 0) {
        g_game_work.slow_rate = (g_game_work.slow_rate + 1) & 7;
    }
    g_game_work.slow_count--;
    if (g_game_work.slow_count < 0) {
        g_game_work.slow_count = g_game_work.slow_rate;
    }
    phase = g_game_work.u.ub[1];
    g_game_work.u.ub[1] = g_game_work.u.ub[6];
    ending_scene_main();
    game_draw_frame();
    g_game_work.u.ub[6] = g_game_work.u.ub[1];
    g_game_work.u.ub[1] = phase;
    if (!g_game_work.u.sb[6]) {
        g_game_work.u.ub[0] = 1;
        g_game_work.u.ub[1] = 2;
        g_game_work.u.ub[2] = 8;
        g_game_work.u.ub[3] = 1;
        g_game_work.u.ub[4] = 5;
        g_game_work.u.ub[5] = 0;
        g_game_work.u.ub[6] = 0;
    }
    /* always runs: steers SHC's register and scheduling choices (README.md) */
    if (1U) {
    } else {
        return;
    }
    if (testmode_check_exit_combo()) {
        g_game_work.u.ub[0] = 1;
        g_game_work.u.ub[1] = 2;
        g_game_work.u.ub[2] = 8;
        g_game_work.u.ub[3] = 0;
        g_screen_fade_rgb[0].r = g_screen_fade_rgb[0].g = g_screen_fade_rgb[0].b = 0;
    }
}
