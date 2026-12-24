/* @unit 0c0a99d0-0c0a9d9c -extra=a=400 */
/* Stage select UI tasks 24 and 25 */

#include "game/globals.h"
#include "../include/ps1_ui_constants.h"


extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern void menu_ui_task_25(GameObject *o);

void menu_ui_task_24_bind_models(GameObject *obj, signed char idx)
{
    if (idx == 0) {
        obj_part_set_model(obj->part[idx], &g_res_csel_ksel, 36);
        obj->part[idx]->vel.x = -600.0f;
        obj->part[idx]->vel.y = 50.0f;
    } else {
        obj_part_set_model(obj->part[idx], &g_res_csel_ksel, 37);
        obj->part[idx]->vel.x = 600.0f;
        obj->part[idx]->vel.y = 50.0f;
    }
    obj->part[idx]->active = 1;
    obj->part[idx]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW;
    obj->part[idx]->scale.x = -(obj->pos.z * 0.7f) / SCREEN_W;
    obj->part[idx]->scale.y = -(obj->pos.z * 0.7f) / SCREEN_H;
    obj->part[idx]->scale.z = 1.0f;
}

/* Shows the stage name before the match: its two halves meet in the middle from the left and
   right, then move up together. It ends when the intro moves to step 3. */
void menu_ui_task_24(GameObject *obj)
{
    int i;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->sub = 0;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->kind = k_csel_announce_names[g_stage_id];
        obj->pos.x = 0.0f;
        obj->pos.y = 0.0f;
        obj->pos.z = -50.0f;
        obj->scale.x = 1.0f;
        obj->scale.y = 1.0f;
        obj->scale.z = 1.0f;
        obj->vel.x = 0.0f;
        obj->vel.y = 0.0f;
        menu_ui_task_24_bind_models(obj, 0);
        menu_ui_task_24_bind_models(obj, 1);
        for (i = 0; i < 2; i++) {
            obj->part[i]->pos.x = -(obj->pos.z * obj->part[i]->vel.x * 1.0f) / SCREEN_W;
            obj->part[i]->pos.y = -(obj->pos.z * obj->part[i]->vel.y * 1.0f) / SCREEN_H;
        }
        obj->pos.x = -(obj->pos.z * obj->vel.x * 1.0f) / SCREEN_W;
        obj->pos.y = -(obj->pos.z * obj->vel.y * 1.0f) / SCREEN_H;
    case 1:
        switch (obj->sub) {
        case 0:
            obj->sub++;
        case 1:
            obj->part[0]->vel.x += 50.0f;
            obj->part[1]->vel.x -= 50.0f;
            if (obj->part[0]->vel.x >= 0.0f) {
                obj->sub++;
                obj->part[0]->vel.x = 0.0f;
                obj->part[1]->vel.x = 0.0f;
            }
            break;
        case 2:
            obj->part[0]->vel.y += 20.0f;
            obj->part[1]->vel.y += 20.0f;
            if (obj->part[0]->vel.y >= 150.0f) {
                obj->part[0]->vel.y = 150.0f;
                obj->part[1]->vel.y = 150.0f;
                obj->sub++;
            }
            break;
        default:
            if (g_game_work.step[1] == 3) {
                obj->state++;
                obj->sub = 0;
            }
            break;
        }
        for (i = 0; i < 2; i++) {
            obj->part[i]->pos.x = -(obj->pos.z * obj->part[i]->vel.x * 1.0f) / SCREEN_W;
            obj->part[i]->pos.y = -(obj->pos.z * obj->part[i]->vel.y * 1.0f) / SCREEN_H;
        }
        obj->pos.x = -(obj->pos.z * obj->vel.x * 1.0f) / SCREEN_W;
        obj->pos.y = -(obj->pos.z * obj->vel.y * 1.0f) / SCREEN_H;
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

void menu_ui_spawn_25(signed char slot, signed char index, signed char total)
{
    Vec3 scale;
    GameObject *obj;

    scale = k_menu_ui_spawn_25_scale;
    if ((obj = obj_create(OBJ_CLASS_FX, 1, 8, 0)) != 0) {
        obj->active = 1;
        obj->scale = scale;
        obj->update = menu_ui_task_25;
        obj->slot = slot;
        obj->count_b = index;
        obj->count_c = total;
    }
}
