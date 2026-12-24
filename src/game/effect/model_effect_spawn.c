/* @unit 0c047c6c-0c047df4 -extra=a=400 */

#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    float r, g, b, a;
} Vec4;

typedef struct {
    char pad00[8];
    Vec3 v08;
    char pad14[0x28 - 0x14];
    Vec3 v28;
    char pad34[0x3c - 0x34];
    int texture_id;
    char pad40[4];
    Vec4 c44;
    Vec4 c54;
    int mesh_size;
    char pad68[4];
    int nverts;
    char pad70[0x670 - 0x70];
    int end_flags;
    int end_size;
} ModelData;

typedef struct {
    unsigned char active;
    unsigned char f01;
    short flags;
    Vec3 pos;
    char pad10[0x50 - 0x10];
    float mat50[16];
    void *mtx_ptr;
    char pad94[0x9c - 0x94];
    ModelData *model;
    char pada0[4];
    char buf[0x680];
} ObjPartView;

typedef struct Obj Obj;
struct Obj {
    unsigned char active, visible, f2;
    signed char id;
    unsigned char f4, prio;
    short flags;
    signed char f8, f9, step;
    char pad0b[0x20 - 0x0b];
    Vec3 pos;
    char pad2c[0x5c - 0x2c];
    Vec4 col5c;
    float mat6c[16];
    char padac[0xee - 0xac];
    short count_a;
    char padf0[0x2e0 - 0xf0];
    ObjPartView *part;
};

extern void obj_part_set_model_only(ObjPartView *p, void *a2, int a3);

/* Spawns a weapon trail for player side between two edge points. mtx is the matrix it follows, table and
   model pick the source model, color is the colour, lifetime its time and grow_mode how it grows. The model is
   copied behind the part, aligned to eight bytes, so that fx_tick_model_effect can rebuild its 48
   vertices. */
Obj *fx_spawn_model_effect(signed char side, void *mtx, void *table, int model, Vec4 *color,
                           short lifetime, signed char grow_mode, Vec3 *pos, Vec3 *part_pos)
{
    Obj *obj;
    ObjPartView *part;

    if ((obj = (Obj *)obj_create(OBJ_CLASS_FX, 1, 1, 1)) != 0) {
        obj->active = 1;
        obj->id = side;
        obj->visible = 0;
        obj->flags = DRAW_TINT;
        obj->prio = 0;
        obj->col5c = *color;
        obj->count_a = lifetime;
        obj->step = grow_mode;
        obj->pos = *pos;
        obj->part->pos = *part_pos;
        part = obj->part;
        part->active = 1;
        part->flags = 0;
        obj_part_set_model_only(part, table, model);
        memcpy((void *)(((int)part->buf + 4) & -8), part->model, 0x678);
        part->model = (ModelData *)(((int)part->buf + 4) & -8);
        part->mtx_ptr = mtx;
        nlSelectMatrixStack(1);
        nlUnitMatrix();
        nlStoreMatrix(part->mat50);
        nlStoreMatrix(obj->mat6c);
        part->model->mesh_size = 0x608;
        part->model->nverts = 48;
        part->model->end_flags = 0;
        part->model->end_size = 48;
        part->model->v08 = k_fx_model_effect_zero;
        part->model->v28 = k_fx_model_effect_zero;
        part->model->texture_id = -1;
        part->model->c44 = obj->col5c;
        part->model->c54 = obj->col5c;
        return obj;
    }
    return 0;
}
