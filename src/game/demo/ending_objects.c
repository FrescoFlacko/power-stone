/* @unit 0c0128a0-0c0158d8 @bss 0c361c58-0c361c5d @fill 00 -extra=a=400 */

#define OWN_g_game_state
#define OWN_g_game_work
#define OWN_g_pad_state
#include "game/globals.h"

typedef struct {
    signed char active;
    signed char f1;
    short flags;
    Vec3 pos;
    Rot3 rot;
    Vec3 scale;
    Vec3 vel;
    char p34[0x40 - 0x34];
    float alpha;
    char p44[0x9c - 0x44];
    void *mdl;
} ObjPartView;

typedef struct Obj Obj;
struct Obj {
    signed char active;
    signed char visible;
    signed char cls;
    signed char id;
    signed char kind;
    signed char prio;
    short flags;
    signed char f08;
    signed char f09;
    signed char f0a;
    signed char f0b;
    signed char f0c;
    signed char f0d;
    signed char f0e;
    signed char f0f;
    void (*update)(Obj *);
    char p14[0x20 - 0x14];
    Vec3 pos;
    Rot3 rot;
    Vec3 vel;
    Vec3 acc;
    Vec3 scale;
    float alpha;
    Vec3 tint;
    char p6c[0xec - 0x6c];
    short fec;
    short fee;
    short ff0;
    short ff2;
    char pf4[0x2e0 - 0xf4];
    ObjPartView *part[12];
};

typedef struct {
    short wait;
    unsigned char op;
    signed char mode;
    float x, y, z;
    int val;
} EndScript;

typedef struct {
    signed char st[4];
    char p4[0x0a - 4];
    short f0a[1];
    short f0c;
    char p0e[0x14 - 0x0e];
    short f14[2];
    short f18;
    short f1a[1];
    short f1c[1];
    char p1e[0x47 - 0x1e];
    signed char f47;
    char p48[0x55 - 0x48];
    signed char f55;
    unsigned char f56;
} GameStateView;

typedef struct {
    char pad0[0x0a];
    short f0a;
    short f0c;
} EndFlag;

extern EndScript *g_ending_script_tab[];
typedef struct {
    unsigned short frame;
    short pad;
    Vec2 pt[12];
} KeyFrame;

extern GameStateView g_game_state;
extern KeyFrame k_ending_t05_keys[];

#define g_c60 g_ending_fade_alpha
extern EndFlag g_ending_flags;
#define g_endflag g_ending_flags
#define ending_jitter_a k_ending_jitter_a
#define ending_jitter_b k_ending_jitter_b
#define ending_jitter_c k_ending_jitter_c
#define ending_t09_sprite_pos k_ending_t09_sprite_pos
extern Obj *g_ending_t03_obj;
#define g_c74 g_ending_t03_obj

extern void bgm_play_by_index(char);
extern void snd_play_ending_se(char);
void obj_apply_velocity(Obj *o);
void obj_apply_scale_rate(Obj *o);
void obj_apply_accel(Obj *o);
void obj_child_color_a_step(Obj *o);
void obj_child_color_b_step(Obj *o);
extern void obj_destroy(GameObject *);
extern void snd_play_side_se(int a, int b);
extern void mdl_vtx_iter_begin(void *a, void *b);
extern int mdl_vtx_iter_next(void);
extern void mdl_vtx_get_pos(Vec3 *p);
extern void mdl_vtx_set_pos(Vec3 *p);
extern float math_sin_angle16(int a);
extern float math_cos_angle16(int a);
extern float math_pow_float(float x, float y);
extern int math_atan2_angle16(float y, float x);
extern float _builtin_sqrtf(float x);

typedef struct {
    short wait;
    unsigned char cond;
    unsigned char op;
    unsigned char a, b, c;
    char p7;
} EndCmd;

extern void (*g_ending_obj_update_tab[])(Obj *);
extern char g_res_ending[];
extern int g_res_ending_b;

extern float math_rand_float(void);
extern void bgm_set_volume(int ch, int vol);
extern GameObject *obj_create(int, int, int, int);
extern void obj_part_set_model(ObjPartView *part, void *res, signed char id);
extern void game_reset_objects(void);
extern void snd_play_ending_voice(char, char);

void ending_spawn_obj_typed_b(signed char id, signed char kind, signed char model);

typedef struct {
    char p0[4];
    signed char st[4];
    char p8[0x22 - 8];
    signed char f22;
    char p23[0x28 - 0x23];
    unsigned char f28;
    char p29[0x12b - 0x29];
    signed char f12b;
    char p12c[2];
    signed char f12e;
    char p12f[0x13e - 0x12f];
    signed char f13e;
} GameWorkView;

typedef struct {
    char p0[8];
    unsigned short held;
    unsigned short f0a;
    unsigned short pressed;
    char p0e[6];
} PadStateView;

extern GameWorkView g_game_work;
extern PadStateView g_pad_state[4];
static unsigned short g_ending_frame_count;
static unsigned short g_ending_script_pos;
static signed char g_ending_char_index;
typedef struct {
    unsigned int r, g, b;
} FadeColor;
extern FadeColor g_screen_fade_rgb;
extern EndCmd *g_ending_event_script_tab[];

extern void ui_draw_text_stub(char *text, float x, float y, int mode, float sx, float sy);
extern void ui_sprite_queue_add(UiSprite *s, void *def, int a, int b, int c, int d);
extern void bgm_stop_streams(void);
extern void cam_force_mode(int mode, int a, int time);
extern void fxslot_setup_scene_lights(int a, int b);
extern void res_switch_scene(int scene);
extern void res_load_ending_sound_banks(char);
extern void snd_stop_all_ports(void);
extern void obj_tick_class(int cls);
extern void obj_update_matrices_class(int cls);
extern void dbg_set_cursor_cell(int x, int y);
extern void dbg_printf(char *fmt, ...);
extern void game_draw_frame(void);
extern void cam_update_view_matrices(void);
extern void testmode_check_exit_combo(void);
void testmode_ending_check_exit(void);

#define RAND255() ((unsigned int)(math_rand_float() * 255.0f))

void ending_obj_run_script(Obj *o)
{
    EndScript *sc;
    int done = 0;

    sc = g_ending_script_tab[o->kind];
    sc += o->f0d;
    do {
        o->fee = sc->wait;
        o->f0e = sc->op;
        o->f0f = sc->mode;
        switch (sc->op) {
        case 255:
            o->f09++;
            done = 1;
            break;
        case 0:
            o->pos.x = sc->x;
            o->pos.y = sc->y;
            o->pos.z = sc->z;
            break;
        case 1:
            o->vel.x = sc->x;
            o->vel.y = sc->y;
            o->vel.z = sc->z;
            break;
        case 2:
            o->scale.x = sc->x;
            o->scale.y = sc->y;
            o->scale.z = sc->z;
            break;
        case 3:
            o->acc.x = sc->x;
            o->acc.y = sc->y;
            o->acc.z = sc->z;
            break;
        case 4:
            o->rot.x = sc->val;
            break;
        case 5:
            o->rot.y = sc->val;
            break;
        case 6:
            o->rot.z = sc->val;
            break;
        case 16:
            o->part[0]->pos.x = sc->x;
            o->part[0]->pos.y = sc->y;
            o->part[0]->pos.z = sc->z;
            break;
        case 17:
            o->part[0]->vel.x = sc->x;
            o->part[0]->vel.y = sc->y;
            o->part[0]->vel.z = sc->z;
            break;
        case 18:
            o->part[0]->scale.x = sc->x;
            o->part[0]->scale.y = sc->y;
            o->part[0]->scale.z = sc->z;
            break;
        case 20:
            o->part[0]->rot.x = sc->val;
            break;
        case 21:
            o->part[0]->rot.y = sc->val;
            break;
        case 22:
            o->part[0]->rot.z = sc->val;
            break;
        case 23:
            o->tint.x = sc->x;
            o->tint.y = sc->y;
            o->tint.z = sc->z;
            break;
        case 24:
            o->alpha = sc->x;
            break;
        case 25:
            o->f0c = sc->val;
            break;
        case 244:
            bgm_play_by_index(sc->val);
            break;
        case 245:
            snd_play_ending_se(sc->val);
            break;
        case 32:
            o->visible = sc->val;
            break;
        }
        if (done) {
            break;
        }
        o->f0d++;
        sc++;
    } while (o->fee == 0);
}

