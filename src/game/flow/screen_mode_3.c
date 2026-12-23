/* @unit 0c0d7f30-0c0d80d4 */
#define OWN_g_game_work
#define OWN_game_reset_objects
#include "game/globals.h"
#include "game/protos.h"

struct G {
    unsigned char s;
    char pd[3];
    unsigned char a[10];
    char pad[285];
    char b299;
    char pad2[2];
    char b302;
};
extern struct G g_game_work;
extern GameObject g_screen_fade_rgb;
void game_reset_objects();
void vmu_autosave_scene_update(void)
{
    unsigned char *p;
    switch (g_game_work.s) {
    case 0:
        gfx_set_background_color(0xff000000, 0xff000000, 0xff000000);
        g_game_work.s = 1;
        p = &g_game_work.a[0];
        p[0] = p[1] = p[2] = p[3] = p[4] = p[5] = p[6] = p[7] = p[8] = p[9] = 0;
        game_reset_objects(p);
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
        if (!g_game_work.b299 && !g_game_work.b302) {
            vmu_autosave_scene_step();
            cam_update_view_matrices();
            fxslot_update_all();
            game_frame_noop_hook();
        }
        game_draw_frame();
    }
}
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
        res_switch_scene(2);
        res_switch_scene(13);
        logo_spawn_overlay(0.5f);
    case 1:
        vmu_menu_autosave_prompt_main();
        break;
    case 2:
        game_reset_objects();
        g_7f2f06 = 0;
        break;
    }
    obj_tick_class(5);
    obj_update_matrices_class(5);
}
