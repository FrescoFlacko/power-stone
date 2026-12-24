/* @unit 0c01b66c-0c01b9f4 -extra=a=400 */
/* Omake page 4, and the mask of pads pressing START */
#define OWN_g_pad_state
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
#define SPR(n) (g_spr_bank_player_fx + (signed char)((n)*SPR_BANK_SIZE))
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
        fxslot_setup_scene_lights(SCENE_LIGHTS_MENU, 0);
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
        cam_request_mode(CAM_MODE_FIXED, 0, CAM_PRIORITY_MENU);
        res_switch_scene(RES_SCENE_ART_MODEL);
        opt_page4_spawn_static_icon(kind);
        opt_page4_spawn_pulsing_icon();
        g_opt_page4_step[0]++;
    case 1:
        if ((mask = pad_get_start_mask()) != 0) {
            menu_option_set_player_side(mask);
            snd_play_side_se(0, SE_MENU_CONFIRM);
            g_menu_option_work.kind = kind + OMAKE_SCREEN_START_MODE_1;
            g_menu_option_work.page = 3;
        } else if ((char)opt_page4_pad_pressed(PAD_TRIG, BTN_B)) {
            snd_play_side_se(0, SE_MENU_CONFIRM);
            opt_page_leave_reset();
        }
        obj_tick_class(OBJ_CLASS_FX);
        obj_update_matrices_class(OBJ_CLASS_FX);
        break;
    }
}

/* Empty tick of the static icons on option page 4 */
void opt_page4_tick_static_icon(GameObject *obj)
{
}

/* Spawns one static icon of option page 4 */
void opt_page4_spawn_static_icon(char kind)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->update = opt_page4_tick_static_icon;
        obj->active = 1;
        obj->slot = 0;
        obj->kind = kind;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = 0;
        obj->pos.x = obj->pos.y = obj->pos.z = 0.0f;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj_part_set_model(obj->part[0], ((char *)&g_res_art_model),
                           k_opt_page4_static_icons[obj->kind].model);
        obj->part[0]->active = 1;
        obj->part[0]->timer = 0;
        obj->part[0]->flags = DRAW_POS_ROT;
        obj->part[0]->pos = k_opt_page4_static_icons[obj->kind].pos;
    }
}

/* Pulses the transparency of the highlighted icon on option page 4 */
void opt_page4_tick_pulsing_icon(GameObject *obj)
{
    int *angle = (int *)&obj->timer;
    obj->alpha = math_sin_angle16(*angle) * 0.399999976f + 0.599999964f;
    *angle = (unsigned short)(*angle + 0x444);
}

/* Spawns the pulsing icon of option page 4 */
void opt_page4_spawn_pulsing_icon(void)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->update = opt_page4_tick_pulsing_icon;
        obj->active = 1;
        obj->slot = 0;
        obj->kind = 0;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT | DRAW_ALPHA;
        obj->prio = 0;
        obj->pos.x = obj->pos.y = obj->pos.z = 0.0f;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj_part_set_model(obj->part[0], ((char *)&g_res_art_model),
                           k_opt_page4_pulsing_icons[obj->kind].model);
        obj->part[0]->active = 1;
        obj->part[0]->timer = 0;
        obj->part[0]->flags = DRAW_POS_ROT;
        obj->part[0]->pos = k_opt_page4_pulsing_icons[obj->kind].pos;
    }
}

/* Tests held, pressed or repeated buttons on either pad for option page 4 */
int opt_page4_pad_pressed(char port, int mask)
{
    switch (port) {
    case PAD_HELD:
        if ((g_pad_state[0].btn[0] & mask) || (g_pad_state[1].btn[0] & mask)) {
            return 1;
        }
        break;
    case PAD_PREV:
        if ((g_pad_state[0].btn[1] & mask) || (g_pad_state[1].btn[1] & mask)) {
            return 1;
        }
        break;
    case PAD_TRIG:
        if ((g_pad_state[0].btn[2] & mask) || (g_pad_state[1].btn[2] & mask)) {
            return 1;
        }
        break;
    }
    return 0;
}

int pad_get_start_mask(void)
{
    struct G *pads = (struct G *)g_pad_state;

    if ((pads->a & BTN_START) && (pads->b & BTN_START))
        return 3;
    if (pads->a & BTN_START)
        return 1;
    if (pads->b & BTN_START)
        return 2;
    return 0;
}