void ending_obj_update_t00(Obj *o)
{
    switch (o->f08) {
    case 0:
        o->fec = 0;
        o->fee = 0;
        o->f08++;
        o->f0d = 0;
        o->f0c = 0;
        o->f0b = 0;
    case 1:
        if (g_endflag.f0a != 0 || g_endflag.f0c != 0) {
            o->f08 = 2;
            o->f0f = 0;
            break;
        }
        if (o->f0c == 0) {
            o->pos.x -= g_ending_shake_prev_x;
            o->pos.y -= g_ending_shake_prev_y;
            o->pos.x += g_ending_shake_x;
            o->pos.y += g_ending_shake_y;
        }
        switch (o->f09) {
        case 0:
            if (o->fee == 0) {
                ending_obj_run_script(o);
            } else {
                o->fee--;
            }
            break;
        case 1:
            break;
        }
        switch (o->f0f) {
        case 0:
            obj_apply_velocity(o);
            obj_apply_accel(o);
            break;
        case 1:
            obj_apply_scale_rate(o);
            obj_apply_accel(o);
            break;
        case 2:
            obj_apply_velocity(o);
            obj_apply_accel(o);
            obj_child_color_b_step(o);
            break;
        case 3:
            o->alpha += o->vel.x;
            obj_apply_accel(o);
            break;
        case 4:
            obj_child_color_a_step(o);
            obj_apply_accel(o);
            break;
        case 5: {
            int i;
            obj_apply_velocity(o);
            obj_apply_accel(o);
            i = o->f0b;
            o->pos.x += ending_jitter_a[i].x;
            o->pos.y += ending_jitter_a[i].y;
            o->f0b++;
            o->f0b = o->f0b % 17;
            break;
        }
        case 6: {
            int i;
            obj_apply_velocity(o);
            obj_apply_accel(o);
            i = o->f0b;
            o->pos.x += ending_jitter_b[i].x;
            o->pos.y += ending_jitter_b[i].y;
            o->f0b++;
            o->f0b = o->f0b % 35;
            break;
        }
        case 7: {
            int i;
            obj_apply_velocity(o);
            obj_apply_accel(o);
            i = o->f0b;
            o->pos.x += ending_jitter_c[i].x;
            o->pos.y += ending_jitter_c[i].y;
            o->f0b++;
            o->f0b = o->f0b % 35;
            break;
        }
        case 99:
            obj_apply_scale_rate(o);
            obj_apply_accel(o);
            o->rot.z += -910;
            o->rot.z &= 0xffff;
            break;
        }
        if (o->f0f != 3 || g_c60 != 1.0f) {
            o->alpha = g_c60;
        }
        o->fec++;
        break;
    default:
        obj_destroy((GameObject *)o);
        break;
    }
}

void ending_obj_update_t01(Obj *o)
{
    switch (o->f08) {
    case 0:
        g_game_state.f18 = 1;
        o->pos.x = -256.0f;
        o->pos.y = -112.0f;
        o->pos.z = -0.099999994f;
        o->f08++;
    case 1:
        o->alpha = g_c60;
        if (g_game_state.f14[1]) {
            o->f08 = 2;
        }
        if (g_game_state.f18 == 0) {
            o->f08 = 2;
            o->visible = 0;
        }
        break;
    default:
        obj_destroy((GameObject *)o);
        break;
    }
}

void ending_obj_update_t02(Obj *o)
{
    switch (o->f08) {
    case 0:
        o->pos.x = 0.0f;
        o->pos.y = 0.0f;
        o->pos.z = -0.199999988f;
        o->scale.x = 1.0f;
        o->scale.y = 1.0f;
        o->scale.z = 1.0f;
        o->f08++;
    case 1:
        o->alpha = g_c60 * 2.0f;
        if (o->alpha >= 1.0f) {
            o->alpha = 1.0f;
        }
        if (g_game_state.f14[1]) {
            o->f08++;
        }
        break;
    default:
        obj_destroy((GameObject *)o);
        break;
    }
}

