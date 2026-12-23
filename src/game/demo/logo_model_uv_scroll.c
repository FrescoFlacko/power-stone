/* @unit 0c02b884-0c02bb32 -extra=a=400 */
#include "game/globals.h"

extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
typedef struct {
    char p0[0x16];
    signed char f16;
    char p17;
    short angle;
} OptWork;
extern OptWork g_menu_option_work;
extern int g_res_logo_models;
#define UV_MODEL(n) (((void **)g_res_logo_models)[n])

extern void mdl_vtx_iter_begin(void *mdl, void *work);
extern int mdl_vtx_iter_next(void);
extern void mdl_vtx_get_pos(Vec3 *v);
extern void mdl_vtx_set_pos(Vec3 *v);
extern void mdl_vtx_get_uv(float *u, float *v);
extern void mdl_vtx_set_uv(float *u, float *v);
extern float math_sin_angle16(int a);

void title_wave_overlay_model(GameObject *o)
{
    Vec3 v;

    g_menu_option_work.angle += 1092;
    o->count_c = g_menu_option_work.angle;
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

void fx_scroll_model_uv(GameObject *o)
{
    float u, v;

    if ((o->part[1]->color.r = o->part[1]->color.r + 0.00199999986f) >= 1.0f)
        o->part[1]->color.r -= 1.0f;
    mdl_vtx_iter_begin(UV_MODEL(24), ((void *)o->part[1]->model));
    while (mdl_vtx_iter_next() == 0) {
        mdl_vtx_get_uv(&u, &v);
        v -= o->part[1]->color.r;
        mdl_vtx_set_uv(&u, &v);
    }
}

void title_tick_overlay(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->count_c = 0;
        o->count_b = 0;
        o->count_a = 0;
        o->timer = 0;
        if (g_menu_option_work.f16 && o->part[0]->color.a == 1.0f) {
            o->state = 3;
            o->part[0]->active = 0;
            o->part[1]->active = 1;
            o->part[1]->color.a = 1.0f;
            o->part[1]->color.r = 0.0f;
            fx_scroll_model_uv(o);
            break;
        }
        title_wave_overlay_model(o);
        break;
    case 1:
        if (g_menu_option_work.f16 && o->part[0]->color.a == 1.0f) {
            o->state++;
            o->part[1]->active = 1;
            o->part[1]->color.r = 0.0f;
        }
        title_wave_overlay_model(o);
        break;
    case 2:
        title_wave_overlay_model(o);
        fx_scroll_model_uv(o);
        o->part[0]->color.a -= 0.099999994f;
        o->part[1]->color.a += 0.099999994f;
        if (o->part[1]->color.a >= 1.0f) {
            o->state++;
            o->part[1]->color.a = 1.0f;
            o->part[0]->active = 0;
        }
        break;
    default:
        fx_scroll_model_uv(o);
        break;
    }
}
