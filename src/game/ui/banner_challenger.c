/* @unit 0c0584e8-0c05876c -macsave=1 -extra=a=400 */
/* The NEW CHALLENGER banner */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
typedef struct {
    Vec3 pos;
    Vec3 scale;
    signed char model, model2;
} Title;
extern Title k_banner_new_challenger_parts[23];

void fx_tick_banner_new_challenger(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj_part_set_model(obj->part[0], g_res_font,
                           k_banner_new_challenger_parts[obj->kind].model);
        obj->part[0]->active = 1;
        obj->part[0]->pos = k_banner_new_challenger_parts[obj->kind].pos;
        obj->part[0]->scale = k_banner_new_challenger_parts[obj->kind].scale;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW;
        obj_part_set_model(obj->part[1], g_res_font,
                           k_banner_new_challenger_parts[obj->kind].model2 + 1);
        obj->part[1]->active = 1;
        obj->part[1]->pos = k_banner_new_challenger_parts[obj->kind].pos;
        obj->part[1]->scale = k_banner_new_challenger_parts[obj->kind].scale;
        obj->part[1]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW;
        obj->timer = 1;
        obj->state++;
    case 1:
        switch (obj->sub) {
        case 0:
            if (--obj->timer == 0) {
                obj->timer = 1;
                obj->sub++;
            }
            break;
        case 1:
            if (--obj->timer == 0) {
                obj->part[0]->active = 1;
                obj->part[1]->active = 1;
                obj->part[0]->pos.z = 0.0f;
                obj->part[1]->pos.z = 0.0f;
                obj->part[1]->scale.z = 0.299999982f;
                obj->sub++;
            }
            break;
        case 2:
            obj->part[0]->pos.z -= 0.199999988f;
            obj->part[1]->pos.z -= 0.199999988f;
            if (obj->part[1]->pos.z <= -5.0f)
                obj->sub++;
            break;
        case 3:
            obj->part[1]->scale.z -= 0.0299999993f;
            if (obj->part[1]->scale.z < 0.0f)
                obj->sub++;
            break;
        case 4:
            if (g_boot_screen_step[0] != 7)
                obj->state++;
            break;
        }
        return;
    default:
        obj_destroy(obj);
        break;
    }
}

void fx_spawn_banner_new_challenger(void)
{
    GameObject *obj;
    int i;
    Vec3 scale;

    scale = k_banner_new_challenger_scale;
    for (i = 0; i < 23; i++) {
        if ((obj = obj_create(OBJ_CLASS_DELAYED, 1, 2, 0)) != 0) {
            obj->active = 1;
            obj->kind = i;
            obj->update = fx_tick_banner_new_challenger;
            obj->scale = scale;
        }
    }
}
