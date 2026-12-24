/* @unit 0c0128a0-0c0158d8 @bss 0c361c58-0c361c5d @fill 00 -extra=a=400 */
/* Character endings: a script interpreter, its fifteen object types and the ending's state
 * machine */

#define OWN_g_game_state
#define OWN_g_game_work
#define OWN_g_pad_state
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

/* Picture script: what a line sets */
#define SCRIPT_POS 0
#define SCRIPT_VEL 1
#define SCRIPT_SCALE 2
#define SCRIPT_ACC 3
#define SCRIPT_ROT_X 4
#define SCRIPT_ROT_Y 5
#define SCRIPT_ROT_Z 6
#define SCRIPT_PART_POS 16
#define SCRIPT_PART_VEL 17
#define SCRIPT_PART_SCALE 18
#define SCRIPT_PART_ROT_X 20
#define SCRIPT_PART_ROT_Y 21
#define SCRIPT_PART_ROT_Z 22
#define SCRIPT_TINT 23
#define SCRIPT_ALPHA 24
#define SCRIPT_NO_SHAKE 25
#define SCRIPT_VISIBLE 32
#define SCRIPT_BGM 244
#define SCRIPT_SE 245
#define SCRIPT_END 255

/* Picture script: how the picture moves meanwhile */
#define MOVE_STRAIGHT 0
#define MOVE_SCALE 1
#define MOVE_FADE_COLOR 2
#define MOVE_ALPHA 3
#define MOVE_PART_ALPHA 4
#define MOVE_JITTER_A 5
#define MOVE_JITTER_B 6
#define MOVE_JITTER_C 7
#define MOVE_SCALE_SPIN 99

/* Ending script commands; the smaller numbers spawn an object of that type */
#define CMD_RESET 240
#define CMD_CLEAR_1 241
#define CMD_CLEAR_0 242
#define CMD_BGM 245
#define CMD_SE 246
#define CMD_VOICE 247
#define CMD_SPAWN_T0E 248
#define CMD_SET_PHASE 249
#define CMD_SKIP_STOP 251
#define CMD_ALLOW_SKIP 252
#define CMD_FORBID_SKIP 253
#define CMD_END 255

/* Ending script: regions a command runs in */
#define COND_REGION_0 1
#define COND_REGION_1 2
#define COND_NOT_REGION_0 3
#define COND_NOT_REGION_1 4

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
    signed char state;
    signed char sub;
    signed char f0a;
    signed char step2;
    signed char no_shake;
    signed char script_pos;
    signed char script_op;
    signed char script_mode;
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
    short timer;
    short count_a;
    short count_b;
    short count_c;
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
    short script_wait[1];
    short phase_timer;
    char p0e[0x14 - 0x0e];
    short clear[2];
    short backdrop_on;
    short skip_allowed[1];
    short skip_pressed[1];
    char p1e[0x47 - 0x1e];
    signed char vs_kind;
    char p48[0x55 - 0x48];
    signed char ending;
    unsigned char f56;
} GameStateView;

