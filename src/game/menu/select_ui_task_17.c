/* @unit 0c0a8388-0c0a84d4 -macsave=1 -extra=a=400 */
/* Update of player select UI task 17 */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"


void menu_ui_task_17(GameObject *obj)
{
    Vec3 start_pos;
    Vec3 start_scale;
    int i;

    start_pos = k_menu_ui_task17_pos;
    start_scale = k_menu_ui_task17_scale;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->sub = 0;
        obj->timer = 10;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        for (i = 0; i < 10; i++) {
            obj_part_set_model_with_pose(obj->part[i], g_res_csel_ksel, i + 48);
            if (i != 8 && i != 9) {
                obj->part[i]->active = 1;
            }
            obj->part[i]->flags = DRAW_POS_ROT;
            obj->part[i]->pos = k_menu_ui_task_13_pos[k_csel_char_slots[i]];
        }
    case 1:
        if (g_boot_screen_step[0] >= PLAY_STAGE_SELECT) {
            obj->state++;
        }
        break;
    case 2:
        obj->pos.y -= 4.0f;
        if (obj->pos.y == -100.0f) {
            obj->state++;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