void ending_obj_update_t03(Obj *o)
{
    switch (o->f08) {
    case 0:
        o->f08++;
    case 1:
        switch (o->kind) {
        case 1:
            switch (o->f09) {
            case 0:
                o->part[1]->pos.x = 76.0759964f;
                o->part[1]->pos.z = -16.421999f;
                o->part[2]->pos.x = -76.0759964f;
                o->part[2]->pos.z = -16.421999f;
                o->part[3]->pos.z = -66.4439926f;
                o->part[4]->pos.z = -66.4439926f;
                o->part[3]->rot.y = 15520;
                o->part[4]->rot.y = -15520;
                o->pos.x = 0.0f;
                o->pos.y = 0.0f;
                o->pos.z = -1760.0f;
                o->rot.x = -12743;
                o->rot.y = -3640;
                o->fec = 29;
                o->f09++;
            case 1:
                o->pos.x += -9.83333302f;
                o->pos.y += -4.33333302f;
                o->pos.z += 53.3333321f;
                o->rot.x += 424;
                o->rot.y += 121;
                if (--o->fec <= 0) {
                    o->pos.x = -295.0f;
                    o->pos.y = -130.0f;
                    o->pos.z = -160.0f;
                    o->rot.x = 0;
                    o->rot.y = 0;
                    o->f09++;
                }
                break;
            case 2:
                if (g_game_state.st[1] != o->kind) {
                    o->f08++;
                }
                break;
            }
            break;
        case 2:
            switch (o->f09) {
            case 0:
                o->part[1]->pos.x = 76.0759964f;
                o->part[1]->pos.z = -16.421999f;
                o->part[2]->pos.x = -76.0759964f;
                o->part[2]->pos.z = -16.421999f;
                o->part[3]->pos.z = -66.4439926f;
                o->part[4]->pos.z = -66.4439926f;
                o->part[3]->rot.y = 15520;
                o->part[4]->rot.y = -15520;
                o->pos.x = -295.0f;
                o->pos.y = -130.0f;
                o->pos.z = -160.0f;
                o->rot.x = 0;
                o->rot.y = 0;
                o->fec = 30;
                o->f09++;
            case 1:
                o->pos.x += 9.83333302f;
                o->pos.y += 4.33333302f;
                o->pos.z += -53.3333321f;
                o->rot.x += -424;
                o->rot.y += -121;
                if (--o->fec <= 0) {
                    o->pos.x = 0.0f;
                    o->pos.y = 0.0f;
                    o->pos.z = -1760.0f;
                    o->rot.x = -12743;
                    o->rot.y = -3640;
                    o->f09++;
                }
                break;
            case 2:
                if (g_game_state.st[1] != o->kind) {
                    o->f08++;
                }
                break;
            }
            break;
        case 3:
            switch (o->f09) {
            case 0:
                o->part[1]->pos.x = 76.0759964f;
                o->part[1]->pos.z = -16.421999f;
                o->part[2]->pos.x = -76.0759964f;
                o->part[2]->pos.z = -16.421999f;
                o->part[3]->pos.z = -66.4439926f;
                o->part[4]->pos.z = -66.4439926f;
                o->part[3]->rot.y = 15520;
                o->part[4]->rot.y = -15520;
                o->pos.x = 0.0f;
                o->pos.y = 0.0f;
                o->pos.z = -1760.0f;
                o->rot.x = -12743;
                o->rot.y = -3640;
                o->f09++;
            case 1:
                if (g_game_state.st[1] != 3) {
                    o->f08++;
                }
                break;
            }
            break;
        case 4:
            switch (o->f09) {
            case 0:
                o->part[1]->pos.x = 76.0759964f;
                o->part[1]->pos.z = -16.421999f;
                o->part[2]->pos.x = -76.0759964f;
                o->part[2]->pos.z = -16.421999f;
                o->part[3]->pos.z = -66.4439926f;
                o->part[4]->pos.z = -66.4439926f;
                o->part[3]->rot.y = 15520;
                o->part[4]->rot.y = -15520;
                o->part[5]->active = 0;
                o->pos.x = -340.0f;
                o->pos.y = -140.0f;
                o->pos.z = 0.0f;
                o->rot.x = 0;
                o->rot.y = 16384;
                o->fec = 20;
                o->f09++;
            case 1:
                o->part[2]->rot.y += 819;
                if (--o->fec <= 0) {
                    o->part[2]->rot.y = 16384;
                    o->fec = 10;
                    o->f09++;
                }
                break;
            case 2:
                o->part[4]->rot.y += 1552;
                if (--o->fec <= 0) {
                    o->part[4]->rot.y = 0;
                    o->f09++;
                }
                break;
            case 3:
                o->part[4]->rot.y = -546;
                o->f09++;
                break;
            case 4:
                o->part[4]->rot.y = 0;
                o->f09++;
                break;
            case 5:
                o->part[4]->rot.y = -182;
                o->f09++;
                break;
            case 6:
                o->part[4]->rot.y = 0;
                o->f09++;
                break;
            }
            if (g_game_state.st[1] != o->kind) {
                o->f08++;
            }
            break;
        case 5:
            switch (o->f09) {
            case 0:
                o->part[0]->pos.x = 0.0f;
                o->part[0]->pos.z = 0.0f;
                o->part[0]->rot.y = 16384;
                o->part[1]->pos.x = -16.421999f;
                o->part[1]->pos.z = -76.0759964f;
                o->part[1]->rot.y = 0;
                o->part[2]->pos.x = -16.421999f;
                o->part[2]->pos.z = 76.0759964f;
                o->part[2]->rot.y = 32768;
                o->part[3]->pos.x = -66.4439926f;
                o->part[3]->rot.y = 16384;
                o->part[4]->pos.x = -66.4439926f;
                o->part[4]->rot.y = 16384;
                o->part[5]->rot.y = 16384;
                o->pos.x = -340.0f;
                o->pos.y = -140.0f;
                o->pos.z = 0.0f;
                o->rot.x = 0;
                o->rot.y = 0;
                o->rot.z = 0;
                o->vel.x = 0.0f;
                o->vel.y = 4.0f;
                o->vel.z = -10.7142849f;
                o->acc.x = 0.0f;
                o->acc.y = -0.174999997f;
                o->acc.z = 0.0f;
                o->fee = -500;
                o->ff0 = 8;
                o->fec = 140;
                o->f09++;
            case 1:
                obj_apply_velocity(o);
                obj_apply_accel(o);
                o->rot.x += o->fee;
                o->fee += o->ff0;
                if (o->fee >= 0) {
                    o->fee = 0;
                    o->ff0 = 0;
                }
                if (--o->fec <= 0) {
                    o->f09++;
                }
                break;
            }
            if (g_game_state.st[1] != o->kind) {
                o->f08++;
            }
            break;
        case 7:
            switch (o->f09) {
            case 0:
                o->part[1]->pos.x = 76.0759964f;
                o->part[1]->pos.z = -16.421999f;
                o->part[2]->pos.x = -76.0759964f;
                o->part[2]->pos.z = -16.421999f;
                o->part[3]->pos.z = -66.4439926f;
                o->part[4]->pos.z = -66.4439926f;
                o->part[3]->rot.y = 15520;
                o->part[4]->rot.y = -15520;
                o->pos.x = 0.0f;
                o->pos.y = 0.0f;
                o->pos.z = -1760.0f;
                o->rot.x = -12743;
                o->rot.y = -3640;
                o->f09++;
            case 1:
                if (g_game_state.st[1] != o->kind) {
                    o->f08++;
                }
                break;
            }
            break;
        }
        break;
    default:
        obj_destroy((GameObject *)o);
        break;
    }
}

void ending_obj_update_t04(Obj *o)
{
    switch (o->f08) {
    case 0:
        o->pos.x = 0.0f;
        o->pos.y = 0.0f;
        o->pos.z = -25.0f;
        o->scale.x = 2.0f;
        o->scale.y = 2.0f;
        o->scale.z = 1.0f;
        o->tint.x = 1.0f;
        o->tint.y = 0.929999948f;
        o->tint.z = 0.649999976f;
        o->f08++;
    case 1:
        o->alpha = g_c60;
        break;
    default:
        obj_destroy((GameObject *)o);
        break;
    }
}

void ending_obj_update_t05(register Obj *o)
{
    KeyFrame *kf;
    Vec3 pos;

    switch (o->f08) {
    case 0:
        o->pos.x = 0.0f;
        o->pos.y = 0.0f;
        o->pos.z = -1760.0f;
        o->rot.x = -12743;
        o->rot.y = -3640;
        o->part[0]->alpha = 1.0f;
        o->part[1]->alpha = 1.0f;
        snd_play_side_se(0, 79);
        o->f08++;
    case 1:
        switch (o->f09) {
        case 0:
            o->fec = 0;
            o->f09++;
        case 1:
            o->part[0]->alpha += -0.0666666627f;
            if (o->fec >= 15) {
                o->part[0]->scale.x = -1.0f;
                o->f09++;
            }
            break;
        case 2:
            o->part[0]->alpha += 0.0666666627f;
            break;
        }
        kf = k_ending_t05_keys;
        while (o->fec > kf->frame) {
            kf++;
        }
        mdl_vtx_iter_begin(g_res_ending_models[9], o->part[1]->mdl);
        if (o->fec == kf->frame) {
            signed char *p = k_ending_t05_models;
            int i = 0;
            do {
                mdl_vtx_iter_next();
                mdl_vtx_get_pos(&pos);
                pos.x = kf->pt[*p].x;
                pos.z = kf->pt[*p++].y;
                mdl_vtx_set_pos(&pos);
                i++;
            } while (i < 24);
        } else {
            int len = kf->frame - kf[-1].frame;
            int dt = o->fec - kf[-1].frame;
            int i = 0;
            signed char *p = k_ending_t05_models;
            do {
                mdl_vtx_iter_next();
                mdl_vtx_get_pos(&pos);
                {
                    float sx = (kf->pt[*p].x - kf[-1].pt[*p].x) / (float)len;
                    float dx = (float)dt * sx;
                    float sy, dz;
                    pos.x = kf[-1].pt[*p].x + dx;
                    sy = (kf->pt[*p].y - kf[-1].pt[*p].y) / (float)len;
                    dz = (float)dt * sy;
                    pos.z = kf[-1].pt[*p].y + dz;
                }
                mdl_vtx_set_pos(&pos);
                if (0U) {
                    o->fec = kf->frame;
                    o->fec = 24;
                    mdl_vtx_iter_next();
                    mdl_vtx_set_pos(&pos);
                    mdl_vtx_get_pos(&pos);
                    o->fec = kf[-1].frame;
                    o->fec = kf[-1].frame;
                    o->fec = len;
                    o->fec = len;
                }
                i++;
                p++;
            } while (i < 24);
        }
        if (g_game_state.st[1] != 3 || o->fec++ >= 30) {
            o->f08++;
        }
        break;
    default:
        obj_destroy((GameObject *)o);
        break;
    }
}

