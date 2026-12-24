/* @unit 0c0b1028-0c0b110c */
/* Gimmick 19: a moving texture. */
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

/* Gimmick 19: scrolls its texture by kind */
void stage_gimmick_19_scroll_uv(GameObject *obj)
{
    ObjPart **parts;
    float u, v;

    mdl_vtx_iter_begin(((void *)parts[1]->model), ((void *)(parts = obj->part)[0]->model));
    while (mdl_vtx_iter_next() == 0) {
        mdl_vtx_get_uv(&u, &v);
        if (obj->kind == 0)
            v -= (float)obj->timer / (float)k_stage_gimmick_19_defs[obj->kind].frames;
        else
            v += (float)obj->timer / (float)k_stage_gimmick_19_defs[obj->kind].frames;
        mdl_vtx_set_uv(&u, &v);
    }
}

/* Gimmick 19: counts the frames of one round and moves the texture. */
void stage_gimmick_19_update(GameObject *obj)
{
    obj->timer++;
    if (obj->timer >= k_stage_gimmick_19_defs[obj->kind].frames)
        obj->timer = 0;
    stage_gimmick_19_scroll_uv(obj);
}
