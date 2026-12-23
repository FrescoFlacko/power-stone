/* @unit 0c019bf4-0c01a42c -extra=a=400 */

#include "game/game.h"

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
    signed char *st = &g_work.phase[0];
    switch (*st) {
    case 0:
        (*st)++;
        fxslot_setup_scene_lights(3, 0);
        g_screen_fade_rgb.x = g_screen_fade_rgb.y = g_screen_fade_rgb.z = 0;
        game_reset_objects();
        cam_request_mode(28, 0, 240);
        res_switch_scene(14);
        opt_page1_spawn_bg_scroll(0);
    case 1:
        st = &g_work.phase[1];
        switch (*st) {
        case 0:
            (*st)++;
            opt_page1_run_objects_in_mask(15);
            opt_page1_spawn_cursor_pulse(1);
            break;
        case 1:
            if (opt_page1_pad_pressed(16)) {
                snd_play_side_se(0, 75);
                if (--g_work.sel < 0)
                    g_work.sel = 2;
            } else if (opt_page1_pad_pressed(32)) {
                snd_play_side_se(0, 75);
                g_work.sel = (g_work.sel + 1) % 3;
            }
            if (opt_page1_pad_pressed(4)) {
                g_work.phase[0]++;
                g_work.phase[1] = 0;
                snd_play_side_se(0, 77);
            } else if (opt_page1_pad_pressed(2)) {
                opt_page_leave_reset();
                snd_play_side_se(0, 77);
            }
            break;
        }
        break;
    case 2:
        opt_page1_submenu_main();
        break;
    }
    obj_tick_class(5);
    obj_update_matrices_class(5);
}

void opt_page1_submenu_main(void)
{
    signed char *st = &g_work.phase[1];
    switch (*st) {
    case 0:
        (*st)++;
        g_work.idx = 0;
        opt_page1_run_objects_in_mask(1);
        opt_page1_spawn_menu_rows(14);
    case 1:
        if (opt_page1_pad_pressed(128)) {
            snd_play_side_se(0, 76);
            g_work.idx = (g_work.idx + 1) % k_opt_page1_item_counts[g_work.sel];
        } else if (opt_page1_pad_pressed(64)) {
            snd_play_side_se(0, 76);
            if (--g_work.idx < 0)
                g_work.idx = k_opt_page1_item_counts[g_work.sel] - 1;
        }
        if (opt_page1_pad_pressed(2)) {
            snd_play_side_se(0, 77);
            g_work.phase[0]--;
            g_work.phase[1] = g_work.phase[2] = g_work.phase[3] = 0;
        }
        break;
    }
}

void opt_page1_tick_menu_rows(GameObject *o)
{
    signed char idx = g_work.idx;
    if (o->f0f != idx) {
        o->f0f = idx;
        obj_part_change_model(o->part[3], &g_res_art_model, (g_work.idx + 1) % 10 + 12);
        o->part[2]->active = (g_work.idx + 1 >= 10) ? 1 : 0;
        obj_part_change_model(o->part[2], &g_res_art_model, (g_work.idx + 1) / 10 + 12);
        if (g_work.sel == 0) {
            obj_part_change_model(o->part[4], &g_res_art_model, k_opt_page1_row_models[g_work.idx][0]);
            if (o->f0e != k_opt_page1_row_models[g_work.idx][2]) {
                o->f0e = k_opt_page1_row_models[g_work.idx][2];
                opt_page1_selection = k_opt_page1_row_models[g_work.idx][2];
                res_switch_scene(15);
            }
            o->part[5]->active = 1;
            obj_part_set_model(o->part[5], &g_res_art_art, k_opt_page1_row_models[g_work.idx][1]);
        } else {
            obj_part_change_model(o->part[4], &g_res_art_model, k_opt_page1_first_models[g_work.sel] + g_work.idx);
            o->part[5]->active = 1;
            if (o->f0e == 99) {
                o->f0e = 0;
                opt_page1_selection = g_work.sel + 7;
                res_switch_scene(15);
            }
            o->part[5]->active = 1;
            obj_part_set_model(o->part[5], &g_res_art_art, g_work.idx);
        }
    }
    if (opt_page1_obj_in_mask(o))
        obj_destroy(o);
}

