/* @unit 0c033ba8-0c033cd0 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

typedef struct Obj Obj;
struct Obj {
    unsigned char active; /* 0x000 */
    signed char visible; /* 0x001 */
    unsigned char cls;
    signed char id; /* 0x003 */
    signed char kind; /* 0x004 */
    unsigned char prio; /* 0x005 */
    short flags; /* 0x006 */
    signed char state; /* 0x008 */
    signed char sub; /* 0x009 */
    signed char step; /* 0x00A */
    signed char fb; /* 0x00B */
    signed char fc;
    signed char fd;
    signed char fe; /* 0x00E */
    signed char ff; /* 0x00F */
    void (*update)(Obj *); /* 0x010 */
    char p14[4];
    Obj *next; /* 0x018 */
    Obj *owner; /* 0x01C */
    Vec3 pos; /* 0x020 */
    Rot3 rot; /* 0x02C */
    Vec3 vel; /* 0x038 */
    Vec3 acc; /* 0x044 */
    Vec3 scale; /* 0x050 */
    float alpha; /* 0x05C */
    Vec3 tint; /* 0x060 */
    char p6c[0xEC - 0x6C];
    short timer; /* 0x0EC */
    short count_a;
    short count_b;
    short count_c;
    char pf4[0x101 - 0xF4];
    signed char f101, f102, f103, f104, f105, f106, f107, f108, f109, f10a;
    char p10b[0x118 - 0x10B];
    void *f118; /* 0x118 */
    char p11c[0x270 - 0x11C];
    float f270, f274, f278; /* 0x270 */
    char p27c[0x2A8 - 0x27C];
    signed char f2a8; /* 0x2A8 */
    char p2a9[0x2D4 - 0x2A9];
    float ground; /* 0x2D4 */
    signed char f2d8; /* 0x2D8 */
    signed char f2d9, f2da, f2db;
    signed char nparts; /* 0x2DC */
    char p2dd[0x2E0 - 0x2DD];
    ObjPart *part[10]; /* 0x2E0 */
    signed char f308[20]; /* 0x308 */
};
#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*SPR_BANK_SIZE))
extern void fx_tick_ryoma_blade_trail(Obj *o);

/* Spawns the power gathering at Ryoma's blade: one core and nine hidden streaks. delay is how many
   frames the core stays at the joint and duration how many it takes to reach the blade. */
void fx_spawn_ryoma_blade_trail(Obj *owner, int delay, int duration)
{
    Obj *obj;
    ObjPart *part;
    int i;

    if ((obj = (Obj *)obj_create(OBJ_CLASS_FX, 1, 10, 0)) != 0) {
        obj->active = 1;
        obj->id = owner->id;
        obj->visible = 0;
        obj->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_ryoma_blade_trail;
        obj->pos = owner->pos;
        obj->scale.x = obj->scale.y = obj->scale.z = 0.0f;
        obj->alpha = 1.0f;
        obj->count_a = delay;
        obj->count_b = obj->count_c = duration;
        obj->step = 0;
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE;
        obj_part_set_model(obj->part[0], SPR(obj->id), 7);
        for (i = 1; i < obj->nparts; i++) {
            part = obj->part[i];
            part->active = 0;
            part->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
            obj_part_set_model(part, SPR(obj->id), 8);
            part->scale.y = 0.0f;
            part->color.a = 1.0f;
        }
    }
}