typedef struct {
    char pad0[0x0a];
    short clear_pictures;
    short clear_all;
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
    signed char test_mode;
    char p23[0x28 - 0x23];
    unsigned char region;
    char p29[0x12b - 0x29];
    signed char debug_pause;
    char p12c[2];
    signed char slow_count;
    char p12f[0x13e - 0x12f];
    signed char viewer_step;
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

#define RAND255() ((unsigned int)(math_rand_float() * RAND_SPAN))

/* Runs the object's script commands until one of them asks for a wait. The commands set its
   position, velocity, size, angle, colour or visibility, those of its first part, or start music
   and sounds; 255 ends the script. */
void ending_obj_run_script(Obj *obj)
{
    EndScript *script;
    int done = 0;

    script = g_ending_script_tab[obj->kind];
    script += obj->script_pos;
    do {
        obj->count_a = script->wait;
        obj->script_op = script->op;
        obj->script_mode = script->mode;
        switch (script->op) {
        case SCRIPT_END:
            obj->sub++;
            done = 1;
            break;
        case SCRIPT_POS:
            obj->pos.x = script->x;
            obj->pos.y = script->y;
            obj->pos.z = script->z;
            break;
        case SCRIPT_VEL:
            obj->vel.x = script->x;
            obj->vel.y = script->y;
            obj->vel.z = script->z;
            break;
        case SCRIPT_SCALE:
            obj->scale.x = script->x;
            obj->scale.y = script->y;
            obj->scale.z = script->z;
            break;
        case SCRIPT_ACC:
            obj->acc.x = script->x;
            obj->acc.y = script->y;
            obj->acc.z = script->z;
            break;
        case SCRIPT_ROT_X:
            obj->rot.x = script->val;
            break;
        case SCRIPT_ROT_Y:
            obj->rot.y = script->val;
            break;
        case SCRIPT_ROT_Z:
            obj->rot.z = script->val;
            break;
        case SCRIPT_PART_POS:
            obj->part[0]->pos.x = script->x;
            obj->part[0]->pos.y = script->y;
            obj->part[0]->pos.z = script->z;
            break;
        case SCRIPT_PART_VEL:
            obj->part[0]->vel.x = script->x;
            obj->part[0]->vel.y = script->y;
            obj->part[0]->vel.z = script->z;
            break;
        case SCRIPT_PART_SCALE:
            obj->part[0]->scale.x = script->x;
            obj->part[0]->scale.y = script->y;
            obj->part[0]->scale.z = script->z;
            break;
        case SCRIPT_PART_ROT_X:
            obj->part[0]->rot.x = script->val;
            break;
        case SCRIPT_PART_ROT_Y:
            obj->part[0]->rot.y = script->val;
            break;
        case SCRIPT_PART_ROT_Z:
            obj->part[0]->rot.z = script->val;
            break;
        case SCRIPT_TINT:
            obj->tint.x = script->x;
            obj->tint.y = script->y;
            obj->tint.z = script->z;
            break;
        case SCRIPT_ALPHA:
            obj->alpha = script->x;
            break;
        case SCRIPT_NO_SHAKE:
            obj->no_shake = script->val;
            break;
        case SCRIPT_BGM:
            bgm_play_by_index(script->val);
            break;
        case SCRIPT_SE:
            snd_play_ending_se(script->val);
            break;
        case SCRIPT_VISIBLE:
            obj->visible = script->val;
            break;
        }
        if (done) {
            break;
        }
        obj->script_pos++;
        script++;
    } while (obj->count_a == 0);
}

/* Runs a picture driven by an ending script. It follows the screen shake unless no_shake is set,
   runs the next commands when the wait is over, and moves by script_mode: straight, scaling,
   fading or with one of three jitter tables. It ends when the script clears the pictures. */
void ending_obj_update_t00(Obj *obj)
{
    switch (obj->state) {
    case 0:
        obj->timer = 0;
        obj->count_a = 0;
        obj->state++;
        obj->script_pos = 0;
        obj->no_shake = 0;
        obj->step2 = 0;
    case 1:
        if (g_endflag.clear_pictures != 0 || g_endflag.clear_all != 0) {
            obj->state = 2;
            obj->script_mode = MOVE_STRAIGHT;
            break;
        }
        if (obj->no_shake == 0) {
            obj->pos.x -= g_ending_shake_prev_x;
            obj->pos.y -= g_ending_shake_prev_y;
            obj->pos.x += g_ending_shake_x;
            obj->pos.y += g_ending_shake_y;
        }
        switch (obj->sub) {
        case 0:
            if (obj->count_a == 0) {
                ending_obj_run_script(obj);
            } else {
                obj->count_a--;
            }
            break;
        case 1:
            break;
        }
        switch (obj->script_mode) {
        case MOVE_STRAIGHT:
            obj_apply_velocity(obj);
            obj_apply_accel(obj);
            break;
        case MOVE_SCALE:
            obj_apply_scale_rate(obj);
            obj_apply_accel(obj);
            break;
        case MOVE_FADE_COLOR:
            obj_apply_velocity(obj);
            obj_apply_accel(obj);
            obj_child_color_b_step(obj);
            break;
        case MOVE_ALPHA:
            obj->alpha += obj->vel.x;
            obj_apply_accel(obj);
            break;
        case MOVE_PART_ALPHA:
            obj_child_color_a_step(obj);
            obj_apply_accel(obj);
            break;
        case MOVE_JITTER_A: {
            int i;
            obj_apply_velocity(obj);
            obj_apply_accel(obj);
            i = obj->step2;
            obj->pos.x += ending_jitter_a[i].x;
            obj->pos.y += ending_jitter_a[i].y;
            obj->step2++;
            obj->step2 = obj->step2 % 17;
            break;
        }
        case MOVE_JITTER_B: {
            int i;
            obj_apply_velocity(obj);
            obj_apply_accel(obj);
            i = obj->step2;
            obj->pos.x += ending_jitter_b[i].x;
            obj->pos.y += ending_jitter_b[i].y;
            obj->step2++;
            obj->step2 = obj->step2 % 35;
            break;
        }
        case MOVE_JITTER_C: {
            int i;
            obj_apply_velocity(obj);
            obj_apply_accel(obj);
            i = obj->step2;
            obj->pos.x += ending_jitter_c[i].x;
            obj->pos.y += ending_jitter_c[i].y;
            obj->step2++;
            obj->step2 = obj->step2 % 35;
            break;
        }
        case MOVE_SCALE_SPIN:
            obj_apply_scale_rate(obj);
            obj_apply_accel(obj);
            obj->rot.z += -910;
            obj->rot.z &= 0xffff;
            break;
        }
        if (obj->script_mode != MOVE_ALPHA || g_c60 != 1.0f) {
            obj->alpha = g_c60;
        }
        obj->timer++;
        break;
    default:
        obj_destroy((GameObject *)obj);
        break;
    }
}

void ending_obj_update_t01(Obj *obj)
{
    switch (obj->state) {
    case 0:
        g_game_state.backdrop_on = 1;
        obj->pos.x = -256.0f;
        obj->pos.y = -112.0f;
        obj->pos.z = -0.099999994f;
        obj->state++;
    case 1:
        obj->alpha = g_c60;
        if (g_game_state.clear[1]) {
            obj->state = 2;
        }
        if (g_game_state.backdrop_on == 0) {
            obj->state = 2;
            obj->visible = 0;
        }
        break;
    default:
        obj_destroy((GameObject *)obj);
        break;
    }
}

void ending_obj_update_t02(Obj *obj)
{
    switch (obj->state) {
    case 0:
        obj->pos.x = 0.0f;
        obj->pos.y = 0.0f;
        obj->pos.z = -0.199999988f;
        obj->scale.x = 1.0f;
        obj->scale.y = 1.0f;
        obj->scale.z = 1.0f;
        obj->state++;
    case 1:
        obj->alpha = g_c60 * 2.0f;
        if (obj->alpha >= 1.0f) {
            obj->alpha = 1.0f;
        }
        if (g_game_state.clear[1]) {
            obj->state++;
        }
        break;
    default:
        obj_destroy((GameObject *)obj);
        break;
    }
}

/* Animates the hinged mail model (five folding parts). Its kind is the ending phase it belongs to:
   1 flies in from far away, 2 flies back out, 3 and 7 stay far away, 4 folds its flaps shut with a
   small bounce and 5 leaves on an arc. It ends when the phase changes. */
void ending_obj_update_t03(Obj *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
    case 1:
        switch (obj->kind) {
        case 1:
            switch (obj->sub) {
            case 0:
                obj->part[1]->pos.x = 76.0759964f;
                obj->part[1]->pos.z = -16.421999f;
                obj->part[2]->pos.x = -76.0759964f;
                obj->part[2]->pos.z = -16.421999f;
                obj->part[3]->pos.z = -66.4439926f;
                obj->part[4]->pos.z = -66.4439926f;
                obj->part[3]->rot.y = 15520;
                obj->part[4]->rot.y = -15520;
                obj->pos.x = 0.0f;
                obj->pos.y = 0.0f;
                obj->pos.z = -1760.0f;
                obj->rot.x = -12743;
                obj->rot.y = -3640;
                obj->timer = 29;
                obj->sub++;
            case 1:
                obj->pos.x += -9.83333302f;
                obj->pos.y += -4.33333302f;
                obj->pos.z += 53.3333321f;
                obj->rot.x += 424;
                obj->rot.y += 121;
                if (--obj->timer <= 0) {
                    obj->pos.x = -295.0f;
                    obj->pos.y = -130.0f;
                    obj->pos.z = -160.0f;
                    obj->rot.x = 0;
                    obj->rot.y = 0;
                    obj->sub++;
                }
                break;
            case 2:
                if (g_game_state.st[1] != obj->kind) {
                    obj->state++;
                }
                break;
            }
            break;
        case 2:
            switch (obj->sub) {
            case 0:
                obj->part[1]->pos.x = 76.0759964f;
                obj->part[1]->pos.z = -16.421999f;
                obj->part[2]->pos.x = -76.0759964f;
                obj->part[2]->pos.z = -16.421999f;
                obj->part[3]->pos.z = -66.4439926f;
                obj->part[4]->pos.z = -66.4439926f;
                obj->part[3]->rot.y = 15520;
                obj->part[4]->rot.y = -15520;
                obj->pos.x = -295.0f;
                obj->pos.y = -130.0f;
                obj->pos.z = -160.0f;
                obj->rot.x = 0;
                obj->rot.y = 0;
                obj->timer = 30;
                obj->sub++;
            case 1:
                obj->pos.x += 9.83333302f;
                obj->pos.y += 4.33333302f;
                obj->pos.z += -53.3333321f;
                obj->rot.x += -424;
                obj->rot.y += -121;
                if (--obj->timer <= 0) {
                    obj->pos.x = 0.0f;
                    obj->pos.y = 0.0f;
                    obj->pos.z = -1760.0f;
                    obj->rot.x = -12743;
                    obj->rot.y = -3640;
                    obj->sub++;
                }
                break;
            case 2:
                if (g_game_state.st[1] != obj->kind) {
                    obj->state++;
                }
                break;
            }
            break;
        case 3:
            switch (obj->sub) {
            case 0:
                obj->part[1]->pos.x = 76.0759964f;
                obj->part[1]->pos.z = -16.421999f;
                obj->part[2]->pos.x = -76.0759964f;
                obj->part[2]->pos.z = -16.421999f;
                obj->part[3]->pos.z = -66.4439926f;
                obj->part[4]->pos.z = -66.4439926f;
                obj->part[3]->rot.y = 15520;
                obj->part[4]->rot.y = -15520;
                obj->pos.x = 0.0f;
                obj->pos.y = 0.0f;
                obj->pos.z = -1760.0f;
                obj->rot.x = -12743;
                obj->rot.y = -3640;
                obj->sub++;
            case 1:
                if (g_game_state.st[1] != 3) {
                    obj->state++;
                }
                break;
            }
            break;
        case 4:
            switch (obj->sub) {
            case 0:
                obj->part[1]->pos.x = 76.0759964f;
                obj->part[1]->pos.z = -16.421999f;
                obj->part[2]->pos.x = -76.0759964f;
                obj->part[2]->pos.z = -16.421999f;
                obj->part[3]->pos.z = -66.4439926f;
                obj->part[4]->pos.z = -66.4439926f;
                obj->part[3]->rot.y = 15520;
                obj->part[4]->rot.y = -15520;
                obj->part[5]->active = 0;
                obj->pos.x = -340.0f;
                obj->pos.y = -140.0f;
                obj->pos.z = 0.0f;
                obj->rot.x = 0;
                obj->rot.y = 16384;
                obj->timer = 20;
                obj->sub++;
            case 1:
                obj->part[2]->rot.y += 819;
                if (--obj->timer <= 0) {
                    obj->part[2]->rot.y = 16384;
                    obj->timer = 10;
                    obj->sub++;
                }
                break;
            case 2:
                obj->part[4]->rot.y += 1552;
                if (--obj->timer <= 0) {
                    obj->part[4]->rot.y = 0;
                    obj->sub++;
                }
                break;
            case 3:
                obj->part[4]->rot.y = -546;
                obj->sub++;
                break;
            case 4:
                obj->part[4]->rot.y = 0;
                obj->sub++;
                break;
            case 5:
                obj->part[4]->rot.y = -182;
                obj->sub++;
                break;
            case 6:
                obj->part[4]->rot.y = 0;
                obj->sub++;
                break;
            }
            if (g_game_state.st[1] != obj->kind) {
                obj->state++;
            }
            break;
        case 5:
            switch (obj->sub) {
            case 0:
                obj->part[0]->pos.x = 0.0f;
                obj->part[0]->pos.z = 0.0f;
                obj->part[0]->rot.y = 16384;
                obj->part[1]->pos.x = -16.421999f;
                obj->part[1]->pos.z = -76.0759964f;
                obj->part[1]->rot.y = 0;
                obj->part[2]->pos.x = -16.421999f;
                obj->part[2]->pos.z = 76.0759964f;
                obj->part[2]->rot.y = 32768;
                obj->part[3]->pos.x = -66.4439926f;
                obj->part[3]->rot.y = 16384;
                obj->part[4]->pos.x = -66.4439926f;
                obj->part[4]->rot.y = 16384;
                obj->part[5]->rot.y = 16384;
                obj->pos.x = -340.0f;
                obj->pos.y = -140.0f;
                obj->pos.z = 0.0f;
                obj->rot.x = 0;
                obj->rot.y = 0;
                obj->rot.z = 0;
                obj->vel.x = 0.0f;
                obj->vel.y = 4.0f;
                obj->vel.z = -10.7142849f;
                obj->acc.x = 0.0f;
                obj->acc.y = -0.174999997f;
                obj->acc.z = 0.0f;
                obj->count_a = -500;
                obj->count_b = 8;
                obj->timer = 140;
                obj->sub++;
            case 1:
                obj_apply_velocity(obj);
                obj_apply_accel(obj);
                obj->rot.x += obj->count_a;
                obj->count_a += obj->count_b;
                if (obj->count_a >= 0) {
                    obj->count_a = 0;
                    obj->count_b = 0;
                }
                if (--obj->timer <= 0) {
                    obj->sub++;
                }
                break;
            }
            if (g_game_state.st[1] != obj->kind) {
                obj->state++;
            }
            break;
        case 7:
            switch (obj->sub) {
            case 0:
                obj->part[1]->pos.x = 76.0759964f;
                obj->part[1]->pos.z = -16.421999f;
                obj->part[2]->pos.x = -76.0759964f;
                obj->part[2]->pos.z = -16.421999f;
                obj->part[3]->pos.z = -66.4439926f;
                obj->part[4]->pos.z = -66.4439926f;
                obj->part[3]->rot.y = 15520;
                obj->part[4]->rot.y = -15520;
                obj->pos.x = 0.0f;
                obj->pos.y = 0.0f;
                obj->pos.z = -1760.0f;
                obj->rot.x = -12743;
                obj->rot.y = -3640;
                obj->sub++;
            case 1:
                if (g_game_state.st[1] != obj->kind) {
                    obj->state++;
                }
                break;
            }
            break;
        }
        break;
    default:
        obj_destroy((GameObject *)obj);
        break;
    }
}

