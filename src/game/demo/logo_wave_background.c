/* @unit 0c02afc4-0c02b0dc -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

extern void **g_res_logo_models;
#define UV_MODEL(n) (g_res_logo_models[n])

void logo_tick_wave_background(GameObject *o)
{
    Vec3 v;

    switch (o->state) {
    case 0:
        o->state++;
        o->count_c = 0;
        o->count_b = 0;
        o->count_a = 0;
        o->timer = 0;
    }
    o->count_b += 1092;
    o->count_c = o->count_b;
    o->count_a = 0;
    mdl_vtx_iter_begin(UV_MODEL(3), ((void *)o->part[0]->model));
    while (mdl_vtx_iter_next() == 0) {
        mdl_vtx_get_pos(&v);
        v.x += math_sin_angle16(o->count_c) * 12.0f;
        v.y += math_sin_angle16(o->count_c) * 9.0f;
        v.z = math_sin_angle16(o->count_c) * 30.0f;
        mdl_vtx_set_pos(&v);
        if (o->count_a)
            o->count_c += 10922;
        o->count_a = 1 - o->count_a;
    }
}
