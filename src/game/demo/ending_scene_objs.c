/* @unit 0c01628c-0c017240 -extra=a=400 -macsave=1 */
#include "game/game.h"

typedef struct {
    float x, y, z;
} Vec3View;
typedef struct {
    int x, y, z;
} Rot3View;
typedef struct {
    unsigned char active; /* 0x00 */
    unsigned char f1;
    short flags; /* 0x02 */
    Vec3View pos; /* 0x04 */
    Rot3View rot; /* 0x10 */
    Vec3View scale; /* 0x1C */
    Vec3View f28; /* 0x28 */
    Vec3View f34; /* 0x34 */
    float a, r, g, b; /* 0x40 */
    float mtx[16]; /* 0x50 */
    int f90; /* 0x90 */
    char p94[0x9C - 0x94];
    void *f9c; /* 0x9C */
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
    short fee;
    short ff0;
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
            unsigned char f4, f5;
        } b;
        unsigned char ub[8];
        signed char sb[8];
    } u;
    char pc[14 - 12];
    short fe;
    short f10;
    char p12[0x12B - 0x12];
    signed char f12b;
    signed char f12c, f12d, f12e;
    char p12f[0x13E - 0x12F];
    signed char f13e;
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

void ending_obj_init_basic(Obj *o)
{
    o->active = 1;
    o->id = 2;
    o->visible = 1;
    o->flags = 15;
    o->prio = 32;
    o->pos.x = o->pos.y = o->pos.z = 0.0f;
    o->rot.x = o->rot.y = o->rot.z = 0;
}

void ending_obj_set_sprite(ObjPartView *part, int id)
{
    part->active = 1;
    part->f1 = 0;
    part->flags = 31;
    obj_part_set_model_with_pose(part, g_res_ending_b, id);
}

void ending_tick_scale_slide_pair(Obj *o)
{
    ObjPartView *part;

    switch (o->state) {
    case 0:
        o->state++;
        break;
    }
    switch (o->sub) {
    case 0:
        if (g_ending_scene_timer[0] >= 5040)
            o->sub++;
        break;
    default:
        part = o->part[1];
        part->pos.y -= 1.0f;
        part = o->part[0];
        part->pos.y += 1.0f;
        if (part->pos.y >= 300.0f)
            obj_destroy(o);
    }
    if (g_game_work.u.b.f5 > 1)
        obj_destroy(o);
}

void ending_spawn_sprite_pair(void)
{
    Obj *o;
    int i;

    if ((o = obj_create(5, 1, 2, 0)) != 0) {
        ending_obj_init_basic(o);
        o->update = ending_tick_scale_slide_pair;
        for (i = 0; i < o->nparts; i++)
            ending_obj_set_sprite(o->part[i], k_ending_pair_sprites[i]);
    }
}

void ending_tick_uv_scroll(Obj *o)
{
    ObjPartView *p = o->part[0];
    float u, v;
    void *mdl;

    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 0;
        p->f28.y = 0.01f;
        o->pos.x = -100.0f;
        break;
    }
    if (o->timer) {
        mdl_vtx_iter_begin(mdl, mdl = p->f9c);
        while (!mdl_vtx_iter_next()) {
            mdl_vtx_get_uv(&u, &v);
            v -= 10.0f;
            mdl_vtx_set_uv(&u, &v);
        }
        o->timer = 0;
    }
    if (g_game_work.fe >= 1230.0f && g_game_work.fe <= 1250.0f)
        p->f28.y += 0.00049999996f;
    mdl_vtx_iter_begin(mdl, mdl = p->f9c);
    while (!mdl_vtx_iter_next()) {
        mdl_vtx_get_uv(&u, &v);
        v += p->f28.y;
        if (v > 10.0f)
            o->timer = 1;
        mdl_vtx_set_uv(&u, &v);
    }
    o->pos.x += 0.030030029f;
    switch (o->sub) {
    case 0:
        if (g_game_work.fe >= 6380)
            o->sub++;
        break;
    case 1:
        o->pos.y -= 6.0f;
        if (g_game_work.fe >= 6480)
            o->sub++;
        break;
    default:
        o->pos.y -= 12.0f;
        break;
    }
    if (g_game_work.u.b.f5 > 1)
        obj_destroy(o);
}

void ending_spawn_uv_scroll(void)
{
    Obj *o;
    int i;

    if ((o = obj_create(5, 1, 3, 0)) != 0) {
        ending_obj_init_basic(o);
        o->update = ending_tick_uv_scroll;
        for (i = 0; i < o->nparts; i++)
            ending_obj_set_sprite(o->part[i], k_ending_uv_scroll_sprites[i]);
    }
}

