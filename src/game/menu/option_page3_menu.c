/* @unit 0c01ae48-0c01b66c -extra=a=400 */
/* Omake page 3: the viewer of the unlocked endings */

#include "game/game.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    signed char mode, phase, f2, f3;
    short mask;
    short angle;
    unsigned char sel;
    unsigned char cur_x;
    unsigned char cur_y;
    char pad;
} Page3Work;

typedef struct {
    Vec3 pos;
    signed char model;
    char pad[3];
} PartInit;

typedef struct {
    char p0[8];
    void **models;
} ResBank;

typedef struct {
    char pad[8];
    unsigned short a0;
    unsigned short a1;
    unsigned short a2;
    char pad2[6];
} PadEntry;

typedef struct {
    char p0;
    unsigned char scene_phase;
    char p2[4];
    unsigned char viewer_phase;
} GameWorkSub;

extern Page3Work g_opt_page3_work;
#define g_work g_opt_page3_work
extern short g_ending_unlock_flags;
#define ending_unlock_flags g_ending_unlock_flags
extern signed char k_opt_page3_cursor_moves[5][6][2];
extern signed char k_opt_page3_ending_ids[3][4];
extern PartInit k_opt_page3_ending_icons[11];
extern PartInit k_opt_page3_name_labels[2];

extern GameState g_game_state;
extern GameWork g_game_work;
extern struct {
    unsigned int x, y, z;
} g_screen_fade_rgb;
extern ResBank g_res_art_model;
extern PadEntry g_pad_state[2];

extern void *memset(void *, int, unsigned int);
extern void fxslot_setup_scene_lights(int a, int b);
extern void game_reset_objects(void);
extern void bgm_stop_streams(void);
extern void snd_stop_port(int a);
extern void cam_request_mode(int a, int b, int c);
extern void res_switch_scene(int id);
extern void snd_play_side_se(int side, int se);
extern void opt_page_leave_reset(void);
extern void obj_tick_class(int cls);
extern void obj_update_matrices_class(int cls);
extern void ending_main(void);
extern void ending_scene_main(void);
extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern void obj_part_change_model(ObjPart *p, void *res, int id);
extern float math_sin_angle16(int a);
extern void mdl_vtx_iter_begin(void *mdl, void *work);
extern int mdl_vtx_iter_next(void);
extern void mdl_vtx_get_uv(float *u, float *v);
extern void mdl_vtx_set_uv(float *u, float *v);

void opt_page3_tick_ending_icon(GameObject *o);
void opt_page3_spawn_ending_icon(short mask, signed char id);
void opt_page3_tick_name_label(GameObject *o);
void opt_page3_spawn_name_label(short mask);
void opt_page3_tick_bg_scroll(GameObject *o);
void opt_page3_spawn_bg_scroll(short mask);
void opt_page3_run_objects_in_mask(short mask);
signed char opt_page3_obj_in_mask(GameObject *o);
short opt_page3_is_ending_unlocked(signed char id);
signed char opt_page3_pad_pressed(signed char type, int btn);
void opt_page3_move_cursor(void);

void opt_page3_init(void)
{
    memset(&g_work, 0, sizeof(g_work));
    g_work.cur_y = 1;
    g_work.cur_x = 1;
}

/* Runs the ending viewer. The grid picks an ending that has been seen; A plays it with
   ending_main, or the staff roll with ending_scene_main for the last entry, and B leaves.
   viewer_step/viewer_phase let those two tell the viewer when they are done. */
