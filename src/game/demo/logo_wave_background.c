/* @unit 0c02afc4-0c02b0dc -extra=a=400 */
/* Logo screen: the waving background */
#include "game/globals.h"
#include "game/protos.h"

extern void **g_res_logo_models;
#define UV_MODEL(n) (g_res_logo_models[n])

/* Waves the background model of the logo screen */
void logo_tick_wave_background(GameObject *obj)
{
    Vec3 vertex;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->count_c = 0;
        obj->count_b = 0;
        obj->count_a = 0;
        obj->timer = 0;
    }
    obj->count_b += 1092;
    obj->count_c = obj->count_b;
    obj->count_a = 0;
    mdl_vtx_iter_begin(UV_MODEL(3), ((void *)obj->part[0]->model));
    while (mdl_vtx_iter_next() == 0) {
        mdl_vtx_get_pos(&vertex);
        vertex.x += math_sin_angle16(obj->count_c) * 12.0f;
        vertex.y += math_sin_angle16(obj->count_c) * 9.0f;
        vertex.z = math_sin_angle16(obj->count_c) * 30.0f;
        mdl_vtx_set_pos(&vertex);
        if (obj->count_a)
            obj->count_c += 10922;
        obj->count_a = 1 - obj->count_a;
    }
}
