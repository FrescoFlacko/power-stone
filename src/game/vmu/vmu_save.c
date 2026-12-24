/* @unit 0c011dec-0c012568 -extra=a=400 */
/* The VMU check at power-on: finds a card, loads the save file and shows a notice */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    Vec3 pos;
    signed char model;
} VmuMsg;
typedef struct {
    signed char phase;
    signed char st[3]; /* step, mode, sub-step */
    int ready;
    int space;
    int save;
    int vmgame;
    int vmgame_space;
    int port;
    short timer;
    char p1e[2];
    unsigned char done;
    unsigned char message_shown;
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

/* Clears the work area of the boot VMS CHECK task */
void vmu_check_reset_work(void)
{
    memset(&g_vmu_check_work, 0, sizeof(VmuWork));
}

/* Task of the card check: prepares the screen once, then steps it every frame */
void vmu_check_task(void)
{
    if (((signed char)g_game_work.scene) == 0) {
        memset(&g_vmu_check_work, 0, sizeof(VmuWork));
        g_game_work.scene++;
    }
    switch (g_vmu_check_work.phase) {
    case 0:
        g_vmu_check_work.phase++;
        gfx_set_background_color(0xff000000, 0xff000000, 0xff000000);
        game_reset_objects();
        cam_init_records();
        fxslot_setup_scene_lights(SCENE_LIGHTS_MENU, 0);
        bgm_stop_streams();
        snd_stop_port(0);
        snd_stop_port(2);
        snd_stop_port(1);
        snd_stop_port(1);
        snd_stop_port(2);
        snd_stop_port(3);
        snd_stop_port(4);
        cam_request_mode(CAM_MODE_FIXED, 0, CAM_PRIORITY_MENU);
        save_reset_all_data();
    case 1:
        if (!g_game_work.debug_pause && !g_game_work.update_off) {
            vmu_check_step();
            cam_update_view_matrices();
            fxslot_update_all();
            game_frame_noop_hook();
        }
        game_draw_frame();
        break;
    }
}

/* Outer states of the card check (VMU_CHECK_*) */
void vmu_check_step(void)
{
    switch (g_vmu_check_work.st[0]) {
    case VMU_CHECK_INIT:
        game_reset_objects();
        bgm_stop_all();
        g_screen_fade_rgb[0] = g_screen_fade_rgb[1] = g_screen_fade_rgb[2] = 0;
        cam_reset_shake(0, 0, 99, 0);
        res_switch_scene(RES_SCENE_VMU_CHECK);
        if (g_region_variant == 2) {
            g_vmu_check_work.st[0] = VMU_CHECK_REGION_NOTICE;
            g_vmu_check_work.st[1] = VMU_CHECK_MODE_REGION_NOTICE;
            g_vmu_check_work.st[2] = 0;
        } else {
            g_vmu_check_work.st[0] = VMU_CHECK_RUN;
            g_vmu_check_work.st[1] = VMU_CHECK_MODE_START;
            g_vmu_check_work.st[2] = 0;
        }
        break;
    case VMU_CHECK_REGION_NOTICE:
        vmu_check_dispatch(&g_vmu_check_work);
        g_vmu_check_work.message_shown = 0;
        break;
    case VMU_CHECK_RESTART:
        g_vmu_check_work.message_shown = 0;
        obj_tick_class(OBJ_CLASS_FX);
        g_vmu_check_work.st[0] = VMU_CHECK_RUN;
        g_vmu_check_work.st[1] = VMU_CHECK_MODE_START;
        g_vmu_check_work.st[2] = 0;
        break;
    case VMU_CHECK_RUN:
        vmu_check_dispatch(&g_vmu_check_work);
        break;
    case VMU_CHECK_FINISH:
        g_vmu_check_work.st[0] = VMU_CHECK_DONE;
        g_vmu_check_work.message_shown = 0;
        g_vmu_check_work.done = 1;
        obj_tick_class(OBJ_CLASS_FX);
        break;
    case VMU_CHECK_DONE:
        g_vmu_check_work.message_shown = 0;
        g_game_state.f44 = 1;
        g_game_state.join_locked = 1;
        g_vmu_check_done = 1;
        break;
    }
}

/* Runs the current VMU_CHECK_MODE_ step */
void vmu_check_dispatch(VmuWork *work)
{
    switch (work->st[1]) {
    case VMU_CHECK_MODE_START:
        work->st[1]++;
        work->st[2] = 0;
        vmu_check_create_obj();
    case VMU_CHECK_MODE_SCAN:
        vmu_check_select_port(work);
        break;
    case VMU_CHECK_MODE_NO_CARD:
        vmu_check_mode_02(work);
        break;
    case VMU_CHECK_MODE_NO_SPACE:
        vmu_check_mode_03(work);
        break;
    case VMU_CHECK_MODE_NO_SAVE:
        vmu_check_mode_04(work);
        break;
    case VMU_CHECK_MODE_LOAD:
        vmu_check_do_load(work);
        break;
    case VMU_CHECK_MODE_LOADED:
        vmu_check_mode_07(work);
        break;
    case VMU_CHECK_MODE_LOAD_FAILED:
        vmu_check_mode_08(work);
        break;
    case VMU_CHECK_MODE_REGION_NOTICE:
        vmu_check_mode_09(work);
        break;
    }
    obj_tick_class(OBJ_CLASS_FX);
    obj_update_matrices_class(OBJ_CLASS_FX);
}

void vmu_check_mode_02(VmuWork *work)
{
    if (vmu_check_select_port(work)) {
        return;
    }
    switch (work->st[2]) {
    case 0:
        work->st[2]++;
        vmu_check_run_objects();
        vmu_check_show_message(0);
        vmu_check_show_message(1);
        vmu_check_debug_print_stub(0, 4);
        work->timer = 600;
    case 1:
        if (--work->timer != 0 && !vmu_check_start_pressed()) {
            break;
        }
        save_reset_all_data();
        vmu_check_run_objects();
        g_vmu_check_work.st[0] = VMU_CHECK_FINISH;
        break;
    }
}

void vmu_check_mode_03(VmuWork *work)
{
    if (vmu_check_select_port(work)) {
        return;
    }
    switch (work->st[2]) {
    case 0:
        work->st[2]++;
        vmu_check_run_objects();
        vmu_check_show_message(4);
        vmu_check_show_message(5);
        vmu_check_debug_print_stub(0, 4);
        work->timer = 600;
    case 1:
        if (--work->timer != 0 && !vmu_check_start_pressed()) {
            break;
        }
        save_reset_all_data();
        vmu_check_run_objects();
        g_vmu_check_work.st[0] = VMU_CHECK_FINISH;
        break;
    }
}

/* Loads the save file, then the VMU game's data when the card has it */
void vmu_check_do_load(VmuWork *work)
{
    int result;

    switch (work->st[2]) {
    case 0:
        work->st[2]++;
        vmu_check_run_objects();
    case 1:
        result = vmu_step_load(work->port);
        switch (result) {
        case VMU_STEP_BUSY:
            break;
        case VMU_STEP_OK:
            work->st[2]++;
            break;
        default:
            work->st[1] = VMU_CHECK_MODE_LOAD_FAILED;
            work->st[2] = 0;
            break;
        }
        break;
    case 2:
        if ((work->vmgame = vmu_get_vmgame_mask()) < 0) {
            break;
        }
        if ((1 << work->port) & work->vmgame) {
            work->st[2]++;
        } else {
            work->st[1] = VMU_CHECK_MODE_LOADED;
            work->st[2] = 0;
            break;
        }
        break;
    case 3:
        result = vmu_step_load_vmgame(work->port);
        switch (result) {
        case VMU_STEP_BUSY:
            break;
        default:
            work->st[1] = VMU_CHECK_MODE_LOADED;
            work->st[2] = 0;
            break;
        }
        break;
    }
}

/* No save file on any card: finish without a notice */
void vmu_check_mode_04(VmuWork *work)
{
    vmu_check_run_objects();
    g_vmu_check_work.st[0] = VMU_CHECK_FINISH;
}

/* "Loaded" notice for two seconds or until A or B */
void vmu_check_mode_07(VmuWork *work)
{
    switch (work->st[2]) {
    case 0:
        work->st[2]++;
        vmu_check_run_objects();
        vmu_check_show_message(3);
        work->timer = 120;
        break;
    case 1:
        if (--work->timer == 0 || vmu_check_pad_pressed(BTN_AB)) {
            vmu_check_run_objects();
            g_vmu_check_work.st[0] = VMU_CHECK_FINISH;
        }
        break;
    }
}

/* "Load failed" notice; the save data goes back to its defaults */
void vmu_check_mode_08(VmuWork *work)
{
    switch (work->st[2]) {
    case 0:
        work->st[2]++;
        vmu_check_run_objects();
        vmu_check_show_message(2);
        save_reset_all_data();
        work->timer = 120;
        break;
    case 1:
        if (--work->timer == 0 || vmu_check_pad_pressed(BTN_AB)) {
            vmu_check_run_objects();
            g_vmu_check_work.st[0] = VMU_CHECK_FINISH;
        }
        break;
    }
}

/* Notice shown for region variant 2 before the check starts */
void vmu_check_mode_09(VmuWork *work)
{
    switch (work->st[2]) {
    case 0:
        work->st[2]++;
        vmu_check_run_objects();
        vmu_check_show_message(6);
        save_reset_all_data();
        work->timer = 120;
        break;
    case 1:
        if (--work->timer == 0) {
            vmu_check_run_objects();
            g_vmu_check_work.st[0] = VMU_CHECK_RESTART;
        }
        break;
    }
}

/* Picks the first card that has a save file */
void vmu_first_port_from_mask(VmuWork *work)
{
    int i;

    work->port = 0;
    for (i = 0; i < 8; i++) {
        if (work->save & (1 << i)) {
            work->port = i;
            break;
        }
    }
}

/* Looks at the cards and picks the next mode */
char vmu_check_select_port(VmuWork *work)
{
    if ((work->ready = vmu_get_ready_mask()) < 0) {
        return -1;
    }
    if (work->ready == 0) {
        if (work->st[1] == VMU_CHECK_MODE_NO_CARD) {
            return 0;
        }
        g_vmu_check_work.st[1] = VMU_CHECK_MODE_NO_CARD;
        g_vmu_check_work.st[2] = 0;
        return 1;
    } else {
        work->save = vmu_get_savefile_mask();
        work->space = vmu_get_free_space_mask();
        work->vmgame = vmu_get_vmgame_mask();
        work->vmgame_space = vmu_get_vmgame_space_mask();
        if (work->save) {
            vmu_first_port_from_mask(work);
            g_vmu_check_work.st[1] = VMU_CHECK_MODE_LOAD;
            g_vmu_check_work.st[2] = 0;
            return 1;
        }
        if (work->space) {
            g_vmu_check_work.st[1] = VMU_CHECK_MODE_NO_SAVE;
            g_vmu_check_work.st[2] = 0;
            return 1;
        } else {
            if (work->st[1] == VMU_CHECK_MODE_NO_SPACE) {
                return 0;
            }
            g_vmu_check_work.st[1] = VMU_CHECK_MODE_NO_SPACE;
        }
    }
    g_vmu_check_work.st[2] = 0;
    return 1;
}

/* Object tick that copies a VMS CHECK state byte into the object */
void vmu_check_copy_state_to_obj(GameObject *obj)
{
    obj->visible = g_vmu_check_work.message_shown;
}

void vmu_check_create_obj(void)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = 2;
        obj->visible = 0;
        obj->update = vmu_check_copy_state_to_obj;
        obj->flags = DRAW_POS_ROT;
        obj->prio = 0;
        obj->pos.x = obj->pos.y = obj->pos.z = 0.0f;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->part[0]->active = 1;
        obj->part[0]->timer = 0;
        obj->part[0]->flags = DRAW_POS_ROT;
        obj_part_set_model(obj->part[0], g_res_vms_check, 16);
    }
}

