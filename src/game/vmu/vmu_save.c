/* @unit 0c011dec-0c012568 -extra=a=400 */
#include "game/globals.h"

typedef struct {
    Vec3 pos;
    signed char model;
} VmuMsg;
typedef struct {
    signed char f0;
    signed char st[3]; /* step, mode, sub-step */
    int ready;
    int space;
    int save;
    int vmgame;
    int f14;
    int port;
    short timer;
    char p1e[2];
    unsigned char done;
    unsigned char f21;
} VmuWork;
extern VmuWork g_vmu_check_work;
extern VmuMsg k_vmu_check_messages[];
extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);

extern int g_screen_fade_rgb[3];
extern void obj_tick_class(int);
extern void obj_update_matrices_class(int cls);
extern void game_reset_objects(void);
extern void bgm_stop_all(void);
extern void cam_reset_shake(int a, int b, int c, int d);
extern void res_switch_scene(int scene);
extern void save_reset_all_data(void);
extern int vmu_step_load(int port);
extern int vmu_step_load_vmgame(int port);
extern int vmu_get_ready_mask(void);
extern int vmu_get_savefile_mask(void);
extern int vmu_get_free_space_mask(void);
extern int vmu_get_vmgame_mask(void);
extern int vmu_get_vmgame_space_mask(void);

extern void *memset(void *s, int c, unsigned int n);
extern void gfx_set_background_color(int, int, int);
extern void cam_init_records(void);
extern void fxslot_setup_scene_lights(int a, int b);
extern void bgm_stop_streams(void);
extern void snd_stop_port(int a);
extern void cam_request_mode(int a, int b, int c);
extern void cam_update_view_matrices(void);
extern void fxslot_update_all(void);
extern void game_frame_noop_hook(void);
extern void game_draw_frame(void);

void vmu_check_step(void);
void vmu_check_dispatch(VmuWork *w);
void vmu_check_mode_02(VmuWork *w);
void vmu_check_mode_03(VmuWork *w);
void vmu_check_do_load(VmuWork *w);
void vmu_check_mode_04(VmuWork *w);
void vmu_check_mode_07(VmuWork *w);
void vmu_check_mode_08(VmuWork *w);
void vmu_check_mode_09(VmuWork *w);
void vmu_first_port_from_mask(VmuWork *w);
char vmu_check_select_port(VmuWork *w);
void vmu_check_create_obj(void);
void vmu_check_show_message(signed char msg);
void vmu_check_debug_print_stub(int a, int b);
int vmu_check_run_objects(void);
char vmu_check_start_pressed(void);
char vmu_check_pad_pressed(int mask);

void vmu_check_reset_work(void)
{
    memset(&g_vmu_check_work, 0, sizeof(VmuWork));
}

void vmu_check_task(void)
{
    if (((signed char)g_game_work.scene) == 0) {
        memset(&g_vmu_check_work, 0, sizeof(VmuWork));
        g_game_work.scene++;
    }
    switch (g_vmu_check_work.f0) {
    case 0:
        g_vmu_check_work.f0++;
        gfx_set_background_color(0xff000000, 0xff000000, 0xff000000);
        game_reset_objects();
        cam_init_records();
        fxslot_setup_scene_lights(3, 0);
        bgm_stop_streams();
        snd_stop_port(0);
        snd_stop_port(2);
        snd_stop_port(1);
        snd_stop_port(1);
        snd_stop_port(2);
        snd_stop_port(3);
        snd_stop_port(4);
        cam_request_mode(28, 0, 240);
        save_reset_all_data();
    case 1:
        if (!g_game_work.f12b && !g_game_work.f12e) {
            vmu_check_step();
            cam_update_view_matrices();
            fxslot_update_all();
            game_frame_noop_hook();
        }
        game_draw_frame();
        break;
    }
}

