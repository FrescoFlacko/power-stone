/* @unit 0c058ba4-0c058ef4 -macsave=1 -extra=a=400 */
/* Test version of the THE END banner, and the spawner of the CONTINUE test */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

extern struct {
    int x;
} fx_tick_banner_continue_test;
typedef struct {
    Vec3 pos;
    Vec3 scale;
    signed char model, model2;
} Title;
extern Title k_banner_the_end_test_parts[1][6];

void fx_spawn_banner_continue_test(void)
{
    GameObject *obj;
    int i;
    Vec3 scale;

    scale = k_banner_continue_test_scale;
    for (i = 0; i < 9; i++) {
        if ((obj = obj_create(OBJ_CLASS_DELAYED, 1, 2, 0)) != 0) {
            obj->active = 1;
            obj->kind = i;
            obj->update = (void (*)(GameObject *)) & fx_tick_banner_continue_test;
            obj->scale = scale;
        }
    }
}

/* Test version of THE END: the text appears the same way but stays on screen, and
   g_banner_test_state switches it between two heights. */
void fx_tick_banner_the_end_test(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj_part_set_model(obj->part[0], g_res_font,
                           k_banner_the_end_test_parts[0][obj->kind].model);
        obj->part[0]->active = 0;
        obj->part[0]->pos = k_banner_the_end_test_parts[0][obj->kind].pos;
        obj->part[0]->scale = k_banner_the_end_test_parts[0][obj->kind].scale;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW | DRAW_TINT;
        obj->part[0]->color.r = 1.0f;
        obj->part[0]->color.g = 0.0f;
        obj->part[0]->color.b = 0.0f;
        obj_part_set_model(obj->part[1], g_res_font,
                           k_banner_the_end_test_parts[0][obj->kind].model2 + 1);
        obj->part[1]->active = 0;
        obj->part[1]->pos = k_banner_the_end_test_parts[0][obj->kind].pos;
        obj->part[1]->scale = k_banner_the_end_test_parts[0][obj->kind].scale;
        obj->part[1]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW | DRAW_TINT;
        obj->part[1]->color.r = 0.799999952f;
        obj->part[1]->color.g = 0.799999952f;
        obj->part[1]->color.b = 0.799999952f;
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
                obj->part[1]->active = 1;
                obj->part[1]->pos.z = 0.0f;
                obj->part[1]->scale.z = 1.0f;
                obj->sub++;
            }
            break;
        case 2:
            obj->part[1]->pos.z -= 0.199999988f;
            if (obj->part[1]->pos.z <= -5.0f)
                obj->sub++;
            break;
        case 3:
            obj->part[1]->scale.z -= 0.0199999996f;
            if (obj->part[1]->scale.z < 0.0f) {
                obj->part[0]->active = 1;
                obj->sub++;
            }
            break;
        case 4:
            if (g_banner_test_state == 1) {
                obj->part[0]->scale.x = 0.0799999982f;
                obj->part[0]->scale.y = 0.0799999982f;
            } else {
                obj->part[0]->scale.x = 0.0799999982f;
                obj->part[0]->scale.y = 0.0399999991f;
            }
            break;
        default:
            break;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

void fx_spawn_banner_the_end_test(void)
{
    GameObject *obj;
    int i;
    Vec3 scale;

    scale = k_banner_the_end_test_scale;
    for (i = 0; i < 6; i++) {
        if ((obj = obj_create(OBJ_CLASS_DELAYED, 1, 2, 0)) != 0) {
            obj->active = 1;
            obj->kind = i;
            obj->update = fx_tick_banner_the_end_test;
            obj->scale = scale;
        }
    }
}