void ending_obj_update_t04(Obj *obj)
{
    switch (obj->state) {
    case 0:
        obj->pos.x = 0.0f;
        obj->pos.y = 0.0f;
        obj->pos.z = -25.0f;
        obj->scale.x = 2.0f;
        obj->scale.y = 2.0f;
        obj->scale.z = 1.0f;
        obj->tint.x = 1.0f;
        obj->tint.y = 0.929999948f;
        obj->tint.z = 0.649999976f;
        obj->state++;
    case 1:
        obj->alpha = g_c60;
        break;
    default:
        obj_destroy((GameObject *)obj);
        break;
    }
}

/* Turns the page: over 30 frames it interpolates 24 vertices of the page model between keyframes,
   while the page fades out, is mirrored halfway and fades back in. */
void ending_obj_update_t05(register Obj *obj)
{
    KeyFrame *key;
    Vec3 pos;

    switch (obj->state) {
    case 0:
        obj->pos.x = 0.0f;
        obj->pos.y = 0.0f;
        obj->pos.z = -1760.0f;
        obj->rot.x = -12743;
        obj->rot.y = -3640;
        obj->part[0]->alpha = 1.0f;
        obj->part[1]->alpha = 1.0f;
        snd_play_side_se(0, SE_OMAKE_TURN);
        obj->state++;
    case 1:
        switch (obj->sub) {
        case 0:
            obj->timer = 0;
            obj->sub++;
        case 1:
            obj->part[0]->alpha += -0.0666666627f;
            if (obj->timer >= 15) {
                obj->part[0]->scale.x = -1.0f;
                obj->sub++;
            }
            break;
        case 2:
            obj->part[0]->alpha += 0.0666666627f;
            break;
        }
        key = k_ending_t05_keys;
        while (obj->timer > key->frame) {
            key++;
        }
        mdl_vtx_iter_begin(g_res_ending_models[9], obj->part[1]->mdl);
        if (obj->timer == key->frame) {
            signed char *model_id = k_ending_t05_models;
            int i = 0;
            do {
                mdl_vtx_iter_next();
                mdl_vtx_get_pos(&pos);
                pos.x = key->pt[*model_id].x;
                pos.z = key->pt[*model_id++].y;
                mdl_vtx_set_pos(&pos);
                i++;
            } while (i < 24);
        } else {
            int len = key->frame - key[-1].frame;
            int elapsed = obj->timer - key[-1].frame;
            int i = 0;
            signed char *model_id = k_ending_t05_models;
            do {
                mdl_vtx_iter_next();
                mdl_vtx_get_pos(&pos);
                {
                    float slope_x = (key->pt[*model_id].x - key[-1].pt[*model_id].x) / (float)len;
                    float dx = (float)elapsed * slope_x;
                    float slope_y, dz;
                    pos.x = key[-1].pt[*model_id].x + dx;
                    slope_y = (key->pt[*model_id].y - key[-1].pt[*model_id].y) / (float)len;
                    dz = (float)elapsed * slope_y;
                    pos.z = key[-1].pt[*model_id].y + dz;
                }
                mdl_vtx_set_pos(&pos);
                /* never runs: steers SHC's register and scheduling choices (README.md) */
                if (0U) {
                    obj->timer = key->frame;
                    obj->timer = 24;
                    mdl_vtx_iter_next();
                    mdl_vtx_set_pos(&pos);
                    mdl_vtx_get_pos(&pos);
                    obj->timer = key[-1].frame;
                    obj->timer = key[-1].frame;
                    obj->timer = len;
                    obj->timer = len;
                }
                i++;
                model_id++;
            } while (i < 24);
        }
        if (g_game_state.st[1] != 3 || obj->timer++ >= 30) {
            obj->state++;
        }
        break;
    default:
        obj_destroy((GameObject *)obj);
        break;
    }
}

