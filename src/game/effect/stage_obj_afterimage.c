/* @unit 0c04a8ec-0c04aa24 -extra=a=400 */
#define OWN_obj_part_set_model
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

typedef struct Obj Obj;
struct Obj {
    unsigned char active, visible, f2, slot, f4, prio;
    short flags;
    char state;
    unsigned char sub, step, step2;
    char pad0c[4];
    void (*update)(Obj *);
    char pad14[0x20 - 0x14];
    Vec3 pos;
    Rot3 rot;
    char pad38[0x50 - 0x38];
    Vec3 scale;
    float alpha;
    float tint_r, tint_g, tint_b;
    char pad6c[0xec - 0x6c];
    short timer;
    char padee[0x118 - 0xee];
    int attach_mtx;
    char pad11c[0x2e0 - 0x11c];
    ObjPart *part;
};
extern void obj_part_set_model(ObjPart *, void *, char);

void fx_tick_stage_model_fade(Obj *o);

/* Spawns a fading copy of a stage object model */
void fx_spawn_stage_model_fade(Obj *source, int arg)
{
    Obj *obj;
    ObjPart *part;

    if ((obj = (Obj *)obj_create(OBJ_CLASS_FX, 0, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = 2;
        obj->flags = DRAW_POS_ROT | DRAW_ALPHA;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->step = 0;
        obj->step2 = 0;
        obj->update = fx_tick_stage_model_fade;
        obj->pos = source->pos;
        obj->rot = source->rot;
        obj->scale = source->scale;
        obj->alpha = 0.5f;
        obj->tint_r = 1.0f;
        obj->tint_g = 1.0f;
        obj->tint_b = 1.0f;
        obj->attach_mtx = source->attach_mtx;
        part = obj->part;
        obj_part_set_model(part, g_res_kyoutsuu, 0);
        part->model = arg;
        part->active = 1;
        part->flags = DRAW_POS_ROT;
    }
}

/* First step of the stage model fade */
void fx_stage_model_fade_phase0(Obj *obj)
{
    obj->state++;
    obj->timer = 0;
}

/* Fades the stage model copy over five frames */
void fx_stage_model_fade_phase1(Obj *obj)
{
    if (++obj->timer == 5) {
        obj->state++;
    }
    obj->alpha -= 0.099999994f;
}

/* Destroys the stage model copy */
void fx_stage_model_fade_phase2(Obj *obj)
{
    obj_destroy((GameObject *)obj);
}

/* Runs the stage model fade by phase */
void fx_tick_stage_model_fade(Obj *obj)
{
    switch (obj->state) {
    case 0:
        fx_stage_model_fade_phase0(obj);
        break;
    case 1:
        fx_stage_model_fade_phase1(obj);
        break;
    case 2:
        fx_stage_model_fade_phase2(obj);
        break;
    }
}
