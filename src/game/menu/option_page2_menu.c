/* @unit 0c01a42c-0c01ae48 -extra=a=400 */
/* Omake page 2: the sound test */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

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

/* Runs the sound test's category page: 12 icons in two rows of six, with wrap-around on both axes.
   A opens opt_page2_sound_test_main for the chosen one and B leaves. */
void opt_page2_main(void)
{
    switch (g_opt_page2_work.state[0]) {
    case 0:
        g_opt_page2_work.state[0]++;
        fxslot_setup_scene_lights(SCENE_LIGHTS_MENU, 0);
        g_screen_fade_rgb.x = g_screen_fade_rgb.y = g_screen_fade_rgb.z = 0;
        game_reset_objects();
        bgm_stop_all();
        cam_request_mode(CAM_MODE_FIXED, 0, CAM_PRIORITY_MENU);
        res_switch_scene(RES_SCENE_ART_MODEL);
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
            if (opt_page2_pad_pressed(BTN_LEFT)) {
                if (g_opt_page2_work.cur == 0 || g_opt_page2_work.cur == 6) {
                    g_opt_page2_work.cur += 5;
                } else {
                    g_opt_page2_work.cur--;
                }
            }
            if (opt_page2_pad_pressed(BTN_RIGHT)) {
                if (g_opt_page2_work.cur == 5 || g_opt_page2_work.cur == 11) {
                    g_opt_page2_work.cur -= 5;
                } else {
                    g_opt_page2_work.cur++;
                }
            }
            if (opt_page2_pad_pressed(BTN_UP)) {
                if (g_opt_page2_work.cur < 6) {
                    g_opt_page2_work.cur += 6;
                } else {
                    g_opt_page2_work.cur -= 6;
                }
            }
            if (opt_page2_pad_pressed(BTN_DOWN)) {
                if (g_opt_page2_work.cur < 6) {
                    g_opt_page2_work.cur += 6;
                } else {
                    g_opt_page2_work.cur -= 6;
                }
            }
            if (g_opt_page2_work.cur != g_opt_page2_work.prev) {
                snd_play_side_se(0, SE_MENU_MOVE);
            }
            g_opt_page2_work.prev = g_opt_page2_work.cur;
            if (opt_page2_pad_pressed(BTN_A)) {
                snd_play_side_se(0, SE_MENU_CONFIRM);
                g_opt_page2_work.state[0]++;
                g_opt_page2_work.state[1] = 0;
            } else if (opt_page2_pad_pressed(BTN_B)) {
                snd_play_side_se(0, SE_MENU_CONFIRM);
                opt_page_leave_reset();
            }
            break;
        }
        break;
    case 2:
        opt_page2_sound_test_main();
        break;
    }
    obj_tick_class(OBJ_CLASS_FX);
    obj_update_matrices_class(OBJ_CLASS_FX);
}

/* Sound test input: moves the cursor, plays a character voice or a music track, stops on
 * cancel */
void opt_page2_sound_test_main(void)
{
    signed char k;
    int category;
    int sel;
    signed char *links;
    signed char *voice_ids;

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
        if (opt_page2_pad_pressed(BTN_UP)) {
            k = 0;
        }
        if (opt_page2_pad_pressed(BTN_DOWN)) {
            k = 1;
        }
        if (opt_page2_pad_pressed(BTN_LEFT)) {
            k = 2;
        }
        if (opt_page2_pad_pressed(BTN_RIGHT)) {
            k = 3;
        }
        links = (signed char *)k_opt_page2_sound_counts[g_opt_page2_work.cur];
        if (k <= 3) {
            g_opt_page2_work.sel = links[g_opt_page2_work.sel * 4 + k];
            snd_play_side_se(0, SE_MENU_CHANGE);
        }
        if (opt_page2_pad_pressed(BTN_A)) {
            category = g_opt_page2_work.cur;
            sel = g_opt_page2_work.sel;
            if ((signed char)category != 11) {
                voice_ids = k_opt_page2_sound_ids.a[(signed char)category];
                snd_play_test_player_voice(*(signed char *)((int)voice_ids + sel), category);
            } else if (g_opt_page2_work.wait == 0) {
                bgm_play_by_index(k_opt_page2_bgm_ids.a[sel]);
                g_opt_page2_work.wait = 60;
            }
        }
        if (g_opt_page2_work.wait != 0) {
            g_opt_page2_work.wait--;
        }
        if (opt_page2_pad_pressed(BTN_B)) {
            g_opt_page2_work.state[0]--;
            g_opt_page2_work.state[1] = g_opt_page2_work.state[2] = g_opt_page2_work.state[3] = 0;
            if (g_opt_page2_work.cur == 11) {
                bgm_stop_slot(0);
            } else {
                snd_stop_all_ports();
            }
            snd_play_side_se(0, SE_MENU_CONFIRM);
            opt_page2_run_objects_in_mask(2);
        }
        break;
    }
}