void ending_obj_update_t06(Obj *obj)
{
    switch (obj->state) {
    case 0:
        obj->pos.x = ending_t09_sprite_pos[obj->kind].x;
        obj->pos.y = ending_t09_sprite_pos[obj->kind].y;
        obj->pos.z = -14.3099995f;
        obj->alpha = 1.0f;
        obj->tint.x = obj->tint.y = obj->tint.z = 0.0f;
        obj->vel.x = 0.0249999985f;
        obj->timer = 0;
        obj->state++;
    case 1:
        if (g_c60 != 1.0f) {
            obj->tint.x = g_c60;
            obj->tint.y = g_c60;
            obj->tint.z = g_c60;
        } else {
            obj->tint.x += obj->vel.x;
            obj->tint.y += obj->vel.x;
            obj->tint.z += obj->vel.x;
            if (obj->vel.x < 0.0f) {
                if (obj->tint.x <= 0.0f) {
                    obj->vel.x *= -1.0f;
                    obj->tint.x = obj->tint.y = obj->tint.z = 0.0f;
                }
            } else {
                if (obj->tint.x >= 1.0f) {
                    obj->vel.x *= -1.0f;
                    obj->tint.x = obj->tint.y = obj->tint.z = 1.0f;
                }
            }
        }
        if (obj->kind != 11) {
            if (g_endflag.clear_pictures != 0 || g_endflag.clear_all != 0) {
                obj->state++;
            }
        } else {
            if ((float)obj->timer >= 79.0f || g_game_state.clear[1] != 0) {
                obj->state++;
            }
        }
        obj->rot.z += -91;
        obj->rot.z &= 0xffff;
        obj->timer++;
        break;
    default:
        obj_destroy((GameObject *)obj);
        break;
    }
}

void ending_obj_update_t07(register Obj *obj)
{
    float z, y, dx, dy, dz, radius;
    int pitch, yaw;

    switch (obj->state) {
    case 0:
        obj->tint.z = obj->tint.y = obj->tint.x = 0.0f;
        obj->scale.x = 0.25f;
        obj->scale.y = 0.25f;
        obj->scale.z = 1.0f;
        obj->state++;
    case 1:;
        z = g_c74->pos.z + math_cos_angle16(g_c74->rot.x + 16384) * 100.0f;
        y = g_c74->pos.y - math_sin_angle16(g_c74->rot.x + 16384) * 100.0f;
        z = z + math_cos_angle16(g_c74->rot.x) * 76.0759964f;
        y -= math_sin_angle16(g_c74->rot.x) * 76.0759964f;
        dx = -g_c74->pos.x + -325.0f;
        dy = 0.0f - y;
        dz = 640.0f - z;
        pitch = math_atan2_angle16(
            dy, _builtin_sqrtf(math_pow_float(dx, 2.0f) + math_pow_float(dz, 2.0f)));
        yaw = math_atan2_angle16(dx, dz);
        radius = math_cos_angle16(pitch) * 400.0f;
        obj->pos.x = g_c74->pos.x + radius * math_sin_angle16(yaw) + 325.0f;
        obj->pos.z = z + radius * math_cos_angle16(yaw);
        obj->pos.y = y + math_sin_angle16(pitch) * 400.0f;
        obj->tint.x += 0.0199999996f;
        obj->tint.y += 0.0199999996f;
        obj->tint.z += 0.0199999996f;
        if (obj->tint.x > 1.0f) {
            obj->tint.x = 1.0f;
            obj->tint.y = 1.0f;
            obj->tint.z = 1.0f;
        }
        obj->scale.x += 0.0124999993f;
        obj->scale.y += 0.0124999993f;
        if (g_game_state.st[1] != 5) {
            obj->state++;
        }
        break;
    default:
        obj_destroy((GameObject *)obj);
        break;
    }
}

/* Raises the model from below for 30 frames, holds it, and then opens part 2 over another 30. Part
   0 keeps turning, and part 1 flickers and pulses on the side that faces the camera. */
void ending_obj_update_t08(Obj *obj)
{
    int ang;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->count_c = 0;
    case 1:
        switch (obj->sub) {
        case 0:
            obj->pos.x = 0.0f;
            obj->pos.y = -400.0f;
            obj->pos.z = 0.0f;
            obj->vel.x = 0.0f;
            obj->vel.y = 9.0f;
            obj->vel.z = 0.0f;
            obj->acc.x = 0.0f;
            obj->acc.y = 0.299999982f;
            obj->acc.z = 0.0f;
            obj->part[2]->active = 0;
            obj->part[2]->pos.z = 45.0f;
            obj->part[2]->scale.x = 0.0f;
            obj->part[2]->scale.y = 0.0f;
            obj->timer = 30;
            obj->sub++;
        case 1:
            obj_apply_velocity(obj);
            obj_apply_accel(obj);
            if (--obj->timer <= 0) {
                obj->timer = 30;
                obj->pos.x = 0.0f;
                obj->pos.y = 0.0f;
                obj->sub++;
            }
            break;
        case 2:
            if (--obj->timer <= 0) {
                obj->timer = 30;
                obj->part[2]->active = 1;
                obj->vel.x = 0.209999993f;
                obj->vel.y = 0.0f;
                obj->vel.z = 0.0f;
                obj->acc.x = -0.00699999975f;
                obj->acc.y = 0.00499999989f;
                obj->acc.z = 0.0f;
                obj->sub++;
            }
            break;
        case 3:
            obj->part[2]->scale.x += obj->vel.x;
            obj->part[2]->scale.y += obj->vel.y;
            obj->part[2]->scale.z += obj->vel.z;
            obj_apply_accel(obj);
            if (--obj->timer <= 0) {
                obj->part[2]->scale.x = 3.29999995f;
                obj->part[2]->scale.y = 2.5f;
                obj->sub++;
            }
            break;
        default:
            if (g_game_state.st[1] != 6) {
                obj->state++;
            }
            break;
        }
        obj->part[0]->rot.y += -182;
        {
            float to_z = -obj->pos.z + 640.0f; /* a depth, not the screen width */
            float to_y = -obj->pos.y + 0.0f;
            ang = math_atan2_angle16(to_z, to_y);
        }
        obj->part[1]->pos.y = math_cos_angle16(ang) * 40.0f;
        obj->part[1]->pos.z = math_sin_angle16(ang) * 40.0f;
        obj->part[1]->active = ((obj->count_c & 2) == 0) ? 1 : 0;
        switch (obj->count_c % 8) {
        case 0:
            obj->part[1]->scale.x = 0.199999988f;
            obj->part[1]->scale.y = 0.199999988f;
            break;
        case 1:
        case 7:
            obj->part[1]->scale.x = 0.212499991f;
            obj->part[1]->scale.y = 0.212499991f;
            break;
        case 2:
        case 6:
            obj->part[1]->scale.x = 0.224999994f;
            obj->part[1]->scale.y = 0.224999994f;
            break;
        case 3:
        case 5:
            obj->part[1]->scale.x = 0.237499997f;
            obj->part[1]->scale.y = 0.237499997f;
            break;
        case 4:
            obj->part[1]->scale.x = 0.25f;
            obj->part[1]->scale.y = 0.25f;
            break;
        }
        obj->count_c++;
        break;
    default:
        obj_destroy((GameObject *)obj);
        break;
    }
}