void vmu_check_step(void)
{
    switch (g_vmu_check_work.st[0]) {
    case 0:
        game_reset_objects();
        bgm_stop_all();
        g_screen_fade_rgb[0] = g_screen_fade_rgb[1] = g_screen_fade_rgb[2] = 0;
        cam_reset_shake(0, 0, 99, 0);
        res_switch_scene(11);
        if (g_region_variant == 2) {
            g_vmu_check_work.st[0] = 1;
            g_vmu_check_work.st[1] = 9;
            g_vmu_check_work.st[2] = 0;
        } else {
            g_vmu_check_work.st[0] = 3;
            g_vmu_check_work.st[1] = 0;
            g_vmu_check_work.st[2] = 0;
        }
        break;
    case 1:
        vmu_check_dispatch(&g_vmu_check_work);
        g_vmu_check_work.f21 = 0;
        break;
    case 2:
        g_vmu_check_work.f21 = 0;
        obj_tick_class(5);
        g_vmu_check_work.st[0] = 3;
        g_vmu_check_work.st[1] = 0;
        g_vmu_check_work.st[2] = 0;
        break;
    case 3:
        vmu_check_dispatch(&g_vmu_check_work);
        break;
    case 4:
        g_vmu_check_work.st[0] = 5;
        g_vmu_check_work.f21 = 0;
        g_vmu_check_work.done = 1;
        obj_tick_class(5);
        break;
    case 5:
        g_vmu_check_work.f21 = 0;
        g_game_state.f44 = 1;
        g_game_state.f42 = 1;
        g_vmu_check_done = 1;
        break;
    }
}

void vmu_check_dispatch(VmuWork *w)
{
    switch (w->st[1]) {
    case 0:
        w->st[1]++;
        w->st[2] = 0;
        vmu_check_create_obj();
    case 1:
        vmu_check_select_port(w);
        break;
    case 2:
        vmu_check_mode_02(w);
        break;
    case 3:
        vmu_check_mode_03(w);
        break;
    case 4:
        vmu_check_mode_04(w);
        break;
    case 6:
        vmu_check_do_load(w);
        break;
    case 7:
        vmu_check_mode_07(w);
        break;
    case 8:
        vmu_check_mode_08(w);
        break;
    case 9:
        vmu_check_mode_09(w);
        break;
    }
    obj_tick_class(5);
    obj_update_matrices_class(5);
}

void vmu_check_mode_02(VmuWork *w)
{
    if (vmu_check_select_port(w)) {
        return;
    }
    switch (w->st[2]) {
    case 0:
        w->st[2]++;
        vmu_check_run_objects();
        vmu_check_show_message(0);
        vmu_check_show_message(1);
        vmu_check_debug_print_stub(0, 4);
        w->timer = 600;
    case 1:
        if (--w->timer != 0 && !vmu_check_start_pressed()) {
            break;
        }
        save_reset_all_data();
        vmu_check_run_objects();
        g_vmu_check_work.st[0] = 4;
        break;
    }
}

void vmu_check_mode_03(VmuWork *w)
{
    if (vmu_check_select_port(w)) {
        return;
    }
    switch (w->st[2]) {
    case 0:
        w->st[2]++;
        vmu_check_run_objects();
        vmu_check_show_message(4);
        vmu_check_show_message(5);
        vmu_check_debug_print_stub(0, 4);
        w->timer = 600;
    case 1:
        if (--w->timer != 0 && !vmu_check_start_pressed()) {
            break;
        }
        save_reset_all_data();
        vmu_check_run_objects();
        g_vmu_check_work.st[0] = 4;
        break;
    }
}

void vmu_check_do_load(VmuWork *w)
{
    int r;

    switch (w->st[2]) {
    case 0:
        w->st[2]++;
        vmu_check_run_objects();
    case 1:
        r = vmu_step_load(w->port);
        switch (r) {
        case -1:
            break;
        case 0:
            w->st[2]++;
            break;
        default:
            w->st[1] = 8;
            w->st[2] = 0;
            break;
        }
        break;
    case 2:
        if ((w->vmgame = vmu_get_vmgame_mask()) < 0) {
            break;
        }
        if ((1 << w->port) & w->vmgame) {
            w->st[2]++;
        } else {
            w->st[1] = 7;
            w->st[2] = 0;
            break;
        }
        break;
    case 3:
        r = vmu_step_load_vmgame(w->port);
        switch (r) {
        case -1:
            break;
        default:
            w->st[1] = 7;
            w->st[2] = 0;
            break;
        }
        break;
    }
}

void vmu_check_mode_04(VmuWork *w)
{
    vmu_check_run_objects();
    g_vmu_check_work.st[0] = 4;
}

void vmu_check_mode_07(VmuWork *w)
{
    switch (w->st[2]) {
    case 0:
        w->st[2]++;
        vmu_check_run_objects();
        vmu_check_show_message(3);
        w->timer = 120;
        break;
    case 1:
        if (--w->timer == 0 || vmu_check_pad_pressed(6)) {
            vmu_check_run_objects();
            g_vmu_check_work.st[0] = 4;
        }
        break;
    }
}

