/* @unit 0c0b0ca4-0c0b0e04 -extra=a=400 */
#include "game/globals.h"

extern void mdl_vtx_iter_begin(void *dst, void *src);
extern int mdl_vtx_iter_next(void);
extern void mdl_vtx_get_uv(float *u, float *v);
extern void mdl_vtx_set_uv(float *u, float *v);

void stage_gimmick_18_scroll_uv(GameObject *o)
{
    float u;
    float v;

    mdl_vtx_iter_begin(((void *)o->part[4]->model), ((void *)o->part[0]->model));
    while (!mdl_vtx_iter_next()) {
        mdl_vtx_get_uv(&u, &v);
        v += (float)o->timer / 10.0f;
        mdl_vtx_set_uv(&u, &v);
    }
    mdl_vtx_iter_begin(((void *)o->part[6]->model), ((void *)o->part[5]->model));
    while (!mdl_vtx_iter_next()) {
        mdl_vtx_get_uv(&u, &v);
        v += (float)o->count_a / 240.0f;
        mdl_vtx_set_uv(&u, &v);
    }
    mdl_vtx_iter_begin(((void *)o->part[8]->model), ((void *)o->part[7]->model));
    while (!mdl_vtx_iter_next()) {
        mdl_vtx_get_uv(&u, &v);
        u -= (float)o->count_b / 1200.0f;
        mdl_vtx_set_uv(&u, &v);
    }
}

void stage_gimmick_18_update(GameObject *o)
{
    o->timer++;
    if (o->timer >= 10) {
        o->timer = 0;
    }
    o->count_a++;
    if (o->count_a >= 240) {
        o->count_a = 0;
    }
    o->count_b++;
    if (o->count_b >= 1200) {
        o->count_b = 0;
    }
    stage_gimmick_18_scroll_uv(o);
}
