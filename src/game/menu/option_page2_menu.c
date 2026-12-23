/* @unit 0c01a42c-0c01ae48 -extra=a=400 */
#include "game/globals.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
typedef struct {
    signed char state[4];
    short mask;
    signed char cur;
    signed char sel;
    signed char prev;
    signed char wait;
    short angle;
} OptPage2;
typedef struct {
    Vec3 pos;
    signed char id;
    char p0d[3];
} OptItem;

extern OptPage2 g_opt_page2_work;
extern Rot3 g_screen_fade_rgb;
extern int g_res_art_model;
typedef struct {
    char p000[0x1ac];
    void *f1ac;
} ResScene;
typedef struct {
    void **p;
} ResPtr;
extern ResPtr g_res_option_bg_models;
extern OptItem k_opt_page2_spawn_category_icons_pos[];
extern struct {
    signed char a[16];
} k_opt_page2_bgm_ids;
extern struct {
    signed char *a[12];
} k_opt_page2_sound_ids;

extern void *memset(void *, int, unsigned int);
extern void fxslot_setup_scene_lights(int, int);
extern void game_reset_objects(void);
extern void bgm_stop_all(void);
extern void bgm_stop_slot(char);
extern void bgm_play_by_index(char);
extern void cam_request_mode(int, int, int);
extern void res_switch_scene(int);
extern void snd_play_side_se(int, int);
extern void opt_page_leave_reset(void);
extern void obj_tick_class(int);
extern void obj_update_matrices_class(int);
extern void res_load_sound_test_bank(char);
extern void snd_play_test_player_voice(signed char, signed char);
extern void snd_stop_all_ports(void);
extern float math_sin_angle16(int);
extern void obj_part_change_model(ObjPart *part, void *res, int id);
extern void mdl_vtx_iter_begin(void *, void *);
extern int mdl_vtx_iter_next(void);
extern void mdl_vtx_get_uv(float *, float *);
extern void mdl_vtx_set_uv(float *, float *);

void opt_page2_sound_test_main(void);
void opt_page2_spawn_category_icons(short mask);
void opt_page2_spawn_category_label(short mask);
void opt_page2_spawn_bg_scroll(short mask);
void opt_page2_spawn_sound_panel(short mask);
void opt_page2_spawn_sound_cursor(short mask);
void opt_page2_spawn_sound_label(short mask);
void opt_page2_run_objects_in_mask(short mask);
signed char opt_page2_obj_in_mask(GameObject *o);
signed char opt_page2_pad_pressed(int mask);

void opt_page2_init(void)
{
    memset(&g_opt_page2_work, 0, 12);
}

void opt_page2_main(void)
{
    switch (g_opt_page2_work.state[0]) {
    case 0:
        g_opt_page2_work.state[0]++;
        fxslot_setup_scene_lights(3, 0);
        g_screen_fade_rgb.x = g_screen_fade_rgb.y = g_screen_fade_rgb.z = 0;
        game_reset_objects();
        bgm_stop_all();
        cam_request_mode(28, 0, 240);
        res_switch_scene(14);
        opt_page2_spawn_bg_scroll(0);
    case 1:
        switch (g_opt_page2_work.state[1]) {
        case 0:
            g_opt_page2_work.state[1]++;
            opt_page2_run_objects_in_mask(3);
            opt_page2_spawn_category_icons(1);
            opt_page2_spawn_category_label(1);
            g_opt_page2_work.prev = g_opt_page2_work.cur;
            break;
        case 1:
            g_opt_page2_work.angle += 1456;
            if (opt_page2_pad_pressed(64)) {
                if (g_opt_page2_work.cur == 0 || g_opt_page2_work.cur == 6) {
                    g_opt_page2_work.cur += 5;
                } else {
                    g_opt_page2_work.cur--;
                }
            }
            if (opt_page2_pad_pressed(128)) {
                if (g_opt_page2_work.cur == 5 || g_opt_page2_work.cur == 11) {
                    g_opt_page2_work.cur -= 5;
                } else {
                    g_opt_page2_work.cur++;
                }
            }
            if (opt_page2_pad_pressed(16)) {
                if (g_opt_page2_work.cur < 6) {
                    g_opt_page2_work.cur += 6;
                } else {
                    g_opt_page2_work.cur -= 6;
                }
            }
            if (opt_page2_pad_pressed(32)) {
                if (g_opt_page2_work.cur < 6) {
                    g_opt_page2_work.cur += 6;
                } else {
                    g_opt_page2_work.cur -= 6;
                }
            }
            if (g_opt_page2_work.cur != g_opt_page2_work.prev) {
                snd_play_side_se(0, 75);
            }
            g_opt_page2_work.prev = g_opt_page2_work.cur;
            if (opt_page2_pad_pressed(4)) {
                snd_play_side_se(0, 77);
                g_opt_page2_work.state[0]++;
                g_opt_page2_work.state[1] = 0;
            } else if (opt_page2_pad_pressed(2)) {
                snd_play_side_se(0, 77);
                opt_page_leave_reset();
            }
            break;
        }
        break;
    case 2:
        opt_page2_sound_test_main();
        break;
    }
    obj_tick_class(5);
    obj_update_matrices_class(5);
}

