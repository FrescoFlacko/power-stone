/* @unit 0c0d7f30-0c0d80d4 */
/* The question about automatic saving, shown before the title. */
#define OWN_g_game_work
#define OWN_game_reset_objects
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"
#include "../include/ps1_ui_constants.h"

struct G {
    unsigned char scene;
    char pd[3];
    unsigned char step[10];
    char pad[285];
    char f12b;
    char pad2[2];
    char f12e;
};
extern struct G g_game_work;
extern GameObject g_screen_fade_rgb;
void game_reset_objects();
/* Main update of the automatic save question scene */
void vmu_autosave_scene_update(void)
{
    unsigned char *step;
    switch (g_game_work.scene) {
    case 0:
        gfx_set_background_color(0xff000000, 0xff000000, 0xff000000);
        g_game_work.scene = 1;
        step = &g_game_work.step[0];
        step[0] = step[1] = step[2] = step[3] = step[4] = step[5] = step[6] = step[7] = step[8] =
            step[9] = 0;
        game_reset_objects(step);
        cam_init_records();
        fxslot_setup_scene_lights(3, 0);
        vmu_menu_init();
        bgm_stop_streams();
        snd_stop_port(0);
        snd_stop_port(2);
        snd_stop_port(1);
        snd_stop_port(1);
        snd_stop_port(2);
        snd_stop_port(3);
        snd_stop_port(4);
        cam_request_mode(28, 0, 240);
    case 1:
        if (!g_game_work.f12b && !g_game_work.f12e) {
            vmu_autosave_scene_step();
            cam_update_view_matrices();
            fxslot_update_all();
            game_frame_noop_hook();
        }
        game_draw_frame();
    }
}
/* Automatic save question: loads the scene and runs the prompt */
void vmu_autosave_scene_step(void)
{
    switch (g_game_work_sub) {
    case 0:
        g_game_work_sub = 1;
        game_reset_objects();
        bgm_stop_all();
        (*(int *)&g_screen_fade_rgb.active) = (*(int *)&g_screen_fade_rgb.kind) =
            (*(int *)&g_screen_fade_rgb.state) = 0;
        cam_reset_shake(0, 0, 99, 0);
        res_switch_scene(RES_SCENE_TITLE);
        res_switch_scene(RES_SCENE_OPTION);
        logo_spawn_overlay(0.5f);
    case 1:
        vmu_menu_autosave_prompt_main();
        break;
    case 2:
        game_reset_objects();
        g_7f2f06 = 0;
        break;
    }
    obj_tick_class(OBJ_CLASS_FX);
    obj_update_matrices_class(OBJ_CLASS_FX);
}