void ending_obj_update_t09(register Obj *obj)
{
    int idx;

    switch (obj->state) {
    case 0:
        obj->pos.x = (float)(RAND255() % 256) + -128.0f;
        obj->pos.y = 168.0f;
        obj->pos.z = -14.3099995f;
        obj->count_a = (short)(RAND255() % 512) - 256;
        obj->count_b = (short)(RAND255() % 512) - 256;
        obj->count_c = (short)(RAND255() % 512) - 256;
        idx = RAND255() % 16;
        obj->vel.x = k_ending_obj_update_t09_vel[idx].x;
        obj->vel.y = k_ending_obj_update_t09_vel[idx].y;
        obj->vel.z = 0.0f;
        if (RAND255() % 2) {
            obj->vel.x *= -1.0f;
        }
        idx = RAND255() % 16;
        obj->scale.x = k_ending_obj_update_t09_scale[obj->kind][idx].x;
        obj->scale.y = k_ending_obj_update_t09_scale[obj->kind][idx].y;
        obj->scale.z = k_ending_obj_update_t09_scale[obj->kind][idx].y;
        obj->timer = 120;
        obj->state++;
    case 1:
        obj_apply_velocity(obj);
        obj->rot.x += obj->count_a;
        obj->rot.y += obj->count_b;
        obj->rot.z += obj->count_c;
        obj->rot.x &= 0xffff;
        obj->rot.y &= 0xffff;
        obj->rot.z &= 0xffff;
        obj->alpha = g_c60;
        if (--obj->timer == 0 || g_game_state.clear[0] != 0 || g_game_state.clear[1] != 0) {
            obj->state++;
        }
        break;
    default:
        obj_destroy((GameObject *)obj);
        break;
    }
}

void ending_obj_update_t0c(Obj *obj)
{
    int idx;

    switch (obj->state) {
    case 0:
        idx = RAND255() % 16;
        obj->pos.x = (float)((RAND255() % 240) << 1) + -240.0f;
        obj->pos.y = 208.0f;
        obj->pos.z = k_ending_obj_update_t0c_pos[idx].x + -24.3599911f;
        obj->vel.z = 0.0f;
        obj->vel.y = k_ending_obj_update_t0c_pos[idx].y;
        obj->vel.z = 0.0f;
        obj->scale.x = k_ending_obj_update_t0c_scale[idx].x;
        obj->scale.y = k_ending_obj_update_t0c_scale[idx].y;
        obj->scale.z = 1.0f;
        obj->rot.z = (RAND255() % 10) << 10;
        obj->timer = 120;
        obj->state++;
    case 1:
        obj->pos.x -= g_ending_shake_prev_x;
        obj->pos.y -= g_ending_shake_prev_y;
        obj->pos.x += g_ending_shake_x;
        obj->pos.y += g_ending_shake_y;
        obj_apply_velocity(obj);
        if (obj->pos.y < -120.0f) {
            obj->state = 2;
        }
        obj->alpha = g_c60;
        if (--obj->timer == 0 || g_game_state.clear[1] != 0) {
            obj->state = 2;
        }
        break;
    default:
        obj_destroy((GameObject *)obj);
        break;
    }
}

void ending_obj_update_t0d(Obj *obj)
{
    int idx;

    switch (obj->state) {
    case 0:
        idx = RAND255() % 16;
        obj->pos.x = (float)(RAND255() % 90) + -35.0f;
        obj->pos.y = (float)(RAND255() % 30) + 58.0f;
        obj->pos.z = -14.3099995f;
        obj->vel.x = 0.0f;
        obj->vel.y = -0.75f;
        obj->vel.z = 0.0f;
        obj->scale.x = k_ending_obj_update_t0d_scale[idx].x;
        obj->scale.y = k_ending_obj_update_t0d_scale[idx].y;
        obj->scale.z = 1.0f;
        obj->alpha = 1.0f;
        obj->timer = 40;
        obj->state++;
    case 1:
        obj_apply_velocity(obj);
        if (g_c60 != 1.0f) {
            obj->alpha = g_c60;
        } else {
            if (obj->alpha >= 0.0f) {
                obj->alpha -= 0.0249999985f;
                if (obj->alpha < 0.0f) {
                    obj->alpha = 0.0f;
                }
            }
        }
        obj->rot.z += 2048;
        obj->rot.z &= 0xffff;
        if (obj->pos.y < -100.0f) {
            obj->state = 2;
        }
        if (--obj->timer == 0 || g_game_state.clear[1] != 0) {
            obj->state = 2;
        }
        break;
    default:
        obj_destroy((GameObject *)obj);
        break;
    }
}

void ending_obj_update_t0a(Obj *obj)
{
    switch (obj->state) {
    case 0:
        obj->timer = 1;
        obj->state++;
    case 1:
        if (--obj->timer == 0) {
            float rand_range = 255.0f;
            switch (obj->kind) {
            case 0:
                ending_spawn_obj_typed_b(
                    9, 0, (((unsigned int)(math_rand_float() * rand_range)) % 2) ? 7 : 8);
                obj->timer = ((unsigned int)(math_rand_float() * rand_range)) % 4 + 3;
                break;
            case 1:
                ending_spawn_obj_typed_b(9, 1, 8);
                obj->timer = ((unsigned int)(math_rand_float() * rand_range)) % 4 + 10;
                break;
            case 2:
                ending_spawn_obj_typed_b(9, 1, 5);
                obj->timer = ((unsigned int)(math_rand_float() * rand_range)) % 4 + 10;
                break;
            case 3:
                ending_spawn_obj_typed_b(12, 0, 4);
                obj->timer = ((unsigned int)(math_rand_float() * rand_range)) % 4 + 8;
                break;
            case 4:
                ending_spawn_obj_typed_b(13, 0, 8);
                obj->timer = ((unsigned int)(math_rand_float() * rand_range)) % 4 + 10;
                break;
            }
        }
        if (g_endflag.clear_pictures != 0 || g_endflag.clear_all != 0) {
            obj->state++;
        }
        break;
    default:
        obj_destroy((GameObject *)obj);
        break;
    }
}

