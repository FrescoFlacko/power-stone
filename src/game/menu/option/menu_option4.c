/* @unit 0c01b66c-0c01b9f4 -extra=a=400 */
#define OWN_g_pad_state
#include "game/globals.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
#define SPR(n) (g_spr_bank_player_fx + (signed char)((n)*24))
typedef struct {
    Vec3 pos;
    signed char model; /* 0x0C */
} PartCfg;
typedef struct {
    char p0[8];
    unsigned short btn[3]; /* 0x08 */
    char p0e[0x14 - 0x0E];
} PadStateView;
extern PadStateView g_pad_state[2];
extern PartCfg k_opt_page4_pulsing_icons[];
extern int g_res_art_model;
extern void opt_page4_tick_pulsing_icon(GameObject *o);

extern float math_sin_angle16(int a);
extern PartCfg k_opt_page4_static_icons[];
struct G {
    char pad[12];
    volatile unsigned short a;
    char pad2[18];
    volatile unsigned short b;
};
typedef struct {
    char p0[2];
    char page;
    char p3[27 - 3];
    char kind;
} OptionWork;
extern OptionWork g_menu_option_work;
extern int g_screen_fade_rgb[3];
extern void *memset(void *, int, unsigned int);
extern void fxslot_setup_scene_lights(int a, int b);
extern void game_reset_objects(void);
extern void bgm_stop_streams(void);
extern void snd_stop_port(int a);
extern void cam_request_mode(int a, int b, int c);
extern void res_switch_scene(int a);
extern void menu_option_set_player_side(int mask);
extern void snd_play_side_se(int side, int id);
extern void opt_page_leave_reset(void);
extern void obj_tick_class(int cls);
extern void obj_update_matrices_class(int cls);
extern void opt_page4_spawn_static_icon(char kind);
extern void opt_page4_spawn_pulsing_icon(void);
int opt_page4_pad_pressed(char port, int mask);
int pad_get_start_mask(void);

void opt_page4_init(void)
{
    memset(g_opt_page4_step, 0, 2);
}

void opt_page4_main(char kind)
{
    int mask;

    switch (g_opt_page4_step[0]) {
    case 0:
        fxslot_setup_scene_lights(3, 0);
        g_screen_fade_rgb[0] = g_screen_fade_rgb[1] = g_screen_fade_rgb[2] = 0;
        game_reset_objects();
        bgm_stop_streams();
        snd_stop_port(0);
        snd_stop_port(2);
        snd_stop_port(1);
        snd_stop_port(1);
        snd_stop_port(2);
        snd_stop_port(3);
        snd_stop_port(4);
        cam_request_mode(28, 0, 240);
        res_switch_scene(14);
        opt_page4_spawn_static_icon(kind);
        opt_page4_spawn_pulsing_icon();
        g_opt_page4_step[0]++;
    case 1:
        if ((mask = pad_get_start_mask()) != 0) {
            menu_option_set_player_side(mask);
            snd_play_side_se(0, 77);
            g_menu_option_work.kind = kind + 3;
            g_menu_option_work.page = 3;
        } else if ((char)opt_page4_pad_pressed(2, 2)) {
            snd_play_side_se(0, 77);
            opt_page_leave_reset();
        }
        obj_tick_class(5);
        obj_update_matrices_class(5);
        break;
    }
}

void opt_page4_tick_static_icon(GameObject *o)
{
}

void opt_page4_spawn_static_icon(char kind)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->update = opt_page4_tick_static_icon;
        o->active = 1;
        o->slot = 0;
        o->kind = kind;
        o->visible = 1;
        o->flags = 15;
        o->prio = 0;
        o->pos.x = o->pos.y = o->pos.z = 0.0f;
        o->rot.x = o->rot.y = o->rot.z = 0;
        obj_part_set_model(o->part[0], ((char *)&g_res_art_model), k_opt_page4_static_icons[o->kind].model);
        o->part[0]->active = 1;
        o->part[0]->f01 = 0;
        o->part[0]->flags = 15;
        o->part[0]->pos = k_opt_page4_static_icons[o->kind].pos;
    }
}

void opt_page4_tick_pulsing_icon(GameObject *o)
{
    int *t = (int *)&o->timer;
    o->alpha = math_sin_angle16(*t) * 0.399999976f + 0.599999964f;
    *t = (unsigned short)(*t + 0x444);
}

void opt_page4_spawn_pulsing_icon(void)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->update = opt_page4_tick_pulsing_icon;
        o->active = 1;
        o->slot = 0;
        o->kind = 0;
        o->visible = 1;
        o->flags = 0x40F;
        o->prio = 0;
        o->pos.x = o->pos.y = o->pos.z = 0.0f;
        o->rot.x = o->rot.y = o->rot.z = 0;
        obj_part_set_model(o->part[0], ((char *)&g_res_art_model), k_opt_page4_pulsing_icons[o->kind].model);
        o->part[0]->active = 1;
        o->part[0]->f01 = 0;
        o->part[0]->flags = 15;
        o->part[0]->pos = k_opt_page4_pulsing_icons[o->kind].pos;
    }
}

int opt_page4_pad_pressed(char port, int mask)
{
    switch (port) {
    case 0:
        if ((g_pad_state[0].btn[0] & mask) || (g_pad_state[1].btn[0] & mask)) {
            return 1;
        }
        break;
    case 1:
        if ((g_pad_state[0].btn[1] & mask) || (g_pad_state[1].btn[1] & mask)) {
            return 1;
        }
        break;
    case 2:
        if ((g_pad_state[0].btn[2] & mask) || (g_pad_state[1].btn[2] & mask)) {
            return 1;
        }
        break;
    }
    return 0;
}

int pad_get_start_mask(void)
{
    struct G *g = (struct G *)g_pad_state;

    if ((g->a & 8) && (g->b & 8))
        return 3;
    if (g->a & 8)
        return 1;
    if (g->b & 8)
        return 2;
    return 0;
}