/* Pulses the selected sound test category icon */
void opt_page2_tick_category_icon(GameObject *obj)
{
    if (obj->work_d == g_opt_page2_work.cur) {
        obj->scale.x = obj->scale.y = obj->scale.z =
            0.099999994f * math_sin_angle16(g_opt_page2_work.angle) + 1.0999999f;
        obj->pos.z = 150.0f;
    } else {
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->pos.z = 50.0f;
    }
    obj_part_change_model(obj->part[0], &g_res_art_model, obj->work_d);
    if (opt_page2_obj_in_mask(obj)) {
        obj_destroy(obj);
    }
}

/* Spawns the twelve sound test category icons */
void opt_page2_spawn_category_icons(short mask)
{
    int i;
    GameObject *obj;

    for (i = 0; i < 12; i++) {
        if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
            obj->update = opt_page2_tick_category_icon;
            obj->active = 1;
            obj->slot = 2;
            obj->visible = 1;
            obj->flags = DRAW_POS_ROT_SCALE;
            obj->prio = 0;
            obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
            obj->rot.x = obj->rot.y = obj->rot.z = 0;
            obj->count_c = mask;
            obj->pos = k_opt_page2_spawn_category_icons_pos[i].pos;
            obj->part[0]->active = 1;
            obj->part[0]->timer = 0;
            obj->part[0]->flags = DRAW_POS_ROT;
            obj_part_set_model(obj->part[0], &g_res_art_model,
                               k_opt_page2_spawn_category_icons_pos[i].id);
            obj->work_d = i;
        }
    }
}

/* Shows the label of the selected sound test category */
void opt_page2_tick_category_label(GameObject *obj)
{
    obj_part_change_model(obj->part[0], &g_res_art_model,
                          k_opt_page2_category_models[g_opt_page2_work.cur]);
    if (opt_page2_obj_in_mask(obj)) {
        obj_destroy(obj);
    }
}

/* Spawns the sound test category label */
void opt_page2_spawn_category_label(short mask)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->update = opt_page2_tick_category_label;
        obj->active = 1;
        obj->slot = 2;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = 0;
        obj->pos.x = obj->pos.y = obj->pos.z = 0.0f;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->count_c = mask;
        obj->part[0]->active = 1;
        obj->part[0]->timer = 0;
        obj->part[0]->flags = DRAW_POS_ROT;
    }
}

void opt_page2_tick_bg_scroll(GameObject *obj)
{
    float tex_u;
    float tex_v;

    obj->vel.x = 0.00099999993f + obj->vel.x;
    if (obj->vel.x >= 1.0f) {
        obj->vel.x -= 1.0f;
    }
    mdl_vtx_iter_begin(g_res_option_bg_models.p[107], ((void *)obj->part[0]->model));
    while (mdl_vtx_iter_next() == 0) {
        mdl_vtx_get_uv(&tex_u, &tex_v);
        tex_u += obj->vel.x;
        tex_v += obj->vel.x;
        mdl_vtx_set_uv(&tex_u, &tex_v);
    }
    opt_page2_obj_in_mask(obj);
}

