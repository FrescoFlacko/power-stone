/* @unit 0c0588d8-0c058ba4 -macsave=1 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    Vec3 pos; /* 0x00 */
    Vec3 scale; /* 0x0C */
    signed char id0; /* 0x18 */
    signed char id1; /* 0x19 */
} Row;
extern Row k_banner_continue_test_parts[8];

void fx_spawn_debug_font_viewer(char kind, Vec3 *pos)
{
    Vec3 v;
    GameObject *o;

    v = k_debug_font_viewer_scale;
    if ((o = obj_create(6, 1, 2, 0)) != 0) {
        o->active = 1;
        o->scale = v;
        o->update = fx_tick_debug_font_viewer;
        o->kind = kind;
        o->pos = *pos;
    }
}

void fx_tick_banner_continue_test(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        obj_part_set_model(o->part[0], g_res_font, k_banner_continue_test_parts[o->kind].id0);
        o->part[0]->active = 0;
        o->part[0]->pos = k_banner_continue_test_parts[o->kind].pos;
        o->part[0]->scale = k_banner_continue_test_parts[o->kind].scale;
        o->part[0]->flags = 0x31F;
        o->part[0]->color.r = 0.0f;
        o->part[0]->color.g = 0.0f;
        o->part[0]->color.b = 1.0f;
        obj_part_set_model(o->part[1], g_res_font, k_banner_continue_test_parts[o->kind].id1 + 1);
        o->part[1]->active = 0;
        o->part[1]->pos = k_banner_continue_test_parts[o->kind].pos;
        o->part[1]->scale = k_banner_continue_test_parts[o->kind].scale;
        o->part[1]->flags = 0x31F;
        o->part[1]->color.r = 0.0f;
        o->part[1]->color.g = 0.0f;
        o->part[1]->color.b = 1.0f;
        o->timer = 1;
        o->state++;
    case 1:
        switch (o->sub) {
        case 0:
            if (--o->timer == 0) {
                o->timer = 1;
                o->sub++;
            }
        case 1:
            if (--o->timer == 0) {
                o->part[1]->active = 1;
                o->part[1]->scale.z = 0.0f;
                o->sub++;
            }
            break;
        case 2:
            o->part[1]->scale.z += 0.049999997f;
            if (o->part[1]->scale.z > 0.5f) {
                o->part[0]->active = 1;
                o->sub++;
            }
            break;
        case 3:
            o->part[1]->scale.z -= 0.049999997f;
            if (o->part[1]->scale.z < 0.0f) {
                o->part[1]->active = 0;
                o->sub++;
            }
            break;
        case 4:
            if (g_banner_test_state == 0) {
                o->part[0]->scale.x = 0.0399999991f;
                o->part[0]->scale.y = 0.0799999982f;
            } else {
                o->part[0]->scale.x = 0.0399999991f;
                o->part[0]->scale.y = 0.0399999991f;
            }
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}