void vmu_check_message_update(GameObject *obj)
{
    if (g_vmu_check_work.done)
        obj_destroy(obj);
}

void vmu_check_show_message(signed char message)
{
    GameObject *obj;

    g_vmu_check_work.done = 0;
    g_vmu_check_work.message_shown = 1;
    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = 2;
        obj->visible = 1;
        obj->update = vmu_check_message_update;
        obj->flags = DRAW_POS_ROT;
        obj->prio = 0;
        obj->pos.x = obj->pos.y = obj->pos.z = 0.0f;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->kind = message;
        obj->part[0]->active = 1;
        obj->part[0]->timer = 0;
        obj->part[0]->flags = DRAW_POS_ROT;
        obj_part_set_model(obj->part[0], g_res_vms_check, k_vmu_check_messages[message].model);
        obj->part[0]->pos = k_vmu_check_messages[message].pos;
    }
}

/* Empty debug print left in the VMS CHECK states */
void vmu_check_debug_print_stub(int unused_a, int unused_b)
{
    char buf[4];
}

int vmu_check_run_objects(void)
{
    switch (g_vmu_check_running = 1) {
    default:
        obj_tick_class(OBJ_CLASS_FX);
    }
    g_vmu_check_running = 0;
}

char vmu_check_start_pressed(void)
{
    if ((g_pad_state[0].trig & BTN_START) || (g_pad_state[1].trig & BTN_START)) {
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
