/* @unit 0c0d7108-0c0d71f4 @fill 00 -extra=a=400 */
/* Entry of the test mode. */

#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

typedef struct Scratch {
    unsigned char a[6]; /* 0x00 */
    unsigned char b[6]; /* 0x06 */
    unsigned char c[3]; /* 0x0C */
} Scratch;

extern Scratch g_coin_work;
extern Vec3 g_cam_forward_xz;

/* Scene that initialises the screen and runs the test mode menu */
void testmode_scene_run(void)
{
    switch (g_game_work.scene) {
    case 0:
        gfx_set_background_color(0xFF000000, 0xFF000000, 0xFF000000);
        g_game_work.step[0] = g_game_work.step[1] = g_game_work.step[2] = g_game_work.step[3] =
            g_game_work.step[4] = g_game_work.step[5] = g_game_work.step[6] = g_game_work.step[7] =
                g_game_work.step[8] = g_game_work.step[9] = 0;
        g_game_work.scene = 1;
        ui_fade_reset();
        memset(g_coin_work.a, 0, 6);
        memset(g_coin_work.b, 0, 6);
        g_coin_work.c[0] = 0;
        g_coin_work.c[1] = 0;
        g_coin_work.c[2] = 0;
        res_switch_scene(RES_SCENE_TEST_MODE);
    case 1:
        g_scene_light_dir.x = 1.0f;
        g_scene_light_dir.y = 0.0f;
        g_scene_light_dir.z = 0.0f;
        g_cam_forward_xz.x = 1.0f;
        g_cam_forward_xz.y = 0.0f;
        g_cam_forward_xz.z = 0.0f;
        g_game_work.scene = 2;
        fxslot_setup_scene_lights(0, 0);
        break;
    case 2:
        testmode_menu_scene_update();
        break;
    }
}
