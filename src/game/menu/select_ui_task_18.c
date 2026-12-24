/* @unit 0c0a84d4-0c0a8600 -extra=a=400 */
/* Player select UI task 18 */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
#define SPR(n) (g_spr_bank_player_fx + (signed char)((n)*SPR_BANK_SIZE))
extern void obj_part_set_model_with_pose(ObjPart *part, void *res, char id);
void menu_ui_task_18(GameObject *o);

void menu_ui_spawn_18(void)
{
    Vec3 scale;
    GameObject *obj;

    scale = k_menu_ui_spawn_18_scale;
    if ((obj = obj_create(OBJ_CLASS_FX, 1, 2, 0)) != 0) {
        obj->active = 1;
        obj->scale = scale;
        obj->update = menu_ui_task_18;
    }
}

void menu_ui_task_18(GameObject *obj)
{
    Vec3 start_scale;
    int i;

    start_scale = k_menu_ui_task18_scale;
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->sub = 0;
        obj->timer = 10;
        obj->count_a = 0;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        /* never runs: steers SHC's register and scheduling choices (README.md) */
        if (0U)
            obj->state = 0;
        for (i = 0; i < 2; i++) {
            obj_part_set_model_with_pose(obj->part[i], g_res_csel_csel, 14 + i);
            obj->part[i]->active = 1;
            obj->part[i]->flags = DRAW_POS_ROT_SCALE;
        }
    case 1:
        if (g_boot_screen_step[0] >= PLAY_STAGE_SELECT) {
            obj->state++;
        }
        break;
    case 2:
    case 3:
    default:
        obj_destroy(obj);
        break;
    }
}