void opt_page2_spawn_bg_scroll(short mask)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 2, 0)) != 0) {
        obj->update = opt_page2_tick_bg_scroll;
        obj->active = 1;
        obj->slot = 2;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = 0;
        obj->pos.x = obj->pos.y = obj->pos.z = 0.0f;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->count_c = mask;
        obj->part[0]->active = 1;
        obj->part[0]->timer = 0;
        obj->part[0]->flags = DRAW_POS_ROT;
        obj_part_set_model(obj->part[0], &g_res_art_model, 13);
        obj->part[1]->active = 1;
        obj->part[1]->timer = 0;
        obj->part[1]->flags = DRAW_POS_ROT;
        obj_part_set_model(obj->part[1], &g_res_art_model, 12);
    }
}

void opt_page2_tick_destroy_if_masked(GameObject *obj)
{
    if (opt_page2_obj_in_mask(obj)) {
        obj_destroy(obj);
    }
}

/* Spawns the two-part panel of the opened sound test category */
void opt_page2_spawn_sound_panel(short mask)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 2, 0)) != 0) {
        obj->update = opt_page2_tick_destroy_if_masked;
        obj->active = 1;
        obj->slot = 2;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = 0;
        obj->pos.x = obj->pos.y = obj->pos.z = 0.0f;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->count_c = mask;
        obj->part[0]->active = 1;
        obj->part[0]->timer = 0;
        obj->part[0]->flags = DRAW_POS_ROT;
        obj_part_set_model(obj->part[0], &g_res_art_model, g_opt_page2_work.cur + 15);
        obj->part[1]->active = 1;
        obj->part[1]->timer = 0;
        obj->part[1]->flags = DRAW_POS_ROT;
        obj_part_set_model(obj->part[1], &g_res_art_model, 14);
    }
}

/* Places the cursor on the selected sound */
void opt_page2_tick_sound_cursor(GameObject *obj)
{
    obj->pos.x = k_opt_page2_tick_sound_cursor_pos[g_opt_page2_work.sel * 2];
    obj->pos.y = *(k_opt_page2_tick_sound_cursor_pos + g_opt_page2_work.sel * 2 + 1);
    if (opt_page2_obj_in_mask(obj)) {
        obj_destroy(obj);
    }
}

/* Spawns the sound cursor */
void opt_page2_spawn_sound_cursor(short mask)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->update = opt_page2_tick_sound_cursor;
        obj->active = 1;
        obj->slot = 2;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = 0;
        obj->pos.x = obj->pos.y = obj->pos.z = 0.0f;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->count_c = mask;
        obj->part[0]->active = 1;
        obj->part[0]->timer = 0;
        obj->part[0]->flags = DRAW_POS_ROT;
        obj_part_set_model(obj->part[0], &g_res_art_model, 106);
    }
}

/* Shows the label of the selected sound */
void opt_page2_tick_sound_label(GameObject *obj)
{
    signed char *models = k_opt_page2_sound_label_models[g_opt_page2_work.cur];

    obj_part_change_model(obj->part[0], &g_res_art_model, models[g_opt_page2_work.sel]);
    if (opt_page2_obj_in_mask(obj)) {
        obj_destroy(obj);
    }
}

/* Spawns the label of the selected sound */
void opt_page2_spawn_sound_label(short mask)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->update = opt_page2_tick_sound_label;
        obj->active = 1;
        obj->slot = 2;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = 0;
        obj->pos.x = obj->pos.y = obj->pos.z = 0.0f;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->count_c = mask;
        obj->part[0]->active = 1;
        obj->part[0]->timer = 0;
        obj->part[0]->flags = DRAW_POS_ROT;
    }
}

void opt_page2_run_objects_in_mask(short mask)
{
    g_opt_page2_work.mask = mask;
    obj_tick_class(OBJ_CLASS_FX);
    g_opt_page2_work.mask = 0;
}

signed char opt_page2_obj_in_mask(GameObject *obj)
{
    if (obj->count_c & g_opt_page2_work.mask) {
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