void ending_obj_update_t0b(Obj *obj)
{
    switch (obj->state) {
    case 0:
        obj->timer = 0;
        obj->count_a = 0;
        obj->state++;
    case 1:
        g_ending_shake_prev_x = g_ending_shake_x;
        g_ending_shake_prev_y = g_ending_shake_y;
        if (obj->count_a == 0) {
            switch (obj->kind) {
            case 0:
                g_ending_shake_x = k_ending_shake_table_a[obj->timer].x;
                g_ending_shake_y = k_ending_shake_table_a[obj->timer].y;
                obj->timer++;
                obj->timer &= 15;
                break;
            case 1:
                g_ending_shake_x = k_ending_shake_table_b[obj->timer].x;
                g_ending_shake_y = k_ending_shake_table_b[obj->timer].y;
                obj->timer++;
                obj->timer &= 1;
                if (obj->timer) {
                    obj->count_a = ((unsigned int)(math_rand_float() * RAND_SPAN)) % 30 + 30;
                } else {
                    obj->count_a = ((unsigned int)(math_rand_float() * RAND_SPAN)) % 3 + 2;
                }
                break;
            }
        } else {
            obj->count_a--;
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U)
                g_ending_shake_y = 0;
        }
        if (g_endflag.clear_pictures != 0 || g_endflag.clear_all != 0) {
            obj->state++;
            g_ending_shake_x = g_ending_shake_y = g_ending_shake_prev_x = g_ending_shake_prev_y =
                0.0f;
        }
        break;
    default:
        obj_destroy((GameObject *)obj);
        break;
    }
}

void ending_obj_update_t0e(Obj *obj)
{
    switch (obj->state) {
    case 0:
        obj->vel.x = 127.0f;
        obj->count_a = g_ending_t0e_phase;
        obj->state++;
    case 1:
        obj->vel.x -= 127.0f / (float)obj->kind;
        if (obj->vel.x <= 0.0f) {
            obj->vel.x = 0.0f;
        }
        obj->timer = (short)obj->vel.x;
        bgm_set_volume(0, obj->timer);
        if (obj->count_a != g_ending_t0e_phase || obj->timer == 0) {
            obj->state++;
        }
        break;
    default:
        obj_destroy((GameObject *)obj);
        break;
    }
}

