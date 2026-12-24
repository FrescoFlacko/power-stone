/* @unit 0c019bf4-0c01a42c -extra=a=400 */
/* Omake page 1: a list of rows with a submenu */

#include "game/game.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    signed char phase[4];
    short mask;
    signed char sel;
    signed char idx;
    short angle;
} Page1Work;

typedef struct {
    Vec3 pos;
    signed char model;
    char pad[3];
} PartInit;

typedef struct {
    char p0[8];
    void **models;
} ResBank;

extern Page1Work g_opt_page1_work;
#define g_work g_opt_page1_work
extern signed char g_opt_page1_selection;
#define opt_page1_selection g_opt_page1_selection

extern Rot3 g_screen_fade_rgb;
extern ResBank g_res_art_model;
extern int g_res_art_art;
extern PadState g_pad_state[];

extern signed char k_opt_page1_item_counts[];
extern signed char k_opt_page1_first_models[];
extern signed char k_opt_page1_row_models[20][3];
extern PartInit *k_opt_page1_row_parts[];
extern PartInit k_opt_page1_cursor_parts[];

extern void *memset(void *, int, unsigned int);
extern void fxslot_setup_scene_lights(int a, int b);
extern void game_reset_objects(void);
extern void cam_request_mode(int a, int b, int c);
extern void res_switch_scene(int id);
extern void snd_play_side_se(int side, int se);
extern void opt_page_leave_reset(void);
extern void obj_tick_class(int cls);
extern void obj_update_matrices_class(int cls);
extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern void obj_part_change_model(ObjPart *p, void *res, int id);
extern float math_sin_angle16(int a);
extern void mdl_vtx_iter_begin(void *mdl, void *work);
extern int mdl_vtx_iter_next(void);
extern void mdl_vtx_get_uv(float *u, float *v);
extern void mdl_vtx_set_uv(float *u, float *v);

void opt_page1_submenu_main(void);
void opt_page1_spawn_menu_rows(short mask);
void opt_page1_spawn_cursor_pulse(short mask);
void opt_page1_spawn_bg_scroll(short mask);
void opt_page1_run_objects_in_mask(short mask);
signed char opt_page1_obj_in_mask(GameObject *o);
signed char opt_page1_pad_pressed(int btn);

void opt_page1_init(void)
{
    memset(&g_work, 0, sizeof(g_work));
}

void opt_page1_main(void)
{
    signed char *phase = &g_work.phase[0];
    switch (*phase) {
    case 0:
        (*phase)++;
        fxslot_setup_scene_lights(SCENE_LIGHTS_MENU, 0);
        g_screen_fade_rgb.x = g_screen_fade_rgb.y = g_screen_fade_rgb.z = 0;
        game_reset_objects();
        cam_request_mode(CAM_MODE_FIXED, 0, CAM_PRIORITY_MENU);
        res_switch_scene(RES_SCENE_ART_MODEL);
        opt_page1_spawn_bg_scroll(0);
    case 1:
        phase = &g_work.phase[1];
        switch (*phase) {
        case 0:
            (*phase)++;
            opt_page1_run_objects_in_mask(15);
            opt_page1_spawn_cursor_pulse(1);
            break;
        case 1:
            if (opt_page1_pad_pressed(BTN_UP)) {
                snd_play_side_se(0, SE_MENU_MOVE);
                if (--g_work.sel < 0)
                    g_work.sel = 2;
            } else if (opt_page1_pad_pressed(BTN_DOWN)) {
                snd_play_side_se(0, SE_MENU_MOVE);
                g_work.sel = (g_work.sel + 1) % 3;
            }
            if (opt_page1_pad_pressed(BTN_A)) {
                g_work.phase[0]++;
                g_work.phase[1] = 0;
                snd_play_side_se(0, SE_MENU_CONFIRM);
            } else if (opt_page1_pad_pressed(BTN_B)) {
                opt_page_leave_reset();
                snd_play_side_se(0, SE_MENU_CONFIRM);
            }
            break;
        }
        break;
    case 2:
        opt_page1_submenu_main();
        break;
    }
    obj_tick_class(OBJ_CLASS_FX);
    obj_update_matrices_class(OBJ_CLASS_FX);
}

/* Runs the row selection of an opened option page 1 submenu */
void opt_page1_submenu_main(void)
{
    signed char *phase = &g_work.phase[1];
    switch (*phase) {
    case 0:
        (*phase)++;
        g_work.idx = 0;
        opt_page1_run_objects_in_mask(1);
        opt_page1_spawn_menu_rows(14);
    case 1:
        if (opt_page1_pad_pressed(BTN_RIGHT)) {
            snd_play_side_se(0, SE_MENU_CHANGE);
            g_work.idx = (g_work.idx + 1) % k_opt_page1_item_counts[g_work.sel];
        } else if (opt_page1_pad_pressed(BTN_LEFT)) {
            snd_play_side_se(0, SE_MENU_CHANGE);
            if (--g_work.idx < 0)
                g_work.idx = k_opt_page1_item_counts[g_work.sel] - 1;
        }
        if (opt_page1_pad_pressed(BTN_B)) {
            snd_play_side_se(0, SE_MENU_CONFIRM);
            g_work.phase[0]--;
            g_work.phase[1] = g_work.phase[2] = g_work.phase[3] = 0;
        }
        break;
    }
}

