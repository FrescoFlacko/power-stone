/* @unit 0c0a84d4-0c0a8600 -extra=a=400 */
#include "game/globals.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
#define SPR(n) (g_spr_bank_player_fx + (signed char)((n)*24))
extern void obj_part_set_model_with_pose(ObjPart *part, void *res, char id);
void menu_ui_task_18(GameObject *o);

void menu_ui_spawn_18(void)
{
    Vec3 scale;
    GameObject *o;

    scale = k_menu_ui_spawn_18_scale;
    if ((o = obj_create(5, 1, 2, 0)) != 0) {
        o->active = 1;
        o->scale = scale;
        o->update = menu_ui_task_18;
    }
}

void menu_ui_task_18(GameObject *o)
{
    Vec3 v;
    int i;

    v = k_menu_ui_task18_scale;
    switch (o->state) {
    case 0:
        o->state++;
        o->sub = 0;
        o->timer = 10;
        o->count_a = 0;
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        if (0U)
            o->state = 0;
        for (i = 0; i < 2; i++) {
            obj_part_set_model_with_pose(o->part[i], g_res_csel_csel, 14 + i);
            o->part[i]->active = 1;
            o->part[i]->flags = 31;
        }
    case 1:
        if (g_boot_screen_step[0] >= 3) {
            o->state++;
        }
        break;
    case 2:
    case 3:
    default:
        obj_destroy(o);
        break;
    }
}
