/* @unit 0c02b884-0c02bb32 -extra=a=400 */
/* Title and logo overlays: scrolls texture coordinates and waves the overlay model */
#include "game/globals.h"

extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
typedef struct {
    char p0[0x16];
    signed char title_confirmed;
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

/* Waves the vertices of the title background model */
void title_wave_overlay_model(GameObject *obj)
{
    Vec3 vertex;

    g_menu_option_work.angle += 1092;
    obj->count_c = g_menu_option_work.angle;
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

/* Scrolls the texture coordinates of a model */
void fx_scroll_model_uv(GameObject *obj)
{
    float tex_u, tex_v;

    if ((obj->part[1]->color.r = obj->part[1]->color.r + 0.00199999986f) >= 1.0f)
        obj->part[1]->color.r -= 1.0f;
    mdl_vtx_iter_begin(UV_MODEL(24), ((void *)obj->part[1]->model));
    while (mdl_vtx_iter_next() == 0) {
        mdl_vtx_get_uv(&tex_u, &tex_v);
        tex_v -= obj->part[1]->color.r;
        mdl_vtx_set_uv(&tex_u, &tex_v);
    }
}

/* Cross-fades the two title background models */
void title_tick_overlay(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->count_c = 0;
        obj->count_b = 0;
        obj->count_a = 0;
        obj->timer = 0;
        if (g_menu_option_work.title_confirmed && obj->part[0]->color.a == 1.0f) {
            obj->state = 3;
            obj->part[0]->active = 0;
            obj->part[1]->active = 1;
            obj->part[1]->color.a = 1.0f;
            obj->part[1]->color.r = 0.0f;
            fx_scroll_model_uv(obj);
            break;
        }
        title_wave_overlay_model(obj);
        break;
    case 1:
        if (g_menu_option_work.title_confirmed && obj->part[0]->color.a == 1.0f) {
            obj->state++;
            obj->part[1]->active = 1;
            obj->part[1]->color.r = 0.0f;
        }
        title_wave_overlay_model(obj);
        break;
    case 2:
        title_wave_overlay_model(obj);
        fx_scroll_model_uv(obj);
        obj->part[0]->color.a -= 0.099999994f;
        obj->part[1]->color.a += 0.099999994f;
        if (obj->part[1]->color.a >= 1.0f) {
            obj->state++;
            obj->part[1]->color.a = 1.0f;
            obj->part[0]->active = 0;
        }
        break;
    default:
        fx_scroll_model_uv(obj);
        break;
    }
}
