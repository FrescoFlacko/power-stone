/* @unit 0c058ba4-0c058ef4 -macsave=1 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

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
    GameObject *o;
    int i;
    Vec3 s;

    s = k_banner_continue_test_scale;
    for (i = 0; i < 9; i++) {
        if ((o = obj_create(6, 1, 2, 0)) != 0) {
            o->active = 1;
            o->kind = i;
            o->update = (void (*)(GameObject *)) & fx_tick_banner_continue_test;
            o->scale = s;
        }
    }
}

void fx_tick_banner_the_end_test(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        obj_part_set_model(o->part[0], g_res_font, k_banner_the_end_test_parts[0][o->kind].model);
        o->part[0]->active = 0;
        o->part[0]->pos = k_banner_the_end_test_parts[0][o->kind].pos;
        o->part[0]->scale = k_banner_the_end_test_parts[0][o->kind].scale;
        o->part[0]->flags = 799;
        o->part[0]->color.r = 1.0f;
        o->part[0]->color.g = 0.0f;
        o->part[0]->color.b = 0.0f;
        obj_part_set_model(o->part[1], g_res_font, k_banner_the_end_test_parts[0][o->kind].model2 + 1);
        o->part[1]->active = 0;
        o->part[1]->pos = k_banner_the_end_test_parts[0][o->kind].pos;
        o->part[1]->scale = k_banner_the_end_test_parts[0][o->kind].scale;
        o->part[1]->flags = 799;
        o->part[1]->color.r = 0.799999952f;
        o->part[1]->color.g = 0.799999952f;
        o->part[1]->color.b = 0.799999952f;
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
                o->part[1]->active = 1;
                o->part[1]->pos.z = 0.0f;
                o->part[1]->scale.z = 1.0f;
                o->sub++;
            }
            break;
        case 2:
            o->part[1]->pos.z -= 0.199999988f;
            if (o->part[1]->pos.z <= -5.0f)
                o->sub++;
            break;
        case 3:
            o->part[1]->scale.z -= 0.0199999996f;
            if (o->part[1]->scale.z < 0.0f) {
                o->part[0]->active = 1;
                o->sub++;
            }
            break;
        case 4:
            if (g_banner_test_state == 1) {
                o->part[0]->scale.x = 0.0799999982f;
                o->part[0]->scale.y = 0.0799999982f;
            } else {
                o->part[0]->scale.x = 0.0799999982f;
                o->part[0]->scale.y = 0.0399999991f;
            }
            break;
        default:
            break;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void fx_spawn_banner_the_end_test(void)
{
    GameObject *o;
    int i;
    Vec3 s;

    s = k_banner_the_end_test_scale;
    for (i = 0; i < 6; i++) {
        if ((o = obj_create(6, 1, 2, 0)) != 0) {
            o->active = 1;
            o->kind = i;
            o->update = fx_tick_banner_the_end_test;
            o->scale = s;
        }
    }
}
