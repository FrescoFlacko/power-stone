/* @unit 0c055d38-0c05600c -macsave=1 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    Vec3 pos; /* 0x00 */
    Vec3 scale; /* 0x0C */
    signed char id0; /* 0x18 */
    signed char id1; /* 0x19 */
} Row;
extern Row k_banner_action_parts[7];

void fx_tick_banner_action(GameObject *o)
{
    if (game_play_is_state_07()) {
        o->state = 2;
    }
    switch (o->state) {
    case 0:
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        obj_part_set_model(o->part[0], g_res_font, k_banner_action_parts[o->kind].id0);
        o->part[0]->active = 0;
        o->part[0]->pos = k_banner_action_parts[o->kind].pos;
        o->part[0]->scale = k_banner_action_parts[o->kind].scale;
        o->part[0]->flags = 0x31F;
        o->part[0]->color.r = 1.0f;
        o->part[0]->color.g = 0.0f;
        o->part[0]->color.b = 0.0f;
        obj_part_set_model(o->part[1], g_res_font, k_banner_action_parts[o->kind].id1 + 1);
        o->part[1]->active = 0;
        o->part[1]->pos = k_banner_action_parts[o->kind].pos;
        o->part[1]->scale = k_banner_action_parts[o->kind].scale;
        o->part[1]->flags = 0x31F;
        o->part[1]->color.r = 1.0f;
        o->part[1]->color.g = 0.0f;
        o->part[1]->color.b = 0.0f;
        o->timer = 1;
        o->state++;
    case 1:
        switch (o->sub) {
        case 0:
            if (--o->timer == 0) {
                o->timer = 1;
                o->sub++;
            }
            break;
        case 1:
            if (--o->timer == 0) {
                o->part[0]->active = 1;
                o->part[1]->active = 1;
                o->part[0]->pos.z = 0.0f;
                o->part[1]->pos.z = 0.0f;
                o->part[1]->scale.z = 0.299999982f;
                o->sub++;
            }
            break;
        case 2:
            o->part[0]->pos.z -= 0.199999988f;
            o->part[1]->pos.z -= 0.199999988f;
            if (o->part[1]->pos.z <= -5.0f) {
                o->part[0]->active = 1;
                o->sub++;
            }
            break;
        case 3:
            o->part[1]->scale.z -= 0.0299999993f;
            if (o->part[1]->scale.z < 0.0f) {
                o->part[0]->flags = 0x71F;
                o->part[0]->color.a = 1.0f;
                o->timer = 25;
                o->sub++;
            }
            break;
        case 4:
            o->part[0]->color.g += 0.0399999991f;
            o->part[0]->color.b += 0.0399999991f;
            if (--o->timer == 0) {
                o->timer = 25;
                o->sub++;
            }
            break;
        case 5:
            o->part[0]->color.a -= 0.0399999991f;
            if (--o->timer == 0) {
                o->state++;
            }
            break;
        }
        return;
    default:
        obj_destroy(o);
        break;
    }
}