void opt_page1_spawn_menu_rows(short mask)
{
    GameObject *o;
    int i;
    PartInit *t;

    if ((o = obj_create(5, 1, 6, 0)) != 0) {
        o->update = opt_page1_tick_menu_rows;
        o->active = 1;
        o->slot = 2;
        o->visible = 1;
        o->flags = 15;
        o->prio = 0;
        o->pos.x = o->pos.y = o->pos.z = 0.0f;
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->count_c = mask;
        o->f0e = 99;
        o->f0f = 99;
        t = k_opt_page1_row_parts[g_work.sel];
        for (i = 0; i < 5; i++) {
            o->part[i]->active = 1;
            o->part[i]->f01 = 0;
            o->part[i]->flags = 31;
            obj_part_set_model(o->part[i], &g_res_art_model, t->model);
            o->part[i]->scale.x = o->part[i]->scale.y = o->part[i]->scale.z = 1.0f;
            o->part[i]->pos = t->pos;
            t++;
        }
        o->part[5]->active = 0;
        o->part[5]->f01 = 0;
        o->part[5]->flags = 15;
    }
}

void opt_page1_tick_cursor_pulse(GameObject *o)
{
    int i;
    ObjPart *p;

    g_work.angle += 1456;
    for (i = 0; i < 3; i++) {
        p = o->part[i + 2];
        if (g_work.sel == i) {
            p->scale.x = p->scale.y = p->scale.z =
                1.0999999f + math_sin_angle16(g_work.angle) * 0.099999994f;
            p->pos.z = 150.0f;
        } else {
            p->scale.x = p->scale.y = p->scale.z = 1.0f;
            p->pos.z = 50.0f;
        }
    }
    obj_part_change_model(o->part[1], &g_res_art_model, g_work.sel + 5);
    if (opt_page1_obj_in_mask(o))
        obj_destroy(o);
}

void opt_page1_spawn_cursor_pulse(short mask)
{
    GameObject *o;
    int i;

    if ((o = obj_create(5, 1, 5, 0)) != 0) {
        o->update = opt_page1_tick_cursor_pulse;
        o->active = 1;
        o->slot = 2;
        o->visible = 1;
        o->flags = 15;
        o->prio = 0;
        o->pos.x = o->pos.y = o->pos.z = 0.0f;
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->count_c = mask;
        for (i = 0; i < 5; i++) {
            o->part[i]->active = 1;
            o->part[i]->f01 = 0;
            o->part[i]->flags = 31;
            obj_part_set_model(o->part[i], &g_res_art_model, k_opt_page1_cursor_parts[i].model);
            o->part[i]->scale.x = o->part[i]->scale.y = o->part[i]->scale.z = 1.0f;
            o->part[i]->pos = k_opt_page1_cursor_parts[i].pos;
        }
    }
}

void opt_page1_tick_bg_scroll(GameObject *o)
{
    float u, v;

    if ((o->vel.x = o->vel.x + 0.000999999931f) >= 1.0f)
        o->vel.x -= 1.0f;
    mdl_vtx_iter_begin(g_res_art_model.models[58], ((void *)o->part[0]->model));
    while (mdl_vtx_iter_next() == 0) {
        mdl_vtx_get_uv(&u, &v);
        u += o->vel.x;
        v += o->vel.x;
        mdl_vtx_set_uv(&u, &v);
    }
    opt_page1_obj_in_mask(o);
}

void opt_page1_spawn_bg_scroll(short mask)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->update = opt_page1_tick_bg_scroll;
        o->active = 1;
        o->slot = 2;
        o->visible = 1;
        o->flags = 15;
        o->prio = 0;
        o->pos.x = o->pos.y = o->pos.z = 0.0f;
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->vel.x = 0.0f;
        o->count_c = mask;
        o->part[0]->active = 1;
        o->part[0]->f01 = 0;
        o->part[0]->flags = 15;
        obj_part_set_model(o->part[0], &g_res_art_model, 4);
    }
}

void opt_page1_run_objects_in_mask(short mask)
{
    g_work.mask = mask;
    obj_tick_class(5);
    g_work.mask = 0;
}

signed char opt_page1_obj_in_mask(GameObject *o)
{
    if (o->count_c & g_work.mask)
        return 1;
    return 0;
}

signed char opt_page1_pad_pressed(int btn)
{
    if (((*(unsigned short *)&(*(PadButtons *)g_pad_state).release) & btn) ||
        ((*(PadButtons *)g_pad_state).angle & btn))
        return 1;
    return 0;
}
