/* @unit 0c0a8388-0c0a84d4 -macsave=1 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"


void menu_ui_task_17(GameObject *o)
{
    Vec3 v1;
    Vec3 v2;
    int i;

    v1 = k_menu_ui_task17_pos;
    v2 = k_menu_ui_task17_scale;

    switch (o->state) {
    case 0:
        o->state++;
        o->sub = 0;
        o->timer = 10;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        for (i = 0; i < 10; i++) {
            obj_part_set_model_with_pose(o->part[i], g_res_csel_ksel, i + 48);
            if (i != 8 && i != 9) {
                o->part[i]->active = 1;
            }
            o->part[i]->flags = 15;
            o->part[i]->pos = k_menu_ui_task_13_pos[k_csel_char_slots[i]];
        }
    case 1:
        if (g_boot_screen_step[0] >= 3) {
            o->state++;
        }
        break;
    case 2:
        o->pos.y -= 4.0f;
        if (o->pos.y == -100.0f) {
            o->state++;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}