void vmu_check_mode_08(VmuWork *w)
{
    switch (w->st[2]) {
    case 0:
        w->st[2]++;
        vmu_check_run_objects();
        vmu_check_show_message(2);
        save_reset_all_data();
        w->timer = 120;
        break;
    case 1:
        if (--w->timer == 0 || vmu_check_pad_pressed(6)) {
            vmu_check_run_objects();
            g_vmu_check_work.st[0] = 4;
        }
        break;
    }
}

void vmu_check_mode_09(VmuWork *w)
{
    switch (w->st[2]) {
    case 0:
        w->st[2]++;
        vmu_check_run_objects();
        vmu_check_show_message(6);
        save_reset_all_data();
        w->timer = 120;
        break;
    case 1:
        if (--w->timer == 0) {
            vmu_check_run_objects();
            g_vmu_check_work.st[0] = 2;
        }
        break;
    }
}

void vmu_first_port_from_mask(VmuWork *w)
{
    int i;

    w->port = 0;
    for (i = 0; i < 8; i++) {
        if (w->save & (1 << i)) {
            w->port = i;
            break;
        }
    }
}

char vmu_check_select_port(VmuWork *w)
{
    if ((w->ready = vmu_get_ready_mask()) < 0) {
        return -1;
    }
    if (w->ready == 0) {
        if (w->st[1] == 2) {
            return 0;
        }
        g_vmu_check_work.st[1] = 2;
        g_vmu_check_work.st[2] = 0;
        return 1;
    } else {
        w->save = vmu_get_savefile_mask();
        w->space = vmu_get_free_space_mask();
        w->vmgame = vmu_get_vmgame_mask();
        w->f14 = vmu_get_vmgame_space_mask();
        if (w->save) {
            vmu_first_port_from_mask(w);
            g_vmu_check_work.st[1] = 6;
            g_vmu_check_work.st[2] = 0;
            return 1;
        }
        if (w->space) {
            g_vmu_check_work.st[1] = 4;
            g_vmu_check_work.st[2] = 0;
            return 1;
        } else {
            if (w->st[1] == 3) {
                return 0;
            }
            g_vmu_check_work.st[1] = 3;
        }
    }
    g_vmu_check_work.st[2] = 0;
    return 1;
}

void vmu_check_copy_state_to_obj(GameObject *o)
{
    o->visible = g_vmu_check_work.f21;
}

void vmu_check_create_obj(void)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = 2;
        o->visible = 0;
        o->update = vmu_check_copy_state_to_obj;
        o->flags = 15;
        o->prio = 0;
        o->pos.x = o->pos.y = o->pos.z = 0.0f;
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->part[0]->active = 1;
        o->part[0]->f01 = 0;
        o->part[0]->flags = 15;
        obj_part_set_model(o->part[0], g_res_vms_check, 16);
    }
}

void vmu_check_message_update(GameObject *o)
{
    if (g_vmu_check_work.done)
        obj_destroy(o);
}

void vmu_check_show_message(signed char msg)
{
    GameObject *o;

    g_vmu_check_work.done = 0;
    g_vmu_check_work.f21 = 1;
    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = 2;
        o->visible = 1;
        o->update = vmu_check_message_update;
        o->flags = 15;
        o->prio = 0;
        o->pos.x = o->pos.y = o->pos.z = 0.0f;
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->kind = msg;
        o->part[0]->active = 1;
        o->part[0]->f01 = 0;
        o->part[0]->flags = 15;
        obj_part_set_model(o->part[0], g_res_vms_check, k_vmu_check_messages[msg].model);
        o->part[0]->pos = k_vmu_check_messages[msg].pos;
    }
}

void vmu_check_debug_print_stub(int a, int b)
{
    char buf[4];
}

int vmu_check_run_objects(void)
{
    switch (g_vmu_check_running = 1) {
    default:
        obj_tick_class(5);
    }
    g_vmu_check_running = 0;
}

char vmu_check_start_pressed(void)
{
    if ((g_pad_state[0].trig & 8) || (g_pad_state[1].trig & 8)) {
        return 1;
    }
    return 0;
}

char vmu_check_pad_pressed(int mask)
{
    if ((g_pad_state[0].trig & mask) || (g_pad_state[1].trig & mask)) {
        return 1;
    }
    return 0;
}