void opt_page2_sound_test_main(void)
{
    signed char k;
    int a;
    int b;
    signed char *p;
    signed char *q;

    switch (g_opt_page2_work.state[1]) {
    case 0:
        g_opt_page2_work.state[1]++;
        g_opt_page2_work.sel = 0;
        opt_page2_run_objects_in_mask(1);
        opt_page2_spawn_sound_panel(2);
        opt_page2_spawn_sound_cursor(2);
        opt_page2_spawn_sound_label(2);
        if (g_opt_page2_work.cur != 11) {
            res_load_sound_test_bank(g_opt_page2_work.cur);
        }
    case 1:
        k = 4;
        if (opt_page2_pad_pressed(16)) {
            k = 0;
        }
        if (opt_page2_pad_pressed(32)) {
            k = 1;
        }
        if (opt_page2_pad_pressed(64)) {
            k = 2;
        }
        if (opt_page2_pad_pressed(128)) {
            k = 3;
        }
        p = (signed char *)k_opt_page2_sound_counts[g_opt_page2_work.cur];
        if (k <= 3) {
            g_opt_page2_work.sel = p[g_opt_page2_work.sel * 4 + k];
            snd_play_side_se(0, 76);
        }
        if (opt_page2_pad_pressed(4)) {
            a = g_opt_page2_work.cur;
            b = g_opt_page2_work.sel;
            if ((signed char)a != 11) {
                q = k_opt_page2_sound_ids.a[(signed char)a];
                snd_play_test_player_voice(*(signed char *)((int)q + b), a);
            } else if (g_opt_page2_work.wait == 0) {
                bgm_play_by_index(k_opt_page2_bgm_ids.a[b]);
                g_opt_page2_work.wait = 60;
            }
        }
        if (g_opt_page2_work.wait != 0) {
            g_opt_page2_work.wait--;
        }
        if (opt_page2_pad_pressed(2)) {
            g_opt_page2_work.state[0]--;
            g_opt_page2_work.state[1] = g_opt_page2_work.state[2] = g_opt_page2_work.state[3] = 0;
            if (g_opt_page2_work.cur == 11) {
                bgm_stop_slot(0);
            } else {
                snd_stop_all_ports();
            }
            snd_play_side_se(0, 77);
            opt_page2_run_objects_in_mask(2);
        }
        break;
    }
}

void opt_page2_tick_category_icon(GameObject *o)
{
    if (o->f0f == g_opt_page2_work.cur) {
        o->scale.x = o->scale.y = o->scale.z =
            0.099999994f * math_sin_angle16(g_opt_page2_work.angle) + 1.0999999f;
        o->pos.z = 150.0f;
    } else {
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->pos.z = 50.0f;
    }
    obj_part_change_model(o->part[0], &g_res_art_model, o->f0f);
    if (opt_page2_obj_in_mask(o)) {
        obj_destroy(o);
    }
}

void opt_page2_spawn_category_icons(short mask)
{
    int i;
    GameObject *o;

    for (i = 0; i < 12; i++) {
        if ((o = obj_create(5, 1, 1, 0)) != 0) {
            o->update = opt_page2_tick_category_icon;
            o->active = 1;
            o->slot = 2;
            o->visible = 1;
            o->flags = 31;
            o->prio = 0;
            o->scale.x = o->scale.y = o->scale.z = 1.0f;
            o->rot.x = o->rot.y = o->rot.z = 0;
            o->count_c = mask;
            o->pos = k_opt_page2_spawn_category_icons_pos[i].pos;
            o->part[0]->active = 1;
            o->part[0]->f01 = 0;
            o->part[0]->flags = 15;
            obj_part_set_model(o->part[0], &g_res_art_model, k_opt_page2_spawn_category_icons_pos[i].id);
            o->f0f = i;
        }
    }
}

void opt_page2_tick_category_label(GameObject *o)
{
    obj_part_change_model(o->part[0], &g_res_art_model, k_opt_page2_category_models[g_opt_page2_work.cur]);
    if (opt_page2_obj_in_mask(o)) {
        obj_destroy(o);
    }
}

void opt_page2_spawn_category_label(short mask)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->update = opt_page2_tick_category_label;
        o->active = 1;
        o->slot = 2;
        o->visible = 1;
        o->flags = 31;
        o->prio = 0;
        o->pos.x = o->pos.y = o->pos.z = 0.0f;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->count_c = mask;
        o->part[0]->active = 1;
        o->part[0]->f01 = 0;
        o->part[0]->flags = 15;
    }
}

