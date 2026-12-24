/* @unit 0c0b0ca4-0c0b0e04 -extra=a=400 */
/* Gimmick 18: moving textures. */
#include "game/globals.h"

extern void mdl_vtx_iter_begin(void *dst, void *src);
extern int mdl_vtx_iter_next(void);
extern void mdl_vtx_get_uv(float *u, float *v);
extern void mdl_vtx_set_uv(float *u, float *v);

/* Gimmick 18: scrolls the textures of three parts */
void stage_gimmick_18_scroll_uv(GameObject *obj)
{
    float u;
    float v;

    mdl_vtx_iter_begin(((void *)obj->part[4]->model), ((void *)obj->part[0]->model));
    while (!mdl_vtx_iter_next()) {
        mdl_vtx_get_uv(&u, &v);
        v += (float)obj->timer / 10.0f;
        mdl_vtx_set_uv(&u, &v);
    }
    mdl_vtx_iter_begin(((void *)obj->part[6]->model), ((void *)obj->part[5]->model));
    while (!mdl_vtx_iter_next()) {
        mdl_vtx_get_uv(&u, &v);
        v += (float)obj->count_a / 240.0f;
        mdl_vtx_set_uv(&u, &v);
    }
    mdl_vtx_iter_begin(((void *)obj->part[8]->model), ((void *)obj->part[7]->model));
    while (!mdl_vtx_iter_next()) {
        mdl_vtx_get_uv(&u, &v);
        u -= (float)obj->count_b / 1200.0f;
        mdl_vtx_set_uv(&u, &v);
    }
}

/* Gimmick 18: three counters, one for each speed (10, 240 and 1200 frames for a round). */
void stage_gimmick_18_update(GameObject *obj)
{
    obj->timer++;
    if (obj->timer >= 10) {
        obj->timer = 0;
    }
    obj->count_a++;
    if (obj->count_a >= 240) {
        obj->count_a = 0;
    }
    obj->count_b++;
    if (obj->count_b >= 1200) {
        obj->count_b = 0;
    }
    stage_gimmick_18_scroll_uv(obj);
}
