/* @unit 0c0332a0-0c033670 -extra=a=400 */

#define OWN_obj_part_set_model
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

extern void obj_part_set_model(ObjPart *, void *, char);


void fx_spawn_falcon_attack68_burst(GameObject *owner)
{
    GameObject *obj;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 3, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_falcon_attack68_burst;
        obj->pos = k_falcon_attack68_burst_pos;
        obj->scale = k_falcon_attack68_burst_scale;
        obj->rot = k_falcon_attack68_burst_rot;
        for (i = 0; i < 3; i++) {
            obj->part[i]->active = 1;
            obj_part_set_model(obj->part[i],
                               ((char *)g_spr_bank_player_fx) +
                                   (signed char)(owner->slot * SPR_BANK_SIZE),
                               i + 14);
            obj->part[i]->pos = owner->pos;
            obj->part[i]->scale = k_falcon_attack68_burst_pos;
            obj->part[i]->rot = k_falcon_attack68_burst_rot;
        }
        obj->attach_mtx = 0;
        obj->owner = owner;
    }
}

/* Grows and shrinks the core part of this effect */
void fx_tick_falcon_attack68_burst_core(GameObject *obj)
{
    ObjPart *part = obj->part[0];

    switch (obj->state) {
    case 0:
        obj->state++;
        part->vel.z = 0.125f;
        part->flags = DRAW_POS_ROT_SCALE;
        part->rot.y = obj->owner->rot.y;
    case 1:
        part->scale.x += part->vel.z;
        part->scale.y += part->vel.z;
        part->scale.z += part->vel.z;
        if (part->scale.z >= 1.0f) {
            obj->state++;
        }
        break;
    case 2:
        part->scale.z -= part->vel.z;
        if (part->scale.z <= 0.0f) {
            obj->state++;
            part->active = 0;
        }
        break;
    case 3:
        break;
    }
}

/* Grows and fades the shell part of this effect */
void fx_tick_falcon_attack68_burst_shell(GameObject *obj)
{
    ObjPart *part = obj->part[1];

    switch (obj->sub) {
    case 0:
        obj->sub++;
        part->vel.z = 0.125f;
        part->rot.y = obj->owner->rot.y;
        part->flags = DRAW_POS_ROT_SCALE | DRAW_TINT;
        (*(Vec3 *)&part->color.r) = k_falcon_attack68_burst_scale;
    case 1:
        part->scale.x += part->vel.z;
        part->scale.y += part->vel.z;
        part->scale.z += part->vel.z;
        if (part->scale.z >= 1.0f) {
            obj->sub++;
        }
        break;
    case 2:
        part->scale.x += part->vel.z;
        part->scale.y += part->vel.z;
        part->scale.z += part->vel.z;
        part->color.r -= 0.125f;
        part->color.g -= 0.125f;
        part->color.b -= 0.125f;
        if (part->color.r <= 0.0f) {
            obj->sub++;
            part->active = 0;
        }
        break;
    case 3:
        break;
    }
}

/* Grows and fades the ring part of this effect */
void fx_tick_falcon_attack68_burst_ring(GameObject *obj)
{
    ObjPart *part = obj->part[2];

    switch (obj->step) {
    case 0:
        obj->step++;
        part->vel.z = 0.125f;
        part->flags = DRAW_POS | DRAW_SCALE | DRAW_BILLBOARD | DRAW_TINT;
        part->rot = k_falcon_attack68_burst_rot;
        (*(Vec3 *)&part->color.r) = k_falcon_attack68_burst_scale;
    case 1:
        part->scale.x += part->vel.z;
        part->scale.y += part->vel.z;
        part->scale.z += part->vel.z;
        if (part->scale.z >= 1.0f) {
            obj->step++;
        }
        break;
    case 2:
        part->scale.x += part->vel.z;
        part->scale.y += part->vel.z;
        part->scale.z += part->vel.z;
        part->color.r -= 0.125f;
        part->color.g -= 0.125f;
        part->color.b -= 0.125f;
        if (part->color.r <= 0.0f) {
            obj->step++;
            part->active = 0;
        }
        break;
    case 3:
        break;
    }
}

void fx_tick_falcon_attack68_burst(GameObject *obj)
{
    int active = 0;

    if (obj->part[0]->active) {
        fx_tick_falcon_attack68_burst_core(obj);
        active++;
    }
    if (obj->part[1]->active) {
        fx_tick_falcon_attack68_burst_shell(obj);
        active++;
    }
    if (obj->part[2]->active) {
        fx_tick_falcon_attack68_burst_ring(obj);
        active++;
    }
    if (!active) {
        obj_destroy(obj);
    }
}
