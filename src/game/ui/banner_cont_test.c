/* @unit 0c0588d8-0c058ba4 -macsave=1 -extra=a=400 */
/* Test version of the CONTINUE banner, and the spawner of the debug font viewer */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    Vec3 pos; /* 0x00 */
    Vec3 scale; /* 0x0C */
    signed char id0; /* 0x18 */
    signed char id1; /* 0x19 */
} Row;
extern Row k_banner_continue_test_parts[8];

void fx_spawn_debug_font_viewer(char kind, Vec3 *pos)
{
    Vec3 scale;
    GameObject *obj;

    scale = k_debug_font_viewer_scale;
    if ((obj = obj_create(OBJ_CLASS_DELAYED, 1, 2, 0)) != 0) {
        obj->active = 1;
        obj->scale = scale;
        obj->update = fx_tick_debug_font_viewer;
        obj->kind = kind;
        obj->pos = *pos;
    }
}

/* Test version of the CONTINUE letters: they open like the real ones but stay on screen, and
   g_banner_test_state switches them between two heights. */
void fx_tick_banner_continue_test(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj_part_set_model(obj->part[0], g_res_font, k_banner_continue_test_parts[obj->kind].id0);
        obj->part[0]->active = 0;
        obj->part[0]->pos = k_banner_continue_test_parts[obj->kind].pos;
        obj->part[0]->scale = k_banner_continue_test_parts[obj->kind].scale;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW | DRAW_TINT;
        obj->part[0]->color.r = 0.0f;
        obj->part[0]->color.g = 0.0f;
        obj->part[0]->color.b = 1.0f;
        obj_part_set_model(obj->part[1], g_res_font,
                           k_banner_continue_test_parts[obj->kind].id1 + 1);
        obj->part[1]->active = 0;
        obj->part[1]->pos = k_banner_continue_test_parts[obj->kind].pos;
        obj->part[1]->scale = k_banner_continue_test_parts[obj->kind].scale;
        obj->part[1]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW | DRAW_TINT;
        obj->part[1]->color.r = 0.0f;
        obj->part[1]->color.g = 0.0f;
        obj->part[1]->color.b = 1.0f;
        obj->timer = 1;
        obj->state++;
    case 1:
        switch (obj->sub) {
        case 0:
            if (--obj->timer == 0) {
                obj->timer = 1;
                obj->sub++;
            }
        case 1:
            if (--obj->timer == 0) {
                obj->part[1]->active = 1;
                obj->part[1]->scale.z = 0.0f;
                obj->sub++;
            }
            break;
        case 2:
            obj->part[1]->scale.z += 0.049999997f;
            if (obj->part[1]->scale.z > 0.5f) {
                obj->part[0]->active = 1;
                obj->sub++;
            }
            break;
        case 3:
            obj->part[1]->scale.z -= 0.049999997f;
            if (obj->part[1]->scale.z < 0.0f) {
                obj->part[1]->active = 0;
                obj->sub++;
            }
            break;
        case 4:
            if (g_banner_test_state == 0) {
                obj->part[0]->scale.x = 0.0399999991f;
                obj->part[0]->scale.y = 0.0799999982f;
            } else {
                obj->part[0]->scale.x = 0.0399999991f;
                obj->part[0]->scale.y = 0.0399999991f;
            }
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