void opt_page1_tick_menu_rows(GameObject *obj)
{
    signed char idx = g_work.idx;
    if (obj->work_d != idx) {
        obj->work_d = idx;
        obj_part_change_model(obj->part[3], &g_res_art_model, (g_work.idx + 1) % 10 + 12);
        obj->part[2]->active = (g_work.idx + 1 >= 10) ? 1 : 0;
        obj_part_change_model(obj->part[2], &g_res_art_model, (g_work.idx + 1) / 10 + 12);
        if (g_work.sel == 0) {
            obj_part_change_model(obj->part[4], &g_res_art_model,
                                  k_opt_page1_row_models[g_work.idx][0]);
            if (obj->work_c != k_opt_page1_row_models[g_work.idx][2]) {
                obj->work_c = k_opt_page1_row_models[g_work.idx][2];
                opt_page1_selection = k_opt_page1_row_models[g_work.idx][2];
                res_switch_scene(RES_SCENE_ART);
            }
            obj->part[5]->active = 1;
            obj_part_set_model(obj->part[5], &g_res_art_art, k_opt_page1_row_models[g_work.idx][1]);
        } else {
            obj_part_change_model(obj->part[4], &g_res_art_model,
                                  k_opt_page1_first_models[g_work.sel] + g_work.idx);
            obj->part[5]->active = 1;
            if (obj->work_c == 99) {
                obj->work_c = 0;
                opt_page1_selection = g_work.sel + 7;
                res_switch_scene(RES_SCENE_ART);
            }
            obj->part[5]->active = 1;
            obj_part_set_model(obj->part[5], &g_res_art_art, g_work.idx);
        }
    }
    if (opt_page1_obj_in_mask(obj))
        obj_destroy(obj);
}

void opt_page1_spawn_menu_rows(short mask)
{
    GameObject *obj;
    int i;
    PartInit *row_part;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 6, 0)) != 0) {
        obj->update = opt_page1_tick_menu_rows;
        obj->active = 1;
        obj->slot = 2;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = 0;
        obj->pos.x = obj->pos.y = obj->pos.z = 0.0f;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->count_c = mask;
        obj->work_c = 99;
        obj->work_d = 99;
        row_part = k_opt_page1_row_parts[g_work.sel];
        for (i = 0; i < 5; i++) {
            obj->part[i]->active = 1;
            obj->part[i]->timer = 0;
            obj->part[i]->flags = DRAW_POS_ROT_SCALE;
            obj_part_set_model(obj->part[i], &g_res_art_model, row_part->model);
            obj->part[i]->scale.x = obj->part[i]->scale.y = obj->part[i]->scale.z = 1.0f;
            obj->part[i]->pos = row_part->pos;
            row_part++;
        }
        obj->part[5]->active = 0;
        obj->part[5]->timer = 0;
        obj->part[5]->flags = DRAW_POS_ROT;
    }
}

void opt_page1_tick_cursor_pulse(GameObject *obj)
{
    int i;
    ObjPart *part;

    g_work.angle += 1456;
    for (i = 0; i < 3; i++) {
        part = obj->part[i + 2];
        if (g_work.sel == i) {
            part->scale.x = part->scale.y = part->scale.z =
                1.0999999f + math_sin_angle16(g_work.angle) * 0.099999994f;
            part->pos.z = 150.0f;
        } else {
            part->scale.x = part->scale.y = part->scale.z = 1.0f;
            part->pos.z = 50.0f;
        }
    }
    obj_part_change_model(obj->part[1], &g_res_art_model, g_work.sel + 5);
    if (opt_page1_obj_in_mask(obj))
        obj_destroy(obj);
}

void opt_page1_spawn_cursor_pulse(short mask)
{
    GameObject *obj;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 5, 0)) != 0) {
        obj->update = opt_page1_tick_cursor_pulse;
        obj->active = 1;
        obj->slot = 2;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = 0;
        obj->pos.x = obj->pos.y = obj->pos.z = 0.0f;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->count_c = mask;
        for (i = 0; i < 5; i++) {
            obj->part[i]->active = 1;
            obj->part[i]->timer = 0;
            obj->part[i]->flags = DRAW_POS_ROT_SCALE;
            obj_part_set_model(obj->part[i], &g_res_art_model, k_opt_page1_cursor_parts[i].model);
            obj->part[i]->scale.x = obj->part[i]->scale.y = obj->part[i]->scale.z = 1.0f;
            obj->part[i]->pos = k_opt_page1_cursor_parts[i].pos;
        }
    }
}

void opt_page1_tick_bg_scroll(GameObject *obj)
{
    float tex_u, tex_v;

    if ((obj->vel.x = obj->vel.x + 0.000999999931f) >= 1.0f)
        obj->vel.x -= 1.0f;
    mdl_vtx_iter_begin(g_res_art_model.models[58], ((void *)obj->part[0]->model));
    while (mdl_vtx_iter_next() == 0) {
        mdl_vtx_get_uv(&tex_u, &tex_v);
        tex_u += obj->vel.x;
        tex_v += obj->vel.x;
        mdl_vtx_set_uv(&tex_u, &tex_v);
    }
    opt_page1_obj_in_mask(obj);
}

void opt_page1_spawn_bg_scroll(short mask)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->update = opt_page1_tick_bg_scroll;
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
        obj_part_set_model(obj->part[0], &g_res_art_model, 4);
    }
}

void opt_page1_run_objects_in_mask(short mask)
{
    g_work.mask = mask;
    obj_tick_class(OBJ_CLASS_FX);
    g_work.mask = 0;
}

signed char opt_page1_obj_in_mask(GameObject *obj)
{
    if (obj->count_c & g_work.mask)
        return 1;
    return 0;
}

signed char opt_page1_pad_pressed(int buttons)
{
    if (((*(unsigned short *)&(*(PadButtons *)g_pad_state).release) & buttons) ||
        ((*(PadButtons *)g_pad_state).angle & buttons))
        return 1;
    return 0;
}
