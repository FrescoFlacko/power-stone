/* @unit 0c0332a0-0c033670 -extra=a=400 */

#define OWN_obj_part_set_model
#include "game/globals.h"
#include "game/protos.h"

extern void obj_part_set_model(ObjPart *, void *, char);


void fx_spawn_falcon_attack68_burst(GameObject *owner)
{
    GameObject *o;
    int i;

    if ((o = obj_create(5, 1, 3, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        o->update = fx_tick_falcon_attack68_burst;
        o->pos = k_falcon_attack68_burst_pos;
        o->scale = k_falcon_attack68_burst_scale;
        o->rot = k_falcon_attack68_burst_rot;
        for (i = 0; i < 3; i++) {
            o->part[i]->active = 1;
            obj_part_set_model(o->part[i],
                               ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * 24),
                               i + 14);
            o->part[i]->pos = owner->pos;
            o->part[i]->scale = k_falcon_attack68_burst_pos;
            o->part[i]->rot = k_falcon_attack68_burst_rot;
        }
        o->attach_mtx = 0;
        o->owner = owner;
    }
}

void fx_tick_falcon_attack68_burst_core(GameObject *o)
{
    ObjPart *part = o->part[0];

    switch (o->state) {
    case 0:
        o->state++;
        part->vel.z = 0.125f;
        part->flags = 31;
        part->rot.y = o->owner->rot.y;
    case 1:
        part->scale.x += part->vel.z;
        part->scale.y += part->vel.z;
        part->scale.z += part->vel.z;
        if (part->scale.z >= 1.0f) {
            o->state++;
        }
        break;
    case 2:
        part->scale.z -= part->vel.z;
        if (part->scale.z <= 0.0f) {
            o->state++;
            part->active = 0;
        }
        break;
    case 3:
        break;
    }
}

void fx_tick_falcon_attack68_burst_shell(GameObject *o)
{
    ObjPart *part = o->part[1];

    switch (o->sub) {
    case 0:
        o->sub++;
        part->vel.z = 0.125f;
        part->rot.y = o->owner->rot.y;
        part->flags = 0x21f;
        (*(Vec3 *)&part->color.r) = k_falcon_attack68_burst_scale;
    case 1:
        part->scale.x += part->vel.z;
        part->scale.y += part->vel.z;
        part->scale.z += part->vel.z;
        if (part->scale.z >= 1.0f) {
            o->sub++;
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
            o->sub++;
            part->active = 0;
        }
        break;
    case 3:
        break;
    }
}

void fx_tick_falcon_attack68_burst_ring(GameObject *o)
{
    ObjPart *part = o->part[2];

    switch (o->step) {
    case 0:
        o->step++;
        part->vel.z = 0.125f;
        part->flags = 0x231;
        part->rot = k_falcon_attack68_burst_rot;
        (*(Vec3 *)&part->color.r) = k_falcon_attack68_burst_scale;
    case 1:
        part->scale.x += part->vel.z;
        part->scale.y += part->vel.z;
        part->scale.z += part->vel.z;
        if (part->scale.z >= 1.0f) {
            o->step++;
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
            o->step++;
            part->active = 0;
        }
        break;
    case 3:
        break;
    }
}

void fx_tick_falcon_attack68_burst(GameObject *o)
{
    int active = 0;

    if (o->part[0]->active) {
        fx_tick_falcon_attack68_burst_core(o);
        active++;
    }
    if (o->part[1]->active) {
        fx_tick_falcon_attack68_burst_shell(o);
        active++;
    }
    if (o->part[2]->active) {
        fx_tick_falcon_attack68_burst_ring(o);
        active++;
    }
    if (!active) {
        obj_destroy(o);
    }
}