void ending_tick_vtx_wave(Obj *o)
{
    ObjPartView *p;
    ObjPartView *q;
    Vec3View v;
    void *mdl;
    int i;
    int ang;
    float dt;
    float d;
    float w;

    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 0;
        o->fee = 0;
        o->ff0 = 0;
        break;
    }
    p = o->part[0];
    if (g_game_work.fe >= k_ending_wave_keys[o->timer].time) {
        o->timer++;
        if (k_ending_wave_keys[o->timer].mode == -1) {
            obj_destroy(o);
            return;
        }
        dt = k_ending_wave_keys[o->timer].time - k_ending_wave_keys[o->timer - 1].time;
        ((Rot3View *)&p->f34)->x = (k_ending_wave_keys[o->timer].rot.x - o->rot.x) / dt;
        ((Rot3View *)&p->f34)->y = (k_ending_wave_keys[o->timer].rot.y - o->rot.y) / dt;
        ((Rot3View *)&p->f34)->z = (k_ending_wave_keys[o->timer].rot.z - o->rot.z) / dt;
        if (k_ending_wave_keys[o->timer].mode == 1) {
            if (0U) {
            }
            o->vel.x = (k_ending_wave_keys[o->timer].pos.x - o->pos.x) / dt;
            o->vel.y = (k_ending_wave_keys[o->timer].pos.y - o->pos.y) / dt;
            o->vel.z = (k_ending_wave_keys[o->timer].pos.z - o->pos.z) / dt;
            o->acc.x = 0.0f;
            o->acc.y = 0.0f;
            o->acc.z = 0.0f;
        } else {
            d = k_ending_wave_keys[o->timer].pos.x - o->pos.x;
            w = o->vel.x;
            o->acc.x = (d - dt * w * 2.0f) / (dt * dt);
            d = k_ending_wave_keys[o->timer].pos.y - o->pos.y;
            w = o->vel.y;
            o->acc.y = (d - dt * w * 2.0f) / (dt * dt);
            d = k_ending_wave_keys[o->timer].pos.z - o->pos.z;
            w = o->vel.z;
            o->acc.z = (d - dt * w * 2.0f) / (dt * dt);
        }
    }
    if (1U) {
    } else {
        return;
    }
    math_vec3_add(&o->vel, &o->vel, &o->acc);
    math_vec3_add(&o->pos, &o->pos, &o->vel);
    math_vec3i_add(&o->rot, &o->rot, (Rot3View *)&p->f34);
    if (g_game_work.fe & 0x40)
        o->pos.y += 0.14999999f;
    else
        o->pos.y -= 0.14999999f;
    if (((g_pad_state[0].trig & 2) && (g_pad_state[0].trig & 0x200)) ||
        ((g_pad_state[1].trig & 2) && (g_pad_state[1].trig & 0x200))) {
        if (!o->fee && g_ending_scene_timer[0] > 780 && g_ending_scene_timer[0] < 4380) {
            o->fee = 1;
            q = o->part[1];
            ((Rot3View *)&q->f34)->x = o->rot.x;
            q->f28.y = o->pos.y;
            q->f28.z = o->pos.z;
        }
    }
    if (o->fee) {
        o->fee++;
        if (o->fee >= 61) {
            o->fee = 0;
            o->ff0 = 0;
            q = o->part[1];
            o->rot.x = ((Rot3View *)&q->f34)->x;
            o->pos.y = q->f28.y;
            o->pos.z = q->f28.z;
        } else {
            o->pos.y += math_sin_angle16(o->ff0) * 30.0f;
            o->pos.z -= math_cos_angle16(o->ff0) * 30.0f;
            o->ff0 += 0x444;
            o->rot.x += 0x444;
        }
    }
    q = o->part[2];
    mdl_vtx_iter_begin(((void **)g_res_ending_models)[32], q->f9c);
    ang = g_game_work.fe << 12;
    while (!mdl_vtx_iter_next()) {
        mdl_vtx_get_pos(&v);
        v.y += math_cos_angle16(ang) * v.z / 14.0f;
        mdl_vtx_set_pos(&v);
        ang += 0xE38;
    }
    if (g_game_work.fe >= 6600) {
        for (i = 0; i < o->nparts; i++) {
            p = o->part[i];
            p->rot.z -= 655;
        }
    }
    p = o->part[3];
    p->rot.z += 182;
    if (0U) {
    }
    p->active = g_game_work.fe & 1;
    if (g_game_work.u.st[1] > 1)
        obj_destroy(o);
}

