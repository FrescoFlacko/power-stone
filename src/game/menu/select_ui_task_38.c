/* @unit 0c0aba84-0c0abd20 -extra=a=400 */
/* Select UI task 38 */
#define OWN_g_boot_screen_step
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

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
    GameObject *obj;
    Vec3 scale;

    scale = k_menu_ui_spawn_38_scale;
    if ((obj = obj_create(OBJ_CLASS_FX, 1, 8, 0)) != 0) {
        obj->active = 1;
        obj->update = menu_ui_task_38;
        obj->scale = scale;
        obj->owner = menu_find_cursor_task();
    }
}

/* Shows eight ring pieces around the globe that turn with it. When the last step starts they turn
   against each other for 60 frames and fade out. */
void menu_ui_task_38(GameObject *obj)
{
    int i;

    if (obj->owner == 0) {
        obj_destroy(obj);
        return;
    }
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->sub = 0;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        for (i = 0; i < 8; i++) {
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U)
                i = i & 1;
            obj_part_set_model_with_pose(obj->part[i], g_res_csel_ksel, i + 6);
            obj->part[i]->active = 1;
            obj->part[i]->flags = DRAW_POS_ROT;
            obj->part[i]->rot.y = 0;
        }
        break;
    case 1:
        /* never runs: steers SHC's register and scheduling choices (README.md) */
        if (0U)
            obj->rot.x = 8;
        obj->rot.y = obj->owner->part[0]->rot.y + 0xA93E;
        obj->rot.y &= ANGLE_MASK;
        if (g_boot_screen_step.f3 == 2 && g_boot_screen_step.f4 == 1) {
            obj->state++;
            obj->sub = 0;
            obj->timer = 60;
        }
        break;
    case 2:
        obj->rot.y = obj->owner->part[0]->rot.y + 0xA93E;
        obj->rot.y &= ANGLE_MASK;
        for (i = 0; i < 8; i++) {
            if (i & 1)
                obj->part[i]->rot.y += 182;
            else
                obj->part[i]->rot.y -= 182;
            obj->part[i]->rot.y &= ANGLE_MASK;
        }
        if (--obj->timer == 0) {
            obj->state++;
            obj->sub = 0;
            obj->timer = 60;
            for (i = 0; i < 8; i++) {
                obj->part[i]->flags = DRAW_POS_ROT | DRAW_ALPHA;
                obj->part[i]->color.a = 1.0f;
            }
        }
        break;
    case 3:
        obj->rot.y = obj->owner->part[0]->rot.y + 0xA93E;
        obj->rot.y &= ANGLE_MASK;
        for (i = 0; i < 8; i++) {
            obj->part[i]->color.a -= 0.049999997f;
            if (obj->part[i]->color.a < 0.0f) {
                obj->part[i]->color.a = 0.0f;
                obj->state++;
                obj->sub = 0;
            }
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
