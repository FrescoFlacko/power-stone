/* @unit 0c03dca8-0c03de24 -extra=a=400 */

#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

typedef struct Obj Obj;
struct Obj {
    unsigned char active, visible, f2;
    signed char id;
    signed char kind;
    unsigned char prio;
    short flags;
    signed char phase, f9, fa, fb;
    char p0c[0x10 - 0x0C];
    void (*update)(Obj *);
    char p14[0x1C - 0x14];
    Obj *owner;
    Vec3 pos;
    Rot3 rot;
    Vec3 vel;
    Vec3 acc;
    Vec3 scale;
    char p5c[0x6C - 0x5C];
    char mtx[0xEC - 0x6C];
    short timer, fee;
    char pf0[0x118 - 0xF0];
    void *attach_mtx;
    char p11c[0x2E0 - 0x11C];
    ObjPart *part[1];
    char p2e4[0x71BA - 0x2E4];
    signed char state_id;
};

#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*SPR_BANK_SIZE))
void fx_tick_valgas_muzzle_flash(Obj *o);

/* Attaches a flat transparent flash to Valgas's matrix, up and in front of him. */
void fx_spawn_valgas_muzzle_flash(Obj *owner)
{
    Obj *obj;
    ObjPart *part;

    if ((obj = (Obj *)obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->id = owner->id;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_valgas_muzzle_flash;
        obj->pos = k_valgas_muzzle_flash_pos;
        obj->scale.x = obj->scale.y = obj->scale.z = 0.5f;
        obj->rot = k_valgas_muzzle_flash_rot;
        obj->attach_mtx = owner->mtx;
        obj->owner = owner;
        part = obj->part[0];
        part->active = 1;
        obj_part_set_model(part, SPR(owner->id), 3);
        part->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        part->scale.x = part->scale.y = 0.75f;
        part->scale.z = 0.0f;
        part->pos.z = 200.0f;
        part->pos.y = 230.0f;
        part->rot.x = -5461;
        part->color.a = 1.0f;
    }
}

/* Stretches the flash forwards every frame and fades it out after four. It ends with the special
   move. */
void fx_tick_valgas_muzzle_flash(Obj *obj)
{
    ObjPart *part;

    part = obj->part[0];
    part->scale.z += 0.5f;
    if (obj->owner->state_id != PL_STATE_SPECIAL) {
        obj->phase = 3;
    }
    switch (obj->phase) {
    case 0:
        obj->phase++;
        obj->timer = 4;
    case 1:
        if (--obj->timer == 0) {
            obj->phase++;
        }
        break;
    case 2:
        if ((part->color.a -= 0.125f) <= 0.0f) {
            obj->phase++;
        }
        break;
    case 3:
        obj_destroy((GameObject *)obj);
        break;
    }
}