void ending_spawn_vtx_wave(void)
{
    Obj *o;
    ObjPartView *p;
    int i;

    if ((o = obj_create(5, 1, 4, 0)) != 0) {
        ending_obj_init_basic(o);
        o->update = ending_tick_vtx_wave;
        o->pos = k_ending_wave_keys[0].pos;
        o->rot = k_ending_wave_keys[0].rot;
        for (i = 0; i < o->nparts; i++) {
            p = o->part[i];
            ending_obj_set_sprite(p, k_ending_wave_sprites[i]);
            p->pos = k_ending_spawn_vtx_wave_pos[i];
            p->rot = k_ending_spawn_vtx_wave_rot[i];
        }
    }
}

void ending_tick_scene_fade(Obj *o)
{
    ObjPartView *p = o->part[0];

    switch (o->state) {
    case 0:
        o->state++;
        switch (o->kind) {
        case 0:
            p->r = p->g = p->b = 1.0f;
            break;
        default:
            p->r = p->g = p->b = 0.0f;
            break;
        }
        break;
    }
    switch (o->kind) {
    case 0:
        p->b -= 0.0055555552f;
        if (p->b <= 0.0f) {
            obj_destroy(o);
            return;
        }
        p->r = p->g = p->b;
        if (1U) {
        } else {
            return;
        }
        break;
    default:
        p->b += 0.022222221f;
        if (p->b >= 1.0f) {
            obj_destroy(o);
            return;
        }
        p->r = p->g = p->b;
        break;
    }
}

void ending_spawn_scene_fade(int kind)
{
    Obj *o;
    ObjPartView *p;
    int i;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        ending_obj_init_basic(o);
        o->update = ending_tick_scene_fade;
        o->kind = kind;
        for (i = 0; i < o->nparts; i++) {
            p = o->part[i];
            ending_obj_set_sprite(p, 18);
            p->flags |= 0x200;
            p->scale.x = p->scale.y = 2.0f;
        }
    }
}

void ending_tick_falling_group(Obj *o)
{
    ObjPartView *p;
    float s;
    int i;

    switch (o->state) {
    case 0:
        o->state++;
        o->pos.x = 17.015705f;
        o->pos.y = 238.21989f;
        o->pos.z = -10.0f;
        break;
    }
    o->pos.x += 0.0025549105f;
    switch (o->sub) {
    case 0:
        if (g_game_work.fe >= 6380)
            o->sub++;
        break;
    case 1:
        o->pos.y -= 0.51047117f;
        if (g_game_work.fe >= 6480)
            o->sub++;
        break;
    default:
        o->pos.y -= 1.0209423f;
        break;
    }
    for (i = 0; i < o->nparts; i++) {
        p = o->part[i];
        p->pos = o->pos;
        p->pos.z = 0.0f;
        s = k_ending_falling_signs[i];
        math_vec3_mul_xyz(&p->pos, s, s, s);
    }
    if (g_game_work.u.st[1] > 1)
        obj_destroy(o);
}

void ending_spawn_falling_group(void)
{
    Obj *o;
    ObjPartView *p;
    int i;

    if ((o = obj_create(5, 1, 9, 0)) != 0) {
        ending_obj_init_basic(o);
        o->update = ending_tick_falling_group;
        for (i = 0; i < o->nparts; i++) {
            p = o->part[i];
            ending_obj_set_sprite(p, k_ending_falling_sprites[i]);
            p->scale.x = p->scale.y = k_ending_spawn_falling_group_scale[i];
        }
    }
}

void ending_tick_static_sprite_31(Obj *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        break;
    }
}

void ending_spawn_static_sprite_31(void)
{
    Obj *o;
    int i;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        ending_obj_init_basic(o);
        o->update = ending_tick_static_sprite_31;
        for (i = 0; i < o->nparts; i++)
            ending_obj_set_sprite(o->part[i], 31);
    }
}

void ending_tick_static_sprite_35(Obj *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        break;
    }
}

void ending_spawn_static_sprite_35(void)
{
    Obj *o;
    int i;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        ending_obj_init_basic(o);
        o->update = ending_tick_static_sprite_35;
        for (i = 0; i < o->nparts; i++)
            ending_obj_set_sprite(o->part[i], 35);
    }
}

