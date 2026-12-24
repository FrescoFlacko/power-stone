/* @unit 0c0aed9c-0c0aeee8 -extra=a=400 */
/* Stage objects of type 11: conveyor belts. */
#include "game/globals.h"
#include "../include/ps1_constants.h"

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

/* Moves the texture with the timer, one round in 120 frames. */
void stage_type11_scroll_uv(GameObject *obj)
{
    float u, v;
    float off;

    off = (float)obj->timer / 120.0f;
    mdl_vtx_iter_begin((*(ModelSlot *)&obj->part[1]->model).mdl,
                       (*(ModelSlot *)&obj->part[0]->model).mdl);
    while (!mdl_vtx_iter_next()) {
        mdl_vtx_get_uv(&u, &v);
        v -= off;
        mdl_vtx_set_uv(&u, &v);
    }
}

/* Carries along the fighters and loose objects that stand on the belt, except during a throw. */
void stage_type11_update(GameObject *obj)
{
    int i;
    GameObject *other;

    for (i = 0; i < obj->ncontacts; i++) {
        other = obj->contacts[i];
        if ((((signed char)other->cls) == OBJ_CLASS_FIGHTER && pl_is_any_in_throw() == 0) ||
            (((signed char)other->cls) == OBJ_CLASS_STAGE && other->special_flag == PUSH_NORMAL)) {
            if (hit_get_object_contact_side(obj, other) == 3) {
                other->pos.x += k_stage_type11_pos[obj->variant].x;
                other->pos.z += k_stage_type11_pos[obj->variant].z;
            }
        }
    }
    if (++obj->timer >= 120) {
        obj->timer = 0;
    }
    stage_type11_scroll_uv(obj);
}
