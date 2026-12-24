/* @unit 0c055d38-0c05600c -macsave=1 -extra=a=400 */
/* Update of the ACTION banner that opens a round */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    Vec3 pos; /* 0x00 */
    Vec3 scale; /* 0x0C */
    signed char id0; /* 0x18 */
    signed char id1; /* 0x19 */
} Row;
extern Row k_banner_action_parts[7];

/* Runs one letter of the ACTION banner. The letter and its copy fly in together, both red, and the
   copy flattens away. The letter then turns white over 25 frames and fades over another 25. */
void fx_tick_banner_action(GameObject *obj)
{
    if (game_play_is_state_07()) {
        obj->state = 2;
    }
    switch (obj->state) {
    case 0:
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj_part_set_model(obj->part[0], g_res_font, k_banner_action_parts[obj->kind].id0);
        obj->part[0]->active = 0;
        obj->part[0]->pos = k_banner_action_parts[obj->kind].pos;
        obj->part[0]->scale = k_banner_action_parts[obj->kind].scale;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW | DRAW_TINT;
        obj->part[0]->color.r = 1.0f;
        obj->part[0]->color.g = 0.0f;
        obj->part[0]->color.b = 0.0f;
        obj_part_set_model(obj->part[1], g_res_font, k_banner_action_parts[obj->kind].id1 + 1);
        obj->part[1]->active = 0;
        obj->part[1]->pos = k_banner_action_parts[obj->kind].pos;
        obj->part[1]->scale = k_banner_action_parts[obj->kind].scale;
        obj->part[1]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW | DRAW_TINT;
        obj->part[1]->color.r = 1.0f;
        obj->part[1]->color.g = 0.0f;
        obj->part[1]->color.b = 0.0f;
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
            if (obj->part[1]->pos.z <= -5.0f) {
                obj->part[0]->active = 1;
                obj->sub++;
            }
            break;
        case 3:
            obj->part[1]->scale.z -= 0.0299999993f;
            if (obj->part[1]->scale.z < 0.0f) {
                obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW | DRAW_TINT | DRAW_ALPHA;
                obj->part[0]->color.a = 1.0f;
                obj->timer = 25;
                obj->sub++;
            }
            break;
        case 4:
            obj->part[0]->color.g += 0.0399999991f;
            obj->part[0]->color.b += 0.0399999991f;
            if (--obj->timer == 0) {
                obj->timer = 25;
                obj->sub++;
            }
            break;
        case 5:
            obj->part[0]->color.a -= 0.0399999991f;
            if (--obj->timer == 0) {
                obj->state++;
            }
            break;
        }
        return;
    default:
        obj_destroy(obj);
        break;
    }
}