void ending_scene_main(void)
{
    Rgb *q;

    if (g_game_work.f12b)
        return;
    if (g_game_work.f12e)
        return;
    switch (g_game_work.u.st[1]) {
    case 0:
        g_game_work.u.st[1]++;
        q = g_screen_fade_rgb;
        q->r = q->g = q->b = 0x7F7FFF;
        g_game_work.f10 = g_game_work.fe = 0;
        game_reset_objects();
        ui_fade_start(-1, 0, 0, 30);
        fxslot_setup_scene_lights(3, 0);
        bgm_stop_streams();
        bgm_play_ending_start();
        cam_force_mode(28, 0, 240);
        ending_spawn_sprite_pair();
        ending_spawn_uv_scroll();
        ending_spawn_vtx_wave();
        ending_spawn_scene_fade(0);
        ending_spawn_falling_group();
        staffroll_create();
    case 1:
        g_game_work.fe++;
        if (g_game_work.fe == 6616)
            ending_spawn_scene_fade(1);
        if (g_game_work.fe >= 6659)
            g_game_work.u.st[1]++;
        if ((g_pad_state[0].trig & 8) || (g_pad_state[1].trig & 8)) {
            g_game_work.u.st[1] = 3;
            q = g_screen_fade_rgb;
            q->r = q->g = q->b = 0;
            game_reset_objects();
            ending_spawn_scene_fade(0);
            ending_spawn_static_sprite_31();
            g_game_work.fe = 0;
            fx_spawn_bgm_volume_fader(0, 0, 60, 1);
        }
        break;
    case 2:
        g_game_work.u.st[1]++;
        q = g_screen_fade_rgb;
        q->r = q->g = q->b = 0;
        ending_spawn_scene_fade(0);
        ending_spawn_static_sprite_31();
        g_game_work.fe = 0;
    case 3:
        g_game_work.fe++;
        if (g_game_work.fe >= 360 || (g_pad_state[0].trig & 8) || (g_pad_state[1].trig & 8)) {
            if (!g_game_work.f13e)
                goto next;
            g_game_work.u.st[1] = 255;
            ui_fade_start(-1, 0, 1, 21);
            g_game_work.fe = 0;
        }
        break;
    case 4:
        g_game_work.fe++;
        if (g_game_work.fe >= 20) {
            g_game_work.u.st[1]++;
            game_reset_objects();
            ending_spawn_static_sprite_35();
            ui_fade_start(-1, 0, 0, 20);
            g_game_work.fe = 0;
        }
        break;
    case 5:
        g_game_work.fe++;
        if (g_game_work.fe >= 120) {
        next:
            g_game_work.u.st[1]++;
            ui_fade_start(-1, 0, 1, 21);
            g_game_work.fe = 0;
        }
        break;
    case 6:
        g_game_work.fe++;
        if (g_game_work.fe >= 20) {
            game_reset_objects();
            g_game_work.u.st[0] = 5;
            g_game_work.u.st[1] = 0;
        }
        break;
    default:
        g_game_work.fe++;
        if (g_game_work.fe >= 20) {
            ui_fade_start(-1, 0, 0, 1);
            game_reset_objects();
            g_game_work.u.st[0] = 5;
            g_game_work.u.st[1] = 0;
        }
        break;
    }
    cam_update_view_matrices();
    fxslot_update_all();
    obj_tick_class(5);
    obj_tick_class(6);
    obj_update_matrices_class(5);
}

void ending_mode_frame(void)
{
    int t;
#define pad g_pad_state
    Rgb *q;
    signed char c;
    PadStateView *q2;

    switch (g_game_work.u.ub[5]) {
    case 0:
        g_ending_character = 0;
        res_switch_scene(9);
        g_game_work.u.sb[6] = 0;
        g_game_work.u.ub[5]++;
        break;
    }
    if (0U) {
    }
    if (g_game_work.f12c == 0) {
        if (pad[1].hold & 0x20000) {
            g_game_work.f12b = 1;
        } else {
            g_game_work.f12b = 0;
        }
    } else {
        if (pad[1].trig & 0x200) {
            g_game_work.f12b = 0;
        } else {
            g_game_work.f12b = 1;
        }
    }
    if ((pad[1].hold & 0x20000) && (pad[1].trig & 0x200)) {
        g_game_work.f12c = 1 - g_game_work.f12c;
    }
    if (pad[1].trig & 0) {
        g_game_work.f12d = (g_game_work.f12d + 1) & 7;
    }
    g_game_work.f12e--;
    if (g_game_work.f12e < 0) {
        g_game_work.f12e = g_game_work.f12d;
    }
    t = g_game_work.u.ub[1];
    g_game_work.u.ub[1] = g_game_work.u.ub[6];
    ending_scene_main();
    game_draw_frame();
    g_game_work.u.ub[6] = g_game_work.u.ub[1];
    g_game_work.u.ub[1] = t;
    if (!g_game_work.u.sb[6]) {
        g_game_work.u.ub[0] = 1;
        g_game_work.u.ub[1] = 2;
        g_game_work.u.ub[2] = 8;
        g_game_work.u.ub[3] = 1;
        g_game_work.u.ub[4] = 5;
        g_game_work.u.ub[5] = 0;
        g_game_work.u.ub[6] = 0;
    }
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
