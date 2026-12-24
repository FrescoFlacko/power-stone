/* @unit 0c0c82b8-0c0c8460 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*SPR_BANK_SIZE))
typedef struct {
    float x, y;
    signed char s, sub, on, pad;
} PartWork;

/* Spawns Valgas's thrown object: three hidden billboards, one hidden flash and two sprites that
   are already running their own animation. */
void fx_thrown_object_create(GameObject *owner, unsigned char kind)
{
    GameObject *obj;
    ObjPart *part;
    PartWork *work;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 6, 0)) == 0) {
        return;
    }
    obj->active = 1;
    obj->slot = owner->slot;
    obj->visible = 1;
    obj->flags = DRAW_POS_ROT;
    obj->prio = LIGHTS_DEFAULT;
    obj->update = fx_thrown_object_update;
    obj->pos = owner->pos;
    obj->rot = owner->rot;
    obj->owner = owner;
    obj->special_flag = 2;
    obj->count_a = kind;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.5f;
    for (i = 0; i < 3; i++) {
        part = obj->part[i];
        obj_part_set_model(part, SPR(owner->slot), 28);
        part->active = 0;
        part->flags = DRAW_POS | DRAW_ROT_Z | DRAW_BILLBOARD;
    }
    part = obj->part[3];
    obj_part_set_model(part, SPR(owner->slot), 12);
    part->active = 0;
    part->flags = DRAW_POS_ROT_SCALE | DRAW_BILLBOARD | DRAW_TINT;
    *(Vec3 *)&part->color.r = k_fx_thrown_object_color;
    for (i = 4; i < 6; i++) {
        part = obj->part[i];
        obj_part_set_model(part, SPR(owner->slot), 32);
        part->active = 1;
        part->flags = DRAW_POS | DRAW_ROT_Z | DRAW_SCALE | DRAW_BILLBOARD | DRAW_TINT;
        part->scale = k_fx_thrown_object_scale;
        work = (PartWork *)&part->rvel;
        memset(work, 0, 12);
        work->on = 1;
        work->s = 0;
        work->x = 0.0f;
        work->y = 0.79999995f;
    }
}