void ending_obj_update_t06(Obj *o)
{
    switch (o->f08) {
    case 0:
        o->pos.x = ending_t09_sprite_pos[o->kind].x;
        o->pos.y = ending_t09_sprite_pos[o->kind].y;
        o->pos.z = -14.3099995f;
        o->alpha = 1.0f;
        o->tint.x = o->tint.y = o->tint.z = 0.0f;
        o->vel.x = 0.0249999985f;
        o->fec = 0;
        o->f08++;
    case 1:
        if (g_c60 != 1.0f) {
            o->tint.x = g_c60;
            o->tint.y = g_c60;
            o->tint.z = g_c60;
        } else {
            o->tint.x += o->vel.x;
            o->tint.y += o->vel.x;
            o->tint.z += o->vel.x;
            if (o->vel.x < 0.0f) {
                if (o->tint.x <= 0.0f) {
                    o->vel.x *= -1.0f;
                    o->tint.x = o->tint.y = o->tint.z = 0.0f;
                }
            } else {
                if (o->tint.x >= 1.0f) {
                    o->vel.x *= -1.0f;
                    o->tint.x = o->tint.y = o->tint.z = 1.0f;
                }
            }
        }
        if (o->kind != 11) {
            if (g_endflag.f0a != 0 || g_endflag.f0c != 0) {
                o->f08++;
            }
        } else {
            if ((float)o->fec >= 79.0f || g_game_state.f14[1] != 0) {
                o->f08++;
            }
        }
        o->rot.z += -91;
        o->rot.z &= 0xffff;
        o->fec++;
        break;
    default:
        obj_destroy((GameObject *)o);
        break;
    }
}

void ending_obj_update_t07(register Obj *o)
{
    float z, y, dx, dy, dz, r;
    int ax, ay;

    switch (o->f08) {
    case 0:
        o->tint.z = o->tint.y = o->tint.x = 0.0f;
        o->scale.x = 0.25f;
        o->scale.y = 0.25f;
        o->scale.z = 1.0f;
        o->f08++;
    case 1:;
        z = g_c74->pos.z + math_cos_angle16(g_c74->rot.x + 16384) * 100.0f;
        y = g_c74->pos.y - math_sin_angle16(g_c74->rot.x + 16384) * 100.0f;
        z = z + math_cos_angle16(g_c74->rot.x) * 76.0759964f;
        y -= math_sin_angle16(g_c74->rot.x) * 76.0759964f;
        dx = -g_c74->pos.x + -325.0f;
        dy = 0.0f - y;
        dz = 640.0f - z;
        ax = math_atan2_angle16(
            dy, _builtin_sqrtf(math_pow_float(dx, 2.0f) + math_pow_float(dz, 2.0f)));
        ay = math_atan2_angle16(dx, dz);
        r = math_cos_angle16(ax) * 400.0f;
        o->pos.x = g_c74->pos.x + r * math_sin_angle16(ay) + 325.0f;
        o->pos.z = z + r * math_cos_angle16(ay);
        o->pos.y = y + math_sin_angle16(ax) * 400.0f;
        o->tint.x += 0.0199999996f;
        o->tint.y += 0.0199999996f;
        o->tint.z += 0.0199999996f;
        if (o->tint.x > 1.0f) {
            o->tint.x = 1.0f;
            o->tint.y = 1.0f;
            o->tint.z = 1.0f;
        }
        o->scale.x += 0.0124999993f;
        o->scale.y += 0.0124999993f;
        if (g_game_state.st[1] != 5) {
            o->f08++;
        }
        break;
    default:
        obj_destroy((GameObject *)o);
        break;
    }
}

void ending_obj_update_t08(Obj *o)
{
    int ang;

    switch (o->f08) {
    case 0:
        o->f08++;
        o->ff2 = 0;
    case 1:
        switch (o->f09) {
        case 0:
            o->pos.x = 0.0f;
            o->pos.y = -400.0f;
            o->pos.z = 0.0f;
            o->vel.x = 0.0f;
            o->vel.y = 9.0f;
            o->vel.z = 0.0f;
            o->acc.x = 0.0f;
            o->acc.y = 0.299999982f;
            o->acc.z = 0.0f;
            o->part[2]->active = 0;
            o->part[2]->pos.z = 45.0f;
            o->part[2]->scale.x = 0.0f;
            o->part[2]->scale.y = 0.0f;
            o->fec = 30;
            o->f09++;
        case 1:
            obj_apply_velocity(o);
            obj_apply_accel(o);
            if (--o->fec <= 0) {
                o->fec = 30;
                o->pos.x = 0.0f;
                o->pos.y = 0.0f;
                o->f09++;
            }
            break;
        case 2:
            if (--o->fec <= 0) {
                o->fec = 30;
                o->part[2]->active = 1;
                o->vel.x = 0.209999993f;
                o->vel.y = 0.0f;
                o->vel.z = 0.0f;
                o->acc.x = -0.00699999975f;
                o->acc.y = 0.00499999989f;
                o->acc.z = 0.0f;
                o->f09++;
            }
            break;
        case 3:
            o->part[2]->scale.x += o->vel.x;
            o->part[2]->scale.y += o->vel.y;
            o->part[2]->scale.z += o->vel.z;
            obj_apply_accel(o);
            if (--o->fec <= 0) {
                o->part[2]->scale.x = 3.29999995f;
                o->part[2]->scale.y = 2.5f;
                o->f09++;
            }
            break;
        default:
            if (g_game_state.st[1] != 6) {
                o->f08++;
            }
            break;
        }
        o->part[0]->rot.y += -182;
        {
            float a = -o->pos.z + 640.0f;
            float b = -o->pos.y + 0.0f;
            ang = math_atan2_angle16(a, b);
        }
        o->part[1]->pos.y = math_cos_angle16(ang) * 40.0f;
        o->part[1]->pos.z = math_sin_angle16(ang) * 40.0f;
        o->part[1]->active = ((o->ff2 & 2) == 0) ? 1 : 0;
        switch (o->ff2 % 8) {
        case 0:
            o->part[1]->scale.x = 0.199999988f;
            o->part[1]->scale.y = 0.199999988f;
            break;
        case 1:
        case 7:
            o->part[1]->scale.x = 0.212499991f;
            o->part[1]->scale.y = 0.212499991f;
            break;
        case 2:
        case 6:
            o->part[1]->scale.x = 0.224999994f;
            o->part[1]->scale.y = 0.224999994f;
            break;
        case 3:
        case 5:
            o->part[1]->scale.x = 0.237499997f;
            o->part[1]->scale.y = 0.237499997f;
            break;
        case 4:
            o->part[1]->scale.x = 0.25f;
            o->part[1]->scale.y = 0.25f;
            break;
        }
        o->ff2++;
        break;
    default:
        obj_destroy((GameObject *)o);
        break;
    }
}