void opt_page2_tick_bg_scroll(GameObject *o)
{
    float u;
    float v;

    o->vel.x = 0.00099999993f + o->vel.x;
    if (o->vel.x >= 1.0f) {
        o->vel.x -= 1.0f;
    }
    mdl_vtx_iter_begin(g_res_option_bg_models.p[107], ((void *)o->part[0]->model));
    while (mdl_vtx_iter_next() == 0) {
        mdl_vtx_get_uv(&u, &v);
        u += o->vel.x;
        v += o->vel.x;
        mdl_vtx_set_uv(&u, &v);
    }
    opt_page2_obj_in_mask(o);
}

void opt_page2_spawn_bg_scroll(short mask)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 2, 0)) != 0) {
        o->update = opt_page2_tick_bg_scroll;
        o->active = 1;
        o->slot = 2;
        o->visible = 1;
        o->flags = 15;
        o->prio = 0;
        o->pos.x = o->pos.y = o->pos.z = 0.0f;
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->count_c = mask;
        o->part[0]->active = 1;
        o->part[0]->f01 = 0;
        o->part[0]->flags = 15;
        obj_part_set_model(o->part[0], &g_res_art_model, 13);
        o->part[1]->active = 1;
        o->part[1]->f01 = 0;
        o->part[1]->flags = 15;
        obj_part_set_model(o->part[1], &g_res_art_model, 12);
    }
}

void opt_page2_tick_destroy_if_masked(GameObject *o)
{
    if (opt_page2_obj_in_mask(o)) {
        obj_destroy(o);
    }
}

void opt_page2_spawn_sound_panel(short mask)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 2, 0)) != 0) {
        o->update = opt_page2_tick_destroy_if_masked;
        o->active = 1;
        o->slot = 2;
        o->visible = 1;
        o->flags = 15;
        o->prio = 0;
        o->pos.x = o->pos.y = o->pos.z = 0.0f;
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->count_c = mask;
        o->part[0]->active = 1;
        o->part[0]->f01 = 0;
        o->part[0]->flags = 15;
        obj_part_set_model(o->part[0], &g_res_art_model, g_opt_page2_work.cur + 15);
        o->part[1]->active = 1;
        o->part[1]->f01 = 0;
        o->part[1]->flags = 15;
        obj_part_set_model(o->part[1], &g_res_art_model, 14);
    }
}

void opt_page2_tick_sound_cursor(GameObject *o)
{
    o->pos.x = k_opt_page2_tick_sound_cursor_pos[g_opt_page2_work.sel * 2];
    o->pos.y = *(k_opt_page2_tick_sound_cursor_pos + g_opt_page2_work.sel * 2 + 1);
    if (opt_page2_obj_in_mask(o)) {
        obj_destroy(o);
    }
}

void opt_page2_spawn_sound_cursor(short mask)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->update = opt_page2_tick_sound_cursor;
        o->active = 1;
        o->slot = 2;
        o->visible = 1;
        o->flags = 15;
        o->prio = 0;
        o->pos.x = o->pos.y = o->pos.z = 0.0f;
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->count_c = mask;
        o->part[0]->active = 1;
        o->part[0]->f01 = 0;
        o->part[0]->flags = 15;
        obj_part_set_model(o->part[0], &g_res_art_model, 106);
    }
}

void opt_page2_tick_sound_label(GameObject *o)
{
    signed char *p = k_opt_page2_sound_label_models[g_opt_page2_work.cur];

    obj_part_change_model(o->part[0], &g_res_art_model, p[g_opt_page2_work.sel]);
    if (opt_page2_obj_in_mask(o)) {
        obj_destroy(o);
    }
}

void opt_page2_spawn_sound_label(short mask)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->update = opt_page2_tick_sound_label;
        o->active = 1;
        o->slot = 2;
        o->visible = 1;
        o->flags = 31;
        o->prio = 0;
        o->pos.x = o->pos.y = o->pos.z = 0.0f;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->count_c = mask;
        o->part[0]->active = 1;
        o->part[0]->f01 = 0;
        o->part[0]->flags = 15;
    }
}

void opt_page2_run_objects_in_mask(short mask)
{
    g_opt_page2_work.mask = mask;
    obj_tick_class(5);
    g_opt_page2_work.mask = 0;
}

signed char opt_page2_obj_in_mask(GameObject *o)
{
    if (o->count_c & g_opt_page2_work.mask) {
        return 1;
    }
    return 0;
}

signed char opt_page2_pad_pressed(int mask)
{
    if (((*(unsigned short *)&(*(PadButtons *)g_pad_state).release) & mask) ||
        ((*(PadButtons *)g_pad_state).angle & mask)) {
        return 1;
    }
    return 0;
}
