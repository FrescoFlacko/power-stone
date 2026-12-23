/* @unit 0c01ae48-0c01b66c -extra=a=400 */

#include "game/game.h"

typedef struct {
    signed char f0, f1, f2, f3;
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
    unsigned char f05;
    char p2[4];
    unsigned char f0a;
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

void opt_page3_main(void)
{
    signed char *st1;
    signed char *st;
    signed char i;
    int saved;

    st = &g_work.f0;
    if (0U) {
        g_work.f1 = 0;
    }
    if (0U) {
        g_game_state.mode[0] = 0;
    }
    switch (st1 = &g_work.f1, *st) {
    case 0:
        (*st)++;
        g_work.f1 = 0;
        fxslot_setup_scene_lights(3, 0);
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
        cam_request_mode(28, 0, 240);
        res_switch_scene(14);
        opt_page3_spawn_bg_scroll(0);
    case 1:
        switch (g_work.f1) {
        case 0:
            g_work.f1++;
            opt_page3_run_objects_in_mask(15);
            opt_page3_spawn_name_label(1);
            for (i = 0; i < 11; i++) {
                opt_page3_spawn_ending_icon(1, i);
            }
            break;
        case 1:
            g_work.angle += 1456;
            opt_page3_move_cursor();
            if (opt_page3_pad_pressed(2, 4) && opt_page3_is_ending_unlocked(g_work.sel)) {
                snd_play_side_se(0, 77);
                if (g_work.sel == 10) {
                    g_work.f0 = 3;
                    g_work.f1 = 0;
                } else {
                    g_work.f0 = 2;
                    g_work.f1 = 0;
                    if (((volatile PadEntry *)g_pad_state)->a2 & 4)
                        g_game_state.vs_kind = 1;
                    else
                        g_game_state.vs_kind = 2;
                }
            } else if (opt_page3_pad_pressed(2, 2)) {
                snd_play_side_se(0, 77);
                opt_page_leave_reset();
            }
            break;
        }
        obj_tick_class(5);
        obj_update_matrices_class(5);
        break;
    case 2:
        switch (*st1) {
        case 0:
            g_game_state.mode[0] = 0;
            g_game_state.ending = g_work.sel;
            g_work.f1++;
        case 1:
            g_game_work.f13e = 1;
            ending_main();
            if (g_game_work.f13e != 1)
                g_work.f0 = 0;
            g_game_work.f13e = 0;
            break;
        }
        break;
    case 3:
        switch (*st1) {
        case 0:
            g_game_state.ending = 0;
            res_switch_scene(9);
            g_game_work.step[6] = 0;
            g_work.f1++;
        case 1: {
            GameWorkSub *sub = &(*(GameWorkSub *)g_game_work.step);
            unsigned char *q = &sub->f05;
            if (0U) {
                sub = 0;
            }
            saved = *q;
            *q = sub->f0a;
            g_game_work.f13e = 1;
            ending_scene_main();
            g_game_work.f13e = 0;
            {
                GameWorkSub *sub2 = &(*(GameWorkSub *)g_game_work.step);
                sub2->f0a = sub2->f05;
            }
            g_game_work.step[1] = saved;
            if (g_game_work.step[6] == 0)
                g_work.f0 = 0;
        } break;
        }
        break;
    }
}

void opt_page3_tick_ending_icon(GameObject *o)
{
    ObjPart *p = o->part[0];

    if (o->kind == g_work.sel) {
        p->scale.x = p->scale.y = p->scale.z =
            1.0999999f + math_sin_angle16(g_work.angle) * 0.099999994f;
        p->pos.z = 150.0f;
    } else {
        p->scale.x = p->scale.y = p->scale.z = 1.0f;
        p->pos.z = 50.0f;
    }
    if (opt_page3_obj_in_mask(o))
        obj_destroy(o);
}

void opt_page3_spawn_ending_icon(short mask, signed char id)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->update = opt_page3_tick_ending_icon;
        o->active = 1;
        o->slot = 1;
        o->visible = 1;
        o->kind = id;
        o->flags = 15;
        o->prio = 0;
        o->pos.x = o->pos.y = o->pos.z = 0.0f;
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->count_c = mask;
        o->part[0]->active = 1;
        o->part[0]->f01 = 0;
        o->part[0]->flags = 31;
        if (opt_page3_is_ending_unlocked(id))
            obj_part_set_model(o->part[0], &g_res_art_model, k_opt_page3_ending_icons[id].model);
        else
            obj_part_set_model(o->part[0], &g_res_art_model, 11);
        o->part[0]->scale.x = o->part[0]->scale.y = o->part[0]->scale.z = 1.0f;
        o->part[0]->pos = k_opt_page3_ending_icons[id].pos;
    }
}

