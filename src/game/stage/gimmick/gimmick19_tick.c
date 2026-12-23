/* @unit 0c0b1028-0c0b110c */
#include "game/globals.h"

typedef struct {
    signed char f0[4];
    short frames; /* 0x04 */
    short f6;
} UvAnim;
extern UvAnim k_stage_gimmick_19_defs[];
extern void mdl_vtx_iter_begin(void *mdl, void *work);
extern int mdl_vtx_iter_next(void);
extern void mdl_vtx_get_uv(float *u, float *v);
extern void mdl_vtx_set_uv(float *u, float *v);

void stage_gimmick_19_scroll_uv(GameObject *o)
{
    ObjPart **parts;
    float u, v;

    mdl_vtx_iter_begin(((void *)parts[1]->model), ((void *)(parts = o->part)[0]->model));
    while (mdl_vtx_iter_next() == 0) {
        mdl_vtx_get_uv(&u, &v);
        if (o->kind == 0)
            v -= (float)o->timer / (float)k_stage_gimmick_19_defs[o->kind].frames;
        else
            v += (float)o->timer / (float)k_stage_gimmick_19_defs[o->kind].frames;
        mdl_vtx_set_uv(&u, &v);
    }
}

void stage_gimmick_19_update(GameObject *o)
{
    o->timer++;
    if (o->timer >= k_stage_gimmick_19_defs[o->kind].frames)
        o->timer = 0;
    stage_gimmick_19_scroll_uv(o);
}