void ending_spawn_obj_typed(signed char obj_id, signed char use_a, signed char model,
                            signed char kind)
{
    Obj *obj;

    if ((obj = (Obj *)obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->id = obj_id;
        obj->kind = kind;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE | DRAW_TINT | DRAW_ALPHA;
        obj->prio = LIGHT_SCENE;
        obj->update = g_ending_obj_update_tab[obj->id];
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->vel.x = obj->vel.y = obj->vel.z = 0.0f;
        obj->acc.x = obj->acc.y = obj->acc.z = 0.0f;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->alpha = 1.0f;
        obj->tint.x = obj->tint.y = obj->tint.z = 1.0f;
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE;
        if (use_a) {
            obj_part_set_model(obj->part[0], g_res_ending, model);
        } else {
            obj_part_set_model(obj->part[0], ((char *)&g_res_ending_b), model);
        }
    }
}

void ending_spawn_obj_t02(signed char kind)
{
    Obj *obj;

    if ((obj = (Obj *)obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->id = 2;
        obj->kind = kind;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        obj->prio = LIGHT_SCENE;
        obj->update = g_ending_obj_update_tab[obj->id];
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
        obj_part_set_model(obj->part[0], ((char *)&g_res_ending_b), 1);
    }
}

void ending_spawn_obj_t03(signed char kind)
{
    Obj *obj;
    int i;
    signed char *model_ids;

    g_ending_t03_obj = 0;
    if ((obj = (Obj *)obj_create(OBJ_CLASS_FX, 1, 6, 0)) != 0) {
        obj->active = 1;
        obj->id = 3;
        obj->kind = kind;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHT_SCENE;
        obj->update = g_ending_obj_update_tab[obj->id];
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        if (kind != 5) {
            model_ids = k_ending_t03_kinds_a;
        } else {
            model_ids = k_ending_t03_kinds_b;
        }
        for (i = 0; i < 6; i++) {
            obj->part[i]->active = 1;
            obj->part[i]->flags = DRAW_POS_ROT;
            obj_part_set_model(obj->part[i], ((char *)&g_res_ending_b), *model_ids++);
        }
        g_ending_t03_obj = obj;
    }
}

void ending_spawn_obj_t05(signed char kind)
{
    Obj *obj;
    int i;

    if ((obj = (Obj *)obj_create(OBJ_CLASS_FX, 1, 2, 0)) != 0) {
        obj->active = 1;
        obj->id = 5;
        obj->kind = kind;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHT_SCENE;
        obj->update = g_ending_obj_update_tab[obj->id];
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        for (i = 0; i < 2; i++) {
            obj->part[i]->active = 1;
            obj->part[i]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
            obj_part_set_model(obj->part[i], ((char *)&g_res_ending_b),
                               k_ending_t05_part_models[i]);
        }
    }
}

void ending_spawn_obj_t04(signed char kind)
{
    Obj *obj;

    if ((obj = (Obj *)obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->id = 4;
        obj->kind = kind;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE | DRAW_TINT | DRAW_ALPHA;
        obj->prio = LIGHT_SCENE;
        obj->update = g_ending_obj_update_tab[obj->id];
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
        obj_part_set_model(obj->part[0], ((char *)&g_res_ending_b), 11);
    }
}

void ending_spawn_obj_t06(signed char kind)
{
    Obj *obj;

    if ((obj = (Obj *)obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->id = 6;
        obj->kind = kind;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT | DRAW_TINT | DRAW_ALPHA;
        obj->prio = LIGHT_SCENE;
        obj->update = g_ending_obj_update_tab[obj->id];
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
        obj_part_set_model(obj->part[0], ((char *)&g_res_ending_b), 3);
    }
}

void ending_spawn_obj_t07(void)
{
    Obj *obj;

    if ((obj = (Obj *)obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->id = 7;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE | DRAW_TINT;
        obj->prio = LIGHT_SCENE;
        obj->update = g_ending_obj_update_tab[obj->id];
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
        obj_part_set_model(obj->part[0], ((char *)&g_res_ending_b), 20);
    }
}

void ending_spawn_obj_t08(void)
{
    Obj *obj;
    int i;

    if ((obj = (Obj *)obj_create(OBJ_CLASS_FX, 1, 3, 0)) != 0) {
        obj->active = 1;
        obj->id = 8;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHT_SCENE;
        obj->update = g_ending_obj_update_tab[obj->id];
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        for (i = 0; i < 3; i++) {
            obj->part[i]->active = 1;
            obj->part[i]->flags = DRAW_POS_ROT_SCALE;
            obj_part_set_model(obj->part[i], ((char *)&g_res_ending_b),
                               k_ending_t08_part_models[i]);
        }
    }
}

void ending_spawn_obj_typed_b(signed char obj_id, signed char kind, signed char model)
{
    Obj *obj;
    int i;

    if ((obj = (Obj *)obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->id = obj_id;
        obj->kind = kind;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        obj->prio = LIGHT_SCENE;
        obj->update = g_ending_obj_update_tab[obj->id];
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        for (i = 0; i < 1; i++) {
            obj->part[i]->active = 1;
            obj->part[i]->flags = DRAW_POS_ROT;
            obj_part_set_model(obj->part[i], g_res_ending, model);
        }
    }
}

void ending_spawn_obj_t0a(signed char kind)
{
    Obj *obj;

    if ((obj = (Obj *)obj_create(OBJ_CLASS_FX, 1, 0, 0)) != 0) {
        obj->active = 1;
        obj->id = 10;
        obj->kind = kind;
        obj->update = g_ending_obj_update_tab[obj->id];
    }
}

void ending_spawn_obj_t0b(signed char kind)
{
    Obj *obj;

    if ((obj = (Obj *)obj_create(OBJ_CLASS_FX, 1, 0, 0)) != 0) {
        obj->active = 1;
        obj->id = 11;
        obj->kind = kind;
        obj->update = g_ending_obj_update_tab[obj->id];
    }
}

void ending_spawn_obj_t0e(signed char kind)
{
    Obj *obj;

    if ((obj = (Obj *)obj_create(OBJ_CLASS_FX, 1, 0, 0)) != 0) {
        obj->active = 1;
        obj->id = 14;
        obj->kind = kind;
        obj->update = g_ending_obj_update_tab[obj->id];
    }
}

/* Runs one command of the ending script: 240-255 control shaking, skipping, clearing, sounds,
   voices and the phase, and small numbers spawn the object of that type. Returns 1 when the script
   is over. */
int ending_exec_command(EndCmd *cmd)
{
    int ret = 0;

    switch (cmd->op) {
    case CMD_RESET:
        game_reset_objects();
        g_ending_shake_x = g_ending_shake_y = g_ending_shake_prev_x = g_ending_shake_prev_y = 0.0f;
        break;
    case CMD_ALLOW_SKIP:
        g_game_state.skip_allowed[0] = 1;
        break;
    case CMD_FORBID_SKIP:
        g_game_state.skip_allowed[0] = 0;
        break;
    case CMD_CLEAR_1:
        g_game_state.clear[1] = 1;
        break;
    case CMD_CLEAR_0:
        g_game_state.clear[0] = 1;
        break;
    case CMD_BGM:
        g_ending_t0e_phase = cmd->a;
        bgm_play_by_index(g_ending_t0e_phase);
        break;
    case CMD_SE:
        snd_play_ending_se(cmd->a);
        break;
    case CMD_VOICE:
        snd_play_ending_voice(g_game_state.ending, cmd->a);
        break;
    case CMD_SPAWN_T0E:
        ending_spawn_obj_t0e(cmd->a);
        break;
    case CMD_END:
        g_game_state.st[3]++;
        ret = 1;
        break;
    case CMD_SET_PHASE:
        g_game_state.st[1] = cmd->a;
        if (cmd->a == 6) {
            ending_spawn_obj_t08();
        } else if (cmd->a != 4 || g_ending_skip_kind4 == 0) {
            ending_spawn_obj_t03(cmd->a);
        }
        break;
    case 2:
        ending_spawn_obj_t02(0);
        break;
    case 6:
        ending_spawn_obj_t06(cmd->a);
        break;
    case 3:
        ending_spawn_obj_t03(cmd->a);
        break;
    case 4:
        ending_spawn_obj_t04(0);
        break;
    case 10:
        ending_spawn_obj_t0a(cmd->a);
        break;
    case 11:
        ending_spawn_obj_t0b(cmd->a);
        break;
    case 1:
        g_game_state.backdrop_on = 0;
        if (g_region_variant == 0) {
            ending_spawn_obj_typed(cmd->op, cmd->a, cmd->b, 0);
        } else {
            ending_spawn_obj_typed(cmd->op, cmd->a,
                                   cmd->b + k_ending_obj_kinds_by_variant[g_game_state.ending], 0);
        }
        break;
    case CMD_SKIP_STOP:
    case 254:
        break;
    default:
        ending_spawn_obj_typed(cmd->op, cmd->a, cmd->b, cmd->c);
        break;
    }
    return ret;
}

void ending_script_update(EndCmd *cmd)
{
    int result = 0;
    short *wait;

    cmd += g_ending_script_pos;
    if (g_game_state.skip_allowed[0] && g_game_state.skip_pressed[0]) {
        while (cmd->op != CMD_END && cmd->op != CMD_SKIP_STOP) {
            cmd++;
            g_ending_script_pos++;
        }
        g_game_state.script_wait[0] = g_game_state.skip_pressed[0] = 0;
    }
    while (*(wait = &g_game_state.script_wait[0]) == 0) {
        *wait = cmd->wait;
        switch (cmd->cond) {
        case COND_REGION_0:
            if (g_game_work.region == 0) {
                result = ending_exec_command(cmd);
            }
            break;
        case COND_REGION_1:
            if (g_game_work.region == 1) {
                result = ending_exec_command(cmd);
            }
            break;
        case COND_NOT_REGION_0:
            if (g_game_work.region != 0) {
                result = ending_exec_command(cmd);
            }
            break;
        case COND_NOT_REGION_1:
            if (g_game_work.region != 1) {
                result = ending_exec_command(cmd);
            }
            break;
        default:
            result = ending_exec_command(cmd);
            break;
        }
        if (result) {
            break;
        }
        cmd++;
        g_ending_script_pos++;
    }
}

void ending_state_run_script(void)
{
    switch (g_game_state.st[3]) {
    case 0:
        g_game_state.st[3]++;
    case 1:
        ending_script_update(g_ending_event_script_tab[g_game_state.ending]);
        break;
    default:
        g_game_state.st[0]++;
        break;
    }
}

void ending_show_mail_screen(void)
{
    UiSprite sprite;
    register unsigned int zero;
    int unused_n;

    switch (g_game_state.st[3]) {
    case 0:
        g_game_state.st[3]++;
        g_game_state.script_wait[0] = 600;
    case 1:
        if (g_game_state.script_wait[0] == 0) {
            g_game_state.st[3]++;
        }
        ui_draw_text_stub(k_ending_mail_text[0], 104.0f, 440.0f, 1, 1.0f, 1.0f);
        sprite.x = 0.0f;
        sprite.y = 0.0f;
        sprite.z = 8.0f;
        zero = sprite.rot = 0;
        sprite.alpha = 1.0f;
        sprite.layer = 0x1005;
        sprite.scale_x = sprite.scale_y = 1.25f;
        ui_sprite_queue_add(&sprite, k_ending_mail_textures, zero, zero, zero, zero);
        break;
    default:
        g_game_state.st[0]++;
        break;
    }
}

/* Runs one character's ending. st[0] is the step: set up, run, leave. While it runs, st[1] is the
   phase: 0 plays the script (ending 10 shows the mail screen instead), 1 and 2 fade the picture in
   and out, 3 turns the page, and 4 to 7 are timed waits around the mail model. START skips where
   the script allows it. At the end it returns to the viewer or test mode if one of them started
   it, and otherwise goes on to game over (ending 10) or the staff roll. */
void ending_main(void)
{
    FadeColor *fade;
    short *timer;
    signed char *step;

    if (g_game_work.debug_pause) {
        return;
    }
    if (g_game_work.slow_count) {
        return;
    }
    switch (g_game_state.st[0]) {
    case 0:
        g_game_state.st[0]++;
        g_game_state.st[1] = 0;
        g_game_state.st[2] = 0;
        g_game_state.st[3] = 0;
        if (g_game_state.vs_kind) {
            g_ending_char_index = g_game_state.vs_kind - 1;
        } else {
            g_ending_char_index = 0;
        }
        g_ending_frame_count = 0;
        g_ending_script_pos = 0;
        g_ending_t0e_phase = 0;
        g_game_state.script_wait[0] = 0;
        g_game_state.skip_pressed[0] = 0;
        g_game_state.skip_allowed[0] = 0;
        g_game_state.backdrop_on = 0;
        g_game_state.clear[1] = 0;
        g_game_state.clear[0] = 0;
        g_ending_fade_alpha = g_ending_shake_x = g_ending_shake_y = g_ending_shake_prev_x =
            g_ending_shake_prev_y = 0.0f;
        game_reset_objects();
        bgm_stop_streams();
        cam_force_mode(CAM_MODE_FIXED, 0, CAM_PRIORITY_MENU);
        fxslot_setup_scene_lights(SCENE_LIGHTS_MENU, 0);
        fade = &g_screen_fade_rgb;
        fade->r = fade->g = fade->b = 0;
        res_switch_scene(RES_SCENE_ENDING);
        res_load_ending_sound_banks(g_game_state.ending);
        g_game_state.f56 = (g_game_state.ending, 0);
    case 1:
        if (g_game_state.clear[1]) {
            g_game_state.clear[1]--;
        }
        if (g_game_state.clear[0]) {
            g_game_state.clear[0]--;
        }
        if (g_pad_state[g_ending_char_index].pressed & BTN_START) {
            g_game_state.skip_pressed[0] = 1;
        }
        switch (g_game_state.st[1]) {
        case 0:
            switch (g_game_state.ending) {
            case CHARA_FALCON:
                ending_state_run_script();
                break;
            case CHARA_RYOMA:
                ending_state_run_script();
                break;
            case CHARA_WANGTANG:
                ending_state_run_script();
                break;
            case CHARA_JACK:
                ending_state_run_script();
                break;
            case CHARA_GUNROCK:
                ending_state_run_script();
                break;
            case CHARA_GARUDA:
                ending_state_run_script();
                break;
            case CHARA_AYAME:
                ending_state_run_script();
                break;
            case CHARA_ROUGE:
                ending_state_run_script();
                break;
            case CHARA_KRAKEN:
                ending_state_run_script();
                break;
            case CHARA_VALGAS:
                ending_state_run_script();
                break;
            case CHARA_VALGAS_BOSS:
                ending_show_mail_screen();
                break;
            }
            timer = &g_game_state.script_wait[0];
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
                g_game_state.phase_timer = 20;
                g_game_state.st[2]++;
            case 1:
                if (--g_game_state.phase_timer < 0) {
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
                    g_game_state.phase_timer = 20;
                    g_game_state.st[2]++;
                }
                break;
            case 2:
                if (--g_game_state.phase_timer < 0) {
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
                g_game_state.phase_timer = 30;
                ending_spawn_obj_t05(0);
                g_game_state.st[2]++;
            case 1:
                if (--g_game_state.phase_timer < 0) {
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
                g_game_state.phase_timer = 60;
                g_game_state.st[2]++;
            case 1:
                if (--g_game_state.phase_timer < 0 || g_game_state.skip_pressed[0]) {
                    if (g_game_work.viewer_step) {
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
                g_game_state.phase_timer = 140;
                g_game_state.st[2]++;
            case 1:
                if (g_game_state.phase_timer == 120) {
                    ending_spawn_obj_t07();
                }
                if (--g_game_state.phase_timer < 0 || g_game_state.skip_pressed[0]) {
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
                g_game_state.phase_timer = 30;
                g_game_state.st[2]++;
            case 1:
                if (--g_game_state.phase_timer < 0 || g_game_state.skip_pressed[0]) {
                    g_game_state.phase_timer = 60;
                    g_game_state.st[2]++;
                }
                break;
            case 2:
                if (--g_game_state.phase_timer < 0 || g_game_state.skip_pressed[0]) {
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
                g_game_state.phase_timer = 120;
                if (g_game_work.test_mode || g_game_work.viewer_step) {
                    g_game_state.phase_timer = 0;
                }
                g_game_state.st[2]++;
            case 1:
                if (--g_game_state.phase_timer < 0) {
                    g_game_state.st[1] = 0;
                    g_game_state.st[2] = 0;
                }
                break;
            }
            break;
        }
        break;
    default:
        if (g_game_work.test_mode != 0) {
            g_game_state.st[0] = 0;
        } else if (g_game_work.viewer_step) {
            g_game_work.viewer_step++;
        } else {
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U) {
                g_game_work.viewer_step++;
            }
            step = &g_game_work.st[0];
            *step =
                g_game_state.ending == CHARA_VALGAS_BOSS ? PLAY_GAME_OVER_START : PLAY_ENDING_SCENE;
            g_game_work.st[1] = g_game_work.st[2] = 0;
        }
        break;
    }
    obj_tick_class(OBJ_CLASS_FX);
    obj_update_matrices_class(OBJ_CLASS_FX);
}

/* Test-mode ending viewer: picks a character with left and right, then plays the ending */
void testmode_ending_viewer_update(void)
{
    switch (g_debug_scene_step[0]) {
    case 0:
        g_debug_scene_step[0]++;
        g_game_state.st[0] = 0;
        g_game_state.st[1] = 0;
        g_game_state.st[2] = 0;
        g_game_state.st[3] = 0;
        g_game_state.ending = 0;
        g_screen_fade_rgb.r = g_screen_fade_rgb.g = g_screen_fade_rgb.b = 0;
    case 1:
        dbg_set_cursor_cell(20, 10);
        dbg_printf(k_txt_select_ending);
        if (g_pad_state[0].pressed & BTN_LEFT) {
            if (--g_game_state.ending < 0) {
                g_game_state.ending = CHARA_VALGAS_BOSS;
            }
        } else if (g_pad_state[0].pressed & BTN_RIGHT) {
            if (++g_game_state.ending > CHARA_VALGAS_BOSS) {
                g_game_state.ending = 0;
            }
        }
        dbg_set_cursor_cell(20, 12);
        if (g_game_state.ending == CHARA_VALGAS_BOSS) {
            dbg_printf(k_txt_loca);
        } else {
            dbg_printf(k_fmt_pl_d, g_game_state.ending);
        }
        if (g_pad_state[0].pressed & BTN_A) {
            g_debug_scene_step[0]++;
            g_game_state.vs_kind = 0;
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

void obj_apply_accel(Obj *obj)
{
    obj->vel.x += obj->acc.x;
    obj->vel.y += obj->acc.y;
    obj->vel.z += obj->acc.z;
}

void obj_apply_velocity(Obj *obj)
{
    obj->pos.x += obj->vel.x;
    obj->pos.y += obj->vel.y;
    obj->pos.z += obj->vel.z;
}

void obj_child_color_a_step(Obj *obj)
{
    obj->part[0]->pos.x += obj->part[0]->vel.x;
    obj->part[0]->pos.y += obj->part[0]->vel.y;
    obj->part[0]->pos.z += obj->part[0]->vel.z;
}

void obj_apply_scale_rate(Obj *obj)
{
    obj->scale.x += obj->vel.x;
    obj->scale.y += obj->vel.y;
    obj->scale.z += obj->vel.z;
}

void obj_child_color_b_step(Obj *obj)
{
    obj->part[0]->scale.x += obj->part[0]->vel.x;
    obj->part[0]->scale.y += obj->part[0]->vel.y;
    obj->part[0]->scale.z += obj->part[0]->vel.z;
}

/* Returns from the ending viewer to the character choice when two buttons are held */
void testmode_ending_check_exit(void)
{
    if (((g_pad_state[0].pressed & BTN_START) && (g_pad_state[0].held & BTN_B)) ||
        ((g_pad_state[0].pressed & BTN_B) && (g_pad_state[0].held & BTN_START))) {
        g_debug_scene_step[0] = 1;
        g_game_state.st[0] = 0;
        g_game_state.st[1] = 0;
        g_game_state.st[2] = 0;
        g_game_state.st[3] = 0;
        bgm_stop_streams();
    }
}