void opt_page3_main(void)
{
    signed char *phase;
    signed char *mode;
    signed char i;
    int saved;

    mode = &g_work.mode;
    /* never runs: steers SHC's register and scheduling choices (README.md) */
    if (0U) {
        g_work.phase = 0;
    }
    /* never runs: steers SHC's register and scheduling choices (README.md) */
    if (0U) {
        g_game_state.mode[0] = 0;
    }
    switch (phase = &g_work.phase, *mode) {
    case 0:
        (*mode)++;
        g_work.phase = 0;
        fxslot_setup_scene_lights(SCENE_LIGHTS_MENU, 0);
        g_screen_fade_rgb.x = g_screen_fade_rgb.y = g_screen_fade_rgb.z = 0;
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
        opt_page3_spawn_bg_scroll(0);
    case 1:
        switch (g_work.phase) {
        case 0:
            g_work.phase++;
            opt_page3_run_objects_in_mask(15);
            opt_page3_spawn_name_label(1);
            for (i = 0; i < 11; i++) {
                opt_page3_spawn_ending_icon(1, i);
            }
            break;
        case 1:
            g_work.angle += 1456;
            opt_page3_move_cursor();
            if (opt_page3_pad_pressed(PAD_TRIG, BTN_A) &&
                opt_page3_is_ending_unlocked(g_work.sel)) {
                snd_play_side_se(0, SE_MENU_CONFIRM);
                if (g_work.sel == 10) {
                    g_work.mode = 3;
                    g_work.phase = 0;
                } else {
                    g_work.mode = 2;
                    g_work.phase = 0;
                    if (((volatile PadEntry *)g_pad_state)->a2 & BTN_A)
                        g_game_state.vs_kind = SLOT_MASK_P1;
                    else
                        g_game_state.vs_kind = SLOT_MASK_P2;
                }
            } else if (opt_page3_pad_pressed(PAD_TRIG, BTN_B)) {
                snd_play_side_se(0, SE_MENU_CONFIRM);
                opt_page_leave_reset();
            }
            break;
        }
        obj_tick_class(OBJ_CLASS_FX);
        obj_update_matrices_class(OBJ_CLASS_FX);
        break;
    case 2:
        switch (*phase) {
        case 0:
            g_game_state.mode[0] = 0;
            g_game_state.ending = g_work.sel;
            g_work.phase++;
        case 1:
            g_game_work.ending_viewer = 1;
            ending_main();
            if (g_game_work.ending_viewer != 1)
                g_work.mode = 0;
            g_game_work.ending_viewer = 0;
            break;
        }
        break;
    case 3:
        switch (*phase) {
        case 0:
            g_game_state.ending = 0;
            res_switch_scene(RES_SCENE_ENDING);
            g_game_work.step[6] = 0;
            g_work.phase++;
        case 1: {
            GameWorkSub *sub = &(*(GameWorkSub *)g_game_work.step);
            unsigned char *scene_phase = &sub->scene_phase;
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U) {
                sub = 0;
            }
            saved = *scene_phase;
            *scene_phase = sub->viewer_phase;
            g_game_work.ending_viewer = 1;
            ending_scene_main();
            g_game_work.ending_viewer = 0;
            {
                GameWorkSub *sub2 = &(*(GameWorkSub *)g_game_work.step);
                sub2->viewer_phase = sub2->scene_phase;
            }
            g_game_work.step[1] = saved;
            if (g_game_work.step[6] == 0)
                g_work.mode = 0;
        } break;
        }
        break;
    }
}

/* Pulses the selected icon of the ending viewer page */
void opt_page3_tick_ending_icon(GameObject *obj)
{
    ObjPart *part = obj->part[0];

    if (obj->kind == g_work.sel) {
        part->scale.x = part->scale.y = part->scale.z =
            1.0999999f + math_sin_angle16(g_work.angle) * 0.099999994f;
        part->pos.z = 150.0f;
    } else {
        part->scale.x = part->scale.y = part->scale.z = 1.0f;
        part->pos.z = 50.0f;
    }
    if (opt_page3_obj_in_mask(obj))
        obj_destroy(obj);
}

/* Spawns one icon of the ending viewer page, blank while locked */
void opt_page3_spawn_ending_icon(short mask, signed char kind)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->update = opt_page3_tick_ending_icon;
        obj->active = 1;
        obj->slot = 1;
        obj->visible = 1;
        obj->kind = kind;
        obj->flags = DRAW_POS_ROT;
        obj->prio = 0;
        obj->pos.x = obj->pos.y = obj->pos.z = 0.0f;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->count_c = mask;
        obj->part[0]->active = 1;
        obj->part[0]->timer = 0;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE;
        if (opt_page3_is_ending_unlocked(kind))
            obj_part_set_model(obj->part[0], &g_res_art_model,
                               k_opt_page3_ending_icons[kind].model);
        else
            obj_part_set_model(obj->part[0], &g_res_art_model, 11);
        obj->part[0]->scale.x = obj->part[0]->scale.y = obj->part[0]->scale.z = 1.0f;
        obj->part[0]->pos = k_opt_page3_ending_icons[kind].pos;
    }
}

/* Shows the name of the selected ending or the locked label */
void opt_page3_tick_name_label(GameObject *obj)
{
    if (opt_page3_is_ending_unlocked(*(signed char *)&g_work.sel))
        obj_part_change_model(obj->part[1], &g_res_art_model, *(signed char *)&g_work.sel + 14);
    else
        obj_part_change_model(obj->part[1], &g_res_art_model, 25);
    if (opt_page3_obj_in_mask(obj))
        obj_destroy(obj);
}

