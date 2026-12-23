/* @unit 0c0aba84-0c0abd20 -extra=a=400 */
#define OWN_g_boot_screen_step
#include "game/globals.h"

extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern GameObject *menu_find_cursor_task(void);
extern void obj_part_set_model_with_pose(ObjPart *p, void *res, int id);
typedef struct {
    unsigned char f0, f1, f2, f3, f4;
} Menu;
extern Menu g_boot_screen_step;
void menu_ui_task_38(GameObject *o);

void menu_ui_spawn_38(void)
{
    GameObject *o;
    Vec3 s;

    s = k_menu_ui_spawn_38_scale;
    if ((o = obj_create(5, 1, 8, 0)) != 0) {
        o->active = 1;
        o->update = menu_ui_task_38;
        o->scale = s;
        o->owner = menu_find_cursor_task();
    }
}

void menu_ui_task_38(GameObject *o)
{
    int i;

    if (o->owner == 0) {
        obj_destroy(o);
        return;
    }
    switch (o->state) {
    case 0:
        o->state++;
        o->sub = 0;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        for (i = 0; i < 8; i++) {
            if (0U)
                i = i & 1;
            obj_part_set_model_with_pose(o->part[i], g_res_csel_ksel, i + 6);
            o->part[i]->active = 1;
            o->part[i]->flags = 15;
            o->part[i]->rot.y = 0;
        }
        break;
    case 1:
        if (0U)
            o->rot.x = 8;
        o->rot.y = o->owner->part[0]->rot.y + 0xA93E;
        o->rot.y &= 0xFFFF;
        if (g_boot_screen_step.f3 == 2 && g_boot_screen_step.f4 == 1) {
            o->state++;
            o->sub = 0;
            o->timer = 60;
        }
        break;
    case 2:
        o->rot.y = o->owner->part[0]->rot.y + 0xA93E;
        o->rot.y &= 0xFFFF;
        for (i = 0; i < 8; i++) {
            if (i & 1)
                o->part[i]->rot.y += 182;
            else
                o->part[i]->rot.y -= 182;
            o->part[i]->rot.y &= 0xFFFF;
        }
        if (--o->timer == 0) {
            o->state++;
            o->sub = 0;
            o->timer = 60;
            for (i = 0; i < 8; i++) {
                o->part[i]->flags = 1039;
                o->part[i]->color.a = 1.0f;
            }
        }
        break;
    case 3:
        o->rot.y = o->owner->part[0]->rot.y + 0xA93E;
        o->rot.y &= 0xFFFF;
        for (i = 0; i < 8; i++) {
            o->part[i]->color.a -= 0.049999997f;
            if (o->part[i]->color.a < 0.0f) {
                o->part[i]->color.a = 0.0f;
                o->state++;
                o->sub = 0;
            }
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}
