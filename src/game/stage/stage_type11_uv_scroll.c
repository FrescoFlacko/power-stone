/* @unit 0c0aed9c-0c0aeee8 -extra=a=400 */
#include "game/globals.h"

typedef struct {
    float x, z;
} Vec2View;
typedef struct {
    void *mdl;
} ModelSlot;
extern void mdl_vtx_iter_begin(void *, void *);
extern int mdl_vtx_iter_next(void);
extern void mdl_vtx_get_uv(float *, float *);
extern void mdl_vtx_set_uv(float *, float *);
extern signed char hit_get_object_contact_side(GameObject *, GameObject *);
extern signed char pl_is_any_in_throw(void);
extern Vec2View k_stage_type11_pos[];

void stage_type11_scroll_uv(GameObject *o)
{
    float u, v;
    float off;

    off = (float)o->timer / 120.0f;
    mdl_vtx_iter_begin((*(ModelSlot *)&o->part[1]->model).mdl,
                       (*(ModelSlot *)&o->part[0]->model).mdl);
    while (!mdl_vtx_iter_next()) {
        mdl_vtx_get_uv(&u, &v);
        v -= off;
        mdl_vtx_set_uv(&u, &v);
    }
}

void stage_type11_update(GameObject *o)
{
    int i;
    GameObject *t;

    for (i = 0; i < o->ncontacts; i++) {
        t = o->contacts[i];
        if ((((signed char)t->cls) == 0 && pl_is_any_in_throw() == 0) ||
            (((signed char)t->cls) == 2 && t->special_flag == 0)) {
            if (hit_get_object_contact_side(o, t) == 3) {
                t->pos.x += k_stage_type11_pos[o->f30e].x;
                t->pos.z += k_stage_type11_pos[o->f30e].z;
            }
        }
    }
    if (++o->timer >= 120) {
        o->timer = 0;
    }
    stage_type11_scroll_uv(o);
}