void ending_obj_update_t09(register Obj *o)
{
    int idx;

    switch (o->f08) {
    case 0:
        o->pos.x = (float)(RAND255() % 256) + -128.0f;
        o->pos.y = 168.0f;
        o->pos.z = -14.3099995f;
        o->fee = (short)(RAND255() % 512) - 256;
        o->ff0 = (short)(RAND255() % 512) - 256;
        o->ff2 = (short)(RAND255() % 512) - 256;
        idx = RAND255() % 16;
        o->vel.x = k_ending_obj_update_t09_vel[idx].x;
        o->vel.y = k_ending_obj_update_t09_vel[idx].y;
        o->vel.z = 0.0f;
        if (RAND255() % 2) {
            o->vel.x *= -1.0f;
        }
        idx = RAND255() % 16;
        o->scale.x = k_ending_obj_update_t09_scale[o->kind][idx].x;
        o->scale.y = k_ending_obj_update_t09_scale[o->kind][idx].y;
        o->scale.z = k_ending_obj_update_t09_scale[o->kind][idx].y;
        o->fec = 120;
        o->f08++;
    case 1:
        obj_apply_velocity(o);
        o->rot.x += o->fee;
        o->rot.y += o->ff0;
        o->rot.z += o->ff2;
        o->rot.x &= 0xffff;
        o->rot.y &= 0xffff;
        o->rot.z &= 0xffff;
        o->alpha = g_c60;
        if (--o->fec == 0 || g_game_state.f14[0] != 0 || g_game_state.f14[1] != 0) {
            o->f08++;
        }
        break;
    default:
        obj_destroy((GameObject *)o);
        break;
    }
}

void ending_obj_update_t0c(Obj *o)
{
    int idx;

    switch (o->f08) {
    case 0:
        idx = RAND255() % 16;
        o->pos.x = (float)((RAND255() % 240) << 1) + -240.0f;
        o->pos.y = 208.0f;
        o->pos.z = k_ending_obj_update_t0c_pos[idx].x + -24.3599911f;
        o->vel.z = 0.0f;
        o->vel.y = k_ending_obj_update_t0c_pos[idx].y;
        o->vel.z = 0.0f;
        o->scale.x = k_ending_obj_update_t0c_scale[idx].x;
        o->scale.y = k_ending_obj_update_t0c_scale[idx].y;
        o->scale.z = 1.0f;
        o->rot.z = (RAND255() % 10) << 10;
        o->fec = 120;
        o->f08++;
    case 1:
        o->pos.x -= g_ending_shake_prev_x;
        o->pos.y -= g_ending_shake_prev_y;
        o->pos.x += g_ending_shake_x;
        o->pos.y += g_ending_shake_y;
        obj_apply_velocity(o);
        if (o->pos.y < -120.0f) {
            o->f08 = 2;
        }
        o->alpha = g_c60;
        if (--o->fec == 0 || g_game_state.f14[1] != 0) {
            o->f08 = 2;
        }
        break;
    default:
        obj_destroy((GameObject *)o);
        break;
    }
}

void ending_obj_update_t0d(Obj *o)
{
    int idx;

    switch (o->f08) {
    case 0:
        idx = RAND255() % 16;
        o->pos.x = (float)(RAND255() % 90) + -35.0f;
        o->pos.y = (float)(RAND255() % 30) + 58.0f;
        o->pos.z = -14.3099995f;
        o->vel.x = 0.0f;
        o->vel.y = -0.75f;
        o->vel.z = 0.0f;
        o->scale.x = k_ending_obj_update_t0d_scale[idx].x;
        o->scale.y = k_ending_obj_update_t0d_scale[idx].y;
        o->scale.z = 1.0f;
        o->alpha = 1.0f;
        o->fec = 40;
        o->f08++;
    case 1:
        obj_apply_velocity(o);
        if (g_c60 != 1.0f) {
            o->alpha = g_c60;
        } else {
            if (o->alpha >= 0.0f) {
                o->alpha -= 0.0249999985f;
                if (o->alpha < 0.0f) {
                    o->alpha = 0.0f;
                }
            }
        }
        o->rot.z += 2048;
        o->rot.z &= 0xffff;
        if (o->pos.y < -100.0f) {
            o->f08 = 2;
        }
        if (--o->fec == 0 || g_game_state.f14[1] != 0) {
            o->f08 = 2;
        }
        break;
    default:
        obj_destroy((GameObject *)o);
        break;
    }
}

void ending_obj_update_t0a(Obj *o)
{
    switch (o->f08) {
    case 0:
        o->fec = 1;
        o->f08++;
    case 1:
        if (--o->fec == 0) {
            float f255 = 255.0f;
            switch (o->kind) {
            case 0:
                ending_spawn_obj_typed_b(9, 0,
                                         (((unsigned int)(math_rand_float() * f255)) % 2) ? 7 : 8);
                o->fec = ((unsigned int)(math_rand_float() * f255)) % 4 + 3;
                break;
            case 1:
                ending_spawn_obj_typed_b(9, 1, 8);
                o->fec = ((unsigned int)(math_rand_float() * f255)) % 4 + 10;
                break;
            case 2:
                ending_spawn_obj_typed_b(9, 1, 5);
                o->fec = ((unsigned int)(math_rand_float() * f255)) % 4 + 10;
                break;
            case 3:
                ending_spawn_obj_typed_b(12, 0, 4);
                o->fec = ((unsigned int)(math_rand_float() * f255)) % 4 + 8;
                break;
            case 4:
                ending_spawn_obj_typed_b(13, 0, 8);
                o->fec = ((unsigned int)(math_rand_float() * f255)) % 4 + 10;
                break;
            }
        }
        if (g_endflag.f0a != 0 || g_endflag.f0c != 0) {
            o->f08++;
        }
        break;
    default:
        obj_destroy((GameObject *)o);
        break;
    }
}

void ending_obj_update_t0b(Obj *o)
{
    switch (o->f08) {
    case 0:
        o->fec = 0;
        o->fee = 0;
        o->f08++;
    case 1:
        g_ending_shake_prev_x = g_ending_shake_x;
        g_ending_shake_prev_y = g_ending_shake_y;
        if (o->fee == 0) {
            switch (o->kind) {
            case 0:
                g_ending_shake_x = k_ending_shake_table_a[o->fec].x;
                g_ending_shake_y = k_ending_shake_table_a[o->fec].y;
                o->fec++;
                o->fec &= 15;
                break;
            case 1:
                g_ending_shake_x = k_ending_shake_table_b[o->fec].x;
                g_ending_shake_y = k_ending_shake_table_b[o->fec].y;
                o->fec++;
                o->fec &= 1;
                if (o->fec) {
                    o->fee = ((unsigned int)(math_rand_float() * 255.0f)) % 30 + 30;
                } else {
                    o->fee = ((unsigned int)(math_rand_float() * 255.0f)) % 3 + 2;
                }
                break;
            }
        } else {
            o->fee--;
            if (0U)
                g_ending_shake_y = 0;
        }
        if (g_endflag.f0a != 0 || g_endflag.f0c != 0) {
            o->f08++;
            g_ending_shake_x = g_ending_shake_y = g_ending_shake_prev_x = g_ending_shake_prev_y = 0.0f;
        }
        break;
    default:
        obj_destroy((GameObject *)o);
        break;
    }
}