void opt_page3_tick_name_label(GameObject *o)
{
    if (opt_page3_is_ending_unlocked(*(signed char *)&g_work.sel))
        obj_part_change_model(o->part[1], &g_res_art_model, *(signed char *)&g_work.sel + 14);
    else
        obj_part_change_model(o->part[1], &g_res_art_model, 25);
    if (opt_page3_obj_in_mask(o))
        obj_destroy(o);
}

void opt_page3_spawn_name_label(short mask)
{
    GameObject *o;
    int i;

    if ((o = obj_create(5, 1, 2, 0)) != 0) {
        o->update = opt_page3_tick_name_label;
        o->active = 1;
        o->slot = 0;
        o->visible = 1;
        o->flags = 15;
        o->prio = 0;
        o->pos.x = o->pos.y = o->pos.z = 0.0f;
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->count_c = mask;
        for (i = 0; i < 2; i++) {
            o->part[i]->active = 1;
            o->part[i]->f01 = 0;
            o->part[i]->flags = 31;
            obj_part_set_model(o->part[i], &g_res_art_model, k_opt_page3_name_labels[i].model);
            o->part[i]->scale.x = o->part[i]->scale.y = o->part[i]->scale.z = 1.0f;
            o->part[i]->pos = k_opt_page3_name_labels[i].pos;
        }
    }
}

void opt_page3_tick_bg_scroll(GameObject *o)
{
    float u, v;

    if ((o->vel.x = o->vel.x + 0.000999999931f) >= 1.0f)
        o->vel.x -= 1.0f;
    mdl_vtx_iter_begin(g_res_art_model.models[26], ((void *)o->part[0]->model));
    while (mdl_vtx_iter_next() == 0) {
        mdl_vtx_get_uv(&u, &v);
        u += o->vel.x;
        v += o->vel.x;
        mdl_vtx_set_uv(&u, &v);
    }
    opt_page3_obj_in_mask(o);
}

void opt_page3_spawn_bg_scroll(short mask)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->update = opt_page3_tick_bg_scroll;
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
        obj_part_set_model(o->part[0], &g_res_art_model, 13);
    }
}

void opt_page3_run_objects_in_mask(short mask)
{
    g_work.mask = mask;
    obj_tick_class(5);
    g_work.mask = 0;
}

signed char opt_page3_obj_in_mask(GameObject *o)
{
    if (o->count_c & g_work.mask)
        return 1;
    return 0;
}

short opt_page3_is_ending_unlocked(signed char id)
{
    short v = ending_unlock_flags;
    if (id == 10)
        return v;
    return v & (1 << id);
}

signed char opt_page3_pad_pressed(signed char type, int btn)
{
    switch (type) {
    case 0:
        if ((g_pad_state[0].a0 & btn) || (g_pad_state[1].a0 & btn))
            return 1;
        break;
    case 1:
        if ((g_pad_state[0].a1 & btn) || (g_pad_state[1].a1 & btn))
            return 1;
        break;
    case 2:
        if ((g_pad_state[0].a2 & btn) || (g_pad_state[1].a2 & btn))
            return 1;
        break;
    }
    return 0;
}

void opt_page3_move_cursor(void)
{
    if (opt_page3_pad_pressed(2, 128)) {
        if (g_work.cur_y == 3 && g_work.cur_x == 3)
            g_work.cur_x = 0;
        g_work.cur_x++;
        snd_play_side_se(0, 75);
    }
    if (opt_page3_pad_pressed(2, 64)) {
        if (g_work.cur_y == 3 && g_work.cur_x == 4)
            g_work.cur_x = 3;
        g_work.cur_x--;
        snd_play_side_se(0, 75);
    }
    if (opt_page3_pad_pressed(2, 32)) {
        g_work.cur_y++;
        snd_play_side_se(0, 75);
    }
    if (opt_page3_pad_pressed(2, 16)) {
        g_work.cur_y--;
        snd_play_side_se(0, 75);
    }
    g_work.cur_y = k_opt_page3_cursor_moves[(signed char)g_work.cur_y][g_work.cur_x][0];
    g_work.cur_x = k_opt_page3_cursor_moves[(signed char)g_work.cur_y][g_work.cur_x][1];
    g_work.sel = k_opt_page3_ending_ids[g_work.cur_y - 1][g_work.cur_x - 1];
}