/* Spawns the two-part name label of the ending viewer page */
void opt_page3_spawn_name_label(short mask)
{
    GameObject *obj;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 2, 0)) != 0) {
        obj->update = opt_page3_tick_name_label;
        obj->active = 1;
        obj->slot = 0;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = 0;
        obj->pos.x = obj->pos.y = obj->pos.z = 0.0f;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->count_c = mask;
        for (i = 0; i < 2; i++) {
            obj->part[i]->active = 1;
            obj->part[i]->timer = 0;
            obj->part[i]->flags = DRAW_POS_ROT_SCALE;
            obj_part_set_model(obj->part[i], &g_res_art_model, k_opt_page3_name_labels[i].model);
            obj->part[i]->scale.x = obj->part[i]->scale.y = obj->part[i]->scale.z = 1.0f;
            obj->part[i]->pos = k_opt_page3_name_labels[i].pos;
        }
    }
}

void opt_page3_tick_bg_scroll(GameObject *obj)
{
    float tex_u, tex_v;

    if ((obj->vel.x = obj->vel.x + 0.000999999931f) >= 1.0f)
        obj->vel.x -= 1.0f;
    mdl_vtx_iter_begin(g_res_art_model.models[26], ((void *)obj->part[0]->model));
    while (mdl_vtx_iter_next() == 0) {
        mdl_vtx_get_uv(&tex_u, &tex_v);
        tex_u += obj->vel.x;
        tex_v += obj->vel.x;
        mdl_vtx_set_uv(&tex_u, &tex_v);
    }
    opt_page3_obj_in_mask(obj);
}

void opt_page3_spawn_bg_scroll(short mask)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->update = opt_page3_tick_bg_scroll;
        obj->active = 1;
        obj->slot = 2;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = 0;
        obj->pos.x = obj->pos.y = obj->pos.z = 0.0f;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->vel.x = 0.0f;
        obj->count_c = mask;
        obj->part[0]->active = 1;
        obj->part[0]->timer = 0;
        obj->part[0]->flags = DRAW_POS_ROT;
        obj_part_set_model(obj->part[0], &g_res_art_model, 13);
    }
}

void opt_page3_run_objects_in_mask(short mask)
{
    g_work.mask = mask;
    obj_tick_class(OBJ_CLASS_FX);
    g_work.mask = 0;
}

signed char opt_page3_obj_in_mask(GameObject *obj)
{
    if (obj->count_c & g_work.mask)
        return 1;
    return 0;
}

/* Tests the unlock bit of an ending (staff roll needs any bit) */
short opt_page3_is_ending_unlocked(signed char ending)
{
    short flags = ending_unlock_flags;
    if (ending == CHARA_VALGAS_BOSS)
        return flags;
    return flags & (1 << ending);
}

/* Tests held, pressed or repeated buttons on either pad for option page 3 */
signed char opt_page3_pad_pressed(signed char type, int buttons)
{
    switch (type) {
    case PAD_HELD:
        if ((g_pad_state[0].a0 & buttons) || (g_pad_state[1].a0 & buttons))
            return 1;
        break;
    case PAD_PREV:
        if ((g_pad_state[0].a1 & buttons) || (g_pad_state[1].a1 & buttons))
            return 1;
        break;
    case PAD_TRIG:
        if ((g_pad_state[0].a2 & buttons) || (g_pad_state[1].a2 & buttons))
            return 1;
        break;
    }
    return 0;
}

/* Moves the ending viewer cursor on its grid */
void opt_page3_move_cursor(void)
{
    if (opt_page3_pad_pressed(PAD_TRIG, BTN_RIGHT)) {
        if (g_work.cur_y == 3 && g_work.cur_x == 3)
            g_work.cur_x = 0;
        g_work.cur_x++;
        snd_play_side_se(0, SE_MENU_MOVE);
    }
    if (opt_page3_pad_pressed(PAD_TRIG, BTN_LEFT)) {
        if (g_work.cur_y == 3 && g_work.cur_x == 4)
            g_work.cur_x = 3;
        g_work.cur_x--;
        snd_play_side_se(0, SE_MENU_MOVE);
    }
    if (opt_page3_pad_pressed(PAD_TRIG, BTN_DOWN)) {
        g_work.cur_y++;
        snd_play_side_se(0, SE_MENU_MOVE);
    }
    if (opt_page3_pad_pressed(PAD_TRIG, BTN_UP)) {
        g_work.cur_y--;
        snd_play_side_se(0, SE_MENU_MOVE);
    }
    g_work.cur_y = k_opt_page3_cursor_moves[(signed char)g_work.cur_y][g_work.cur_x][0];
    g_work.cur_x = k_opt_page3_cursor_moves[(signed char)g_work.cur_y][g_work.cur_x][1];
    g_work.sel = k_opt_page3_ending_ids[g_work.cur_y - 1][g_work.cur_x - 1];
}