void ending_obj_update_t0e(Obj *o)
{
    switch (o->f08) {
    case 0:
        o->vel.x = 127.0f;
        o->fee = g_ending_t0e_phase;
        o->f08++;
    case 1:
        o->vel.x -= 127.0f / (float)o->kind;
        if (o->vel.x <= 0.0f) {
            o->vel.x = 0.0f;
        }
        o->fec = (short)o->vel.x;
        bgm_set_volume(0, o->fec);
        if (o->fee != g_ending_t0e_phase || o->fec == 0) {
            o->f08++;
        }
        break;
    default:
        obj_destroy((GameObject *)o);
        break;
    }
}

void ending_spawn_obj_typed(signed char id, signed char use_a, signed char model, signed char kind)
{
    Obj *o;

    if ((o = (Obj *)obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->id = id;
        o->kind = kind;
        o->visible = 1;
        o->flags = 0x61f;
        o->prio = 1;
        o->update = g_ending_obj_update_tab[o->id];
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->vel.x = o->vel.y = o->vel.z = 0.0f;
        o->acc.x = o->acc.y = o->acc.z = 0.0f;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->alpha = 1.0f;
        o->tint.x = o->tint.y = o->tint.z = 1.0f;
        o->part[0]->active = 1;
        o->part[0]->flags = 31;
        if (use_a) {
            obj_part_set_model(o->part[0], g_res_ending, model);
        } else {
            obj_part_set_model(o->part[0], ((char *)&g_res_ending_b), model);
        }
    }
}

void ending_spawn_obj_t02(signed char kind)
{
    Obj *o;

    if ((o = (Obj *)obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->id = 2;
        o->kind = kind;
        o->visible = 1;
        o->flags = 0x41f;
        o->prio = 1;
        o->update = g_ending_obj_update_tab[o->id];
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
        obj_part_set_model(o->part[0], ((char *)&g_res_ending_b), 1);
    }
}

void ending_spawn_obj_t03(signed char kind)
{
    Obj *o;
    int i;
    signed char *tbl;

    g_ending_t03_obj = 0;
    if ((o = (Obj *)obj_create(5, 1, 6, 0)) != 0) {
        o->active = 1;
        o->id = 3;
        o->kind = kind;
        o->visible = 1;
        o->flags = 15;
        o->prio = 1;
        o->update = g_ending_obj_update_tab[o->id];
        o->rot.x = o->rot.y = o->rot.z = 0;
        if (kind != 5) {
            tbl = k_ending_t03_kinds_a;
        } else {
            tbl = k_ending_t03_kinds_b;
        }
        for (i = 0; i < 6; i++) {
            o->part[i]->active = 1;
            o->part[i]->flags = 15;
            obj_part_set_model(o->part[i], ((char *)&g_res_ending_b), *tbl++);
        }
        g_ending_t03_obj = o;
    }
}

void ending_spawn_obj_t05(signed char kind)
{
    Obj *o;
    int i;

    if ((o = (Obj *)obj_create(5, 1, 2, 0)) != 0) {
        o->active = 1;
        o->id = 5;
        o->kind = kind;
        o->visible = 1;
        o->flags = 15;
        o->prio = 1;
        o->update = g_ending_obj_update_tab[o->id];
        o->rot.x = o->rot.y = o->rot.z = 0;
        for (i = 0; i < 2; i++) {
            o->part[i]->active = 1;
            o->part[i]->flags = 0x41f;
            obj_part_set_model(o->part[i], ((char *)&g_res_ending_b), k_ending_t05_part_models[i]);
        }
    }
}

void ending_spawn_obj_t04(signed char kind)
{
    Obj *o;

    if ((o = (Obj *)obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->id = 4;
        o->kind = kind;
        o->visible = 1;
        o->flags = 0x61f;
        o->prio = 1;
        o->update = g_ending_obj_update_tab[o->id];
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
        obj_part_set_model(o->part[0], ((char *)&g_res_ending_b), 11);
    }
}

void ending_spawn_obj_t06(signed char kind)
{
    Obj *o;

    if ((o = (Obj *)obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->id = 6;
        o->kind = kind;
        o->visible = 1;
        o->flags = 0x60f;
        o->prio = 1;
        o->update = g_ending_obj_update_tab[o->id];
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
        obj_part_set_model(o->part[0], ((char *)&g_res_ending_b), 3);
    }
}

void ending_spawn_obj_t07(void)
{
    Obj *o;

    if ((o = (Obj *)obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->id = 7;
        o->visible = 1;
        o->flags = 0x21f;
        o->prio = 1;
        o->update = g_ending_obj_update_tab[o->id];
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
        obj_part_set_model(o->part[0], ((char *)&g_res_ending_b), 20);
    }
}

void ending_spawn_obj_t08(void)
{
    Obj *o;
    int i;

    if ((o = (Obj *)obj_create(5, 1, 3, 0)) != 0) {
        o->active = 1;
        o->id = 8;
        o->visible = 1;
        o->flags = 15;
        o->prio = 1;
        o->update = g_ending_obj_update_tab[o->id];
        o->rot.x = o->rot.y = o->rot.z = 0;
        for (i = 0; i < 3; i++) {
            o->part[i]->active = 1;
            o->part[i]->flags = 0x1f;
            obj_part_set_model(o->part[i], ((char *)&g_res_ending_b), k_ending_t08_part_models[i]);
        }
    }
}

void ending_spawn_obj_typed_b(signed char id, signed char kind, signed char model)
{
    Obj *o;
    int i;

    if ((o = (Obj *)obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->id = id;
        o->kind = kind;
        o->visible = 1;
        o->flags = 0x41f;
        o->prio = 1;
        o->update = g_ending_obj_update_tab[o->id];
        o->rot.x = o->rot.y = o->rot.z = 0;
        for (i = 0; i < 1; i++) {
            o->part[i]->active = 1;
            o->part[i]->flags = 15;
            obj_part_set_model(o->part[i], g_res_ending, model);
        }
    }
}

void ending_spawn_obj_t0a(signed char kind)
{
    Obj *o;

    if ((o = (Obj *)obj_create(5, 1, 0, 0)) != 0) {
        o->active = 1;
        o->id = 10;
        o->kind = kind;
        o->update = g_ending_obj_update_tab[o->id];
    }
}

void ending_spawn_obj_t0b(signed char kind)
{
    Obj *o;

    if ((o = (Obj *)obj_create(5, 1, 0, 0)) != 0) {
        o->active = 1;
        o->id = 11;
        o->kind = kind;
        o->update = g_ending_obj_update_tab[o->id];
    }
}

void ending_spawn_obj_t0e(signed char kind)
{
    Obj *o;

    if ((o = (Obj *)obj_create(5, 1, 0, 0)) != 0) {
        o->active = 1;
        o->id = 14;
        o->kind = kind;
        o->update = g_ending_obj_update_tab[o->id];
    }
}

int ending_exec_command(EndCmd *c)
{
    int ret = 0;

    switch (c->op) {
    case 240:
        game_reset_objects();
        g_ending_shake_x = g_ending_shake_y = g_ending_shake_prev_x = g_ending_shake_prev_y = 0.0f;
        break;
    case 252:
        g_game_state.f1a[0] = 1;
        break;
    case 253:
        g_game_state.f1a[0] = 0;
        break;
    case 241:
        g_game_state.f14[1] = 1;
        break;
    case 242:
        g_game_state.f14[0] = 1;
        break;
    case 245:
        g_ending_t0e_phase = c->a;
        bgm_play_by_index(g_ending_t0e_phase);
        break;
    case 246:
        snd_play_ending_se(c->a);
        break;
    case 247:
        snd_play_ending_voice(g_game_state.f55, c->a);
        break;
    case 248:
        ending_spawn_obj_t0e(c->a);
        break;
    case 255:
        g_game_state.st[3]++;
        ret = 1;
        break;
    case 249:
        g_game_state.st[1] = c->a;
        if (c->a == 6) {
            ending_spawn_obj_t08();
        } else if (c->a != 4 || g_ending_skip_kind4 == 0) {
            ending_spawn_obj_t03(c->a);
        }
        break;
    case 2:
        ending_spawn_obj_t02(0);
        break;
    case 6:
        ending_spawn_obj_t06(c->a);
        break;
    case 3:
        ending_spawn_obj_t03(c->a);
        break;
    case 4:
        ending_spawn_obj_t04(0);
        break;
    case 10:
        ending_spawn_obj_t0a(c->a);
        break;
    case 11:
        ending_spawn_obj_t0b(c->a);
        break;
    case 1:
        g_game_state.f18 = 0;
        if (g_region_variant == 0) {
            ending_spawn_obj_typed(c->op, c->a, c->b, 0);
        } else {
            ending_spawn_obj_typed(c->op, c->a, c->b + k_ending_obj_kinds_by_variant[g_game_state.f55], 0);
        }
        break;
    case 251:
    case 254:
        break;
    default:
        ending_spawn_obj_typed(c->op, c->a, c->b, c->c);
        break;
    }
    return ret;
}

void ending_script_update(EndCmd *c)
{
    int r = 0;
    short *wait;

    c += g_ending_script_pos;
    if (g_game_state.f1a[0] && g_game_state.f1c[0]) {
        while (c->op != 255 && c->op != 251) {
            c++;
            g_ending_script_pos++;
        }
        g_game_state.f0a[0] = g_game_state.f1c[0] = 0;
    }
    while (*(wait = &g_game_state.f0a[0]) == 0) {
        *wait = c->wait;
        switch (c->cond) {
        case 1:
            if (g_game_work.f28 == 0) {
                r = ending_exec_command(c);
            }
            break;
        case 2:
            if (g_game_work.f28 == 1) {
                r = ending_exec_command(c);
            }
            break;
        case 3:
            if (g_game_work.f28 != 0) {
                r = ending_exec_command(c);
            }
            break;
        case 4:
            if (g_game_work.f28 != 1) {
                r = ending_exec_command(c);
            }
            break;
        default:
            r = ending_exec_command(c);
            break;
        }
        if (r) {
            break;
        }
        c++;
        g_ending_script_pos++;
    }
}

void ending_state_run_script(void)
{
    switch (g_game_state.st[3]) {
    case 0:
        g_game_state.st[3]++;
    case 1:
        ending_script_update(g_ending_event_script_tab[g_game_state.f55]);
        break;
    default:
        g_game_state.st[0]++;
        break;
    }
}

void ending_show_mail_screen(void)
{
    UiSprite spr;
    register unsigned int q;
    int n;

    switch (g_game_state.st[3]) {
    case 0:
        g_game_state.st[3]++;
        g_game_state.f0a[0] = 600;
    case 1:
        if (g_game_state.f0a[0] == 0) {
            g_game_state.st[3]++;
        }
        ui_draw_text_stub(k_ending_mail_text[0], 104.0f, 440.0f, 1, 1.0f, 1.0f);
        spr.x = 0.0f;
        spr.y = 0.0f;
        spr.z = 8.0f;
        q = spr.rot = 0;
        spr.alpha = 1.0f;
        spr.layer = 0x1005;
        spr.scale_x = spr.scale_y = 1.25f;
        ui_sprite_queue_add(&spr, k_ending_mail_textures, q, q, q, q);
        break;
    default:
        g_game_state.st[0]++;
        break;
    }
}

void ending_main(void)
{
    FadeColor *fade;
    short *timer;
    signed char *step;

    if (g_game_work.f12b) {
        return;
    }
    if (g_game_work.f12e) {
        return;
    }
    switch (g_game_state.st[0]) {
    case 0:
        g_game_state.st[0]++;
        g_game_state.st[1] = 0;
        g_game_state.st[2] = 0;
        g_game_state.st[3] = 0;
        if (g_game_state.f47) {
            g_ending_char_index = g_game_state.f47 - 1;
        } else {
            g_ending_char_index = 0;
        }
        g_ending_frame_count = 0;
        g_ending_script_pos = 0;
        g_ending_t0e_phase = 0;
        g_game_state.f0a[0] = 0;
        g_game_state.f1c[0] = 0;
        g_game_state.f1a[0] = 0;
        g_game_state.f18 = 0;
        g_game_state.f14[1] = 0;
        g_game_state.f14[0] = 0;
        g_ending_fade_alpha = g_ending_shake_x = g_ending_shake_y = g_ending_shake_prev_x = g_ending_shake_prev_y = 0.0f;
        game_reset_objects();
        bgm_stop_streams();
        cam_force_mode(28, 0, 240);
        fxslot_setup_scene_lights(3, 0);
        fade = &g_screen_fade_rgb;
        fade->r = fade->g = fade->b = 0;
        res_switch_scene(9);
        res_load_ending_sound_banks(g_game_state.f55);
        g_game_state.f56 = (g_game_state.f55, 0);
    case 1:
        if (g_game_state.f14[1]) {
            g_game_state.f14[1]--;
        }
        if (g_game_state.f14[0]) {
            g_game_state.f14[0]--;
        }
        if (g_pad_state[g_ending_char_index].pressed & 8) {
            g_game_state.f1c[0] = 1;
        }
        switch (g_game_state.st[1]) {
        case 0:
            switch (g_game_state.f55) {
            case 0:
                ending_state_run_script();
                break;
            case 1:
                ending_state_run_script();
                break;
            case 2:
                ending_state_run_script();
                break;
            case 3:
                ending_state_run_script();
                break;
            case 4:
                ending_state_run_script();
                break;
            case 5:
                ending_state_run_script();
                break;
            case 6:
                ending_state_run_script();
                break;
            case 7:
                ending_state_run_script();
                break;
            case 8:
                ending_state_run_script();
                break;
            case 9:
                ending_state_run_script();
                break;
            case 10:
                ending_show_mail_screen();
                break;
            }
            timer = &g_game_state.f0a[0];
            if (*timer > 0) {
                (*timer)--;
            }
            if (++g_ending_frame_count >= 0x7fff) {
                g_game_state.st[3] = 2;
            }
            break;
        case 1:
            switch (g_game_state.st[2]) {
            case 0:
                g_ending_fade_alpha = 0.0f;
                g_game_state.f0c = 20;
                g_game_state.st[2]++;
            case 1:
                if (--g_game_state.f0c < 0) {
                    g_game_state.st[2]++;
                }
                break;
            case 2:
                g_ending_fade_alpha += 0.099999994f;
                if (g_ending_fade_alpha >= 1.0f) {
                    g_ending_fade_alpha = 1.0f;
                    g_game_state.st[1] = 0;
                    g_game_state.st[2] = 0;
                }
                break;
            }
            break;
        case 2:
            switch (g_game_state.st[2]) {
            case 0:
                g_ending_fade_alpha = 1.0f;
                g_game_state.st[2]++;
            case 1:
                g_ending_fade_alpha += -0.099999994f;
                if (g_ending_fade_alpha <= 0.0f) {
                    g_ending_fade_alpha = 0.0f;
                    g_game_state.f0c = 20;
                    g_game_state.st[2]++;
                }
                break;
            case 2:
                if (--g_game_state.f0c < 0) {
                    g_game_state.st[1] = 0;
                    g_game_state.st[2] = 0;
                }
                break;
            }
            break;
        case 3:
            switch (g_game_state.st[2]) {
            case 0:
                g_ending_fade_alpha = 0.0f;
                g_game_state.f0c = 30;
                ending_spawn_obj_t05(0);
                g_game_state.st[2]++;
            case 1:
                if (--g_game_state.f0c < 0) {
                    g_game_state.st[1] = 0;
                    g_game_state.st[2] = 0;
                }
            }
            break;
        case 4:
            switch (g_game_state.st[2]) {
            case 0:
                g_ending_fade_alpha = 1.0f;
                snd_stop_all_ports();
                g_game_state.f0c = 60;
                g_game_state.st[2]++;
            case 1:
                if (--g_game_state.f0c < 0 || g_game_state.f1c[0]) {
                    if (g_game_work.f13e) {
                        g_game_state.st[0]++;
                    }
                    g_game_state.st[1] = 0;
                    g_game_state.st[2] = 0;
                }
                break;
            }
            break;
        case 5:
            switch (g_game_state.st[2]) {
            case 0:
                g_ending_fade_alpha = 0.0f;
                g_game_state.f0c = 140;
                g_game_state.st[2]++;
            case 1:
                if (g_game_state.f0c == 120) {
                    ending_spawn_obj_t07();
                }
                if (--g_game_state.f0c < 0 || g_game_state.f1c[0]) {
                    g_game_state.st[1] = 0;
                    g_game_state.st[2] = 0;
                }
                break;
            }
            break;
        case 6:
            switch (g_game_state.st[2]) {
            case 0:
                g_ending_fade_alpha = 0.0f;
                g_game_state.f0c = 30;
                g_game_state.st[2]++;
            case 1:
                if (--g_game_state.f0c < 0 || g_game_state.f1c[0]) {
                    g_game_state.f0c = 60;
                    g_game_state.st[2]++;
                }
                break;
            case 2:
                if (--g_game_state.f0c < 0 || g_game_state.f1c[0]) {
                    g_game_state.st[1] = 0;
                    g_game_state.st[2] = 0;
                    fade = &g_screen_fade_rgb;
                    fade->r = fade->g = fade->b = -1;
                }
                break;
            }
            break;
        case 7:
            switch (g_game_state.st[2]) {
            case 0:
                g_ending_fade_alpha = 0.0f;
                g_game_state.f0c = 120;
                if (g_game_work.f22 || g_game_work.f13e) {
                    g_game_state.f0c = 0;
                }
                g_game_state.st[2]++;
            case 1:
                if (--g_game_state.f0c < 0) {
                    g_game_state.st[1] = 0;
                    g_game_state.st[2] = 0;
                }
                break;
            }
            break;
        }
        break;
    default:
        if (g_game_work.f22 != 0) {
            g_game_state.st[0] = 0;
        } else if (g_game_work.f13e) {
            g_game_work.f13e++;
        } else {
            if (0U) {
                g_game_work.f13e++;
            }
            step = &g_game_work.st[0];
            *step = g_game_state.f55 == 10 ? 6 : 9;
            g_game_work.st[1] = g_game_work.st[2] = 0;
        }
        break;
    }
    obj_tick_class(5);
    obj_update_matrices_class(5);
}

void testmode_ending_viewer_update(void)
{
    switch (g_debug_scene_step[0]) {
    case 0:
        g_debug_scene_step[0]++;
        g_game_state.st[0] = 0;
        g_game_state.st[1] = 0;
        g_game_state.st[2] = 0;
        g_game_state.st[3] = 0;
        g_game_state.f55 = 0;
        g_screen_fade_rgb.r = g_screen_fade_rgb.g = g_screen_fade_rgb.b = 0;
    case 1:
        dbg_set_cursor_cell(20, 10);
        dbg_printf(k_txt_select_ending);
        if (g_pad_state[0].pressed & 64) {
            if (--g_game_state.f55 < 0) {
                g_game_state.f55 = 10;
            }
        } else if (g_pad_state[0].pressed & 128) {
            if (++g_game_state.f55 > 10) {
                g_game_state.f55 = 0;
            }
        }
        dbg_set_cursor_cell(20, 12);
        if (g_game_state.f55 == 10) {
            dbg_printf(k_txt_loca);
        } else {
            dbg_printf(k_fmt_pl_d, g_game_state.f55);
        }
        if (g_pad_state[0].pressed & 4) {
            g_debug_scene_step[0]++;
            g_game_state.f47 = 0;
        }
        break;
    case 2:
        ending_main();
        game_draw_frame();
        break;
    }
    cam_update_view_matrices();
    testmode_check_exit_combo();
    testmode_ending_check_exit();
}

void obj_apply_accel(Obj *o)
{
    o->vel.x += o->acc.x;
    o->vel.y += o->acc.y;
    o->vel.z += o->acc.z;
}

void obj_apply_velocity(Obj *o)
{
    o->pos.x += o->vel.x;
    o->pos.y += o->vel.y;
    o->pos.z += o->vel.z;
}

void obj_child_color_a_step(Obj *o)
{
    o->part[0]->pos.x += o->part[0]->vel.x;
    o->part[0]->pos.y += o->part[0]->vel.y;
    o->part[0]->pos.z += o->part[0]->vel.z;
}

void obj_apply_scale_rate(Obj *o)
{
    o->scale.x += o->vel.x;
    o->scale.y += o->vel.y;
    o->scale.z += o->vel.z;
}

void obj_child_color_b_step(Obj *o)
{
    o->part[0]->scale.x += o->part[0]->vel.x;
    o->part[0]->scale.y += o->part[0]->vel.y;
    o->part[0]->scale.z += o->part[0]->vel.z;
}

void testmode_ending_check_exit(void)
{
    if (((g_pad_state[0].pressed & 8) && (g_pad_state[0].held & 2)) ||
        ((g_pad_state[0].pressed & 2) && (g_pad_state[0].held & 8))) {
        g_debug_scene_step[0] = 1;
        g_game_state.st[0] = 0;
        g_game_state.st[1] = 0;
        g_game_state.st[2] = 0;
        g_game_state.st[3] = 0;
        bgm_stop_streams();
    }
}
