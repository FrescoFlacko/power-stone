/* @unit 0c049b7c-0c049d14 -extra=a=400 */

#include "game/globals.h"
#include "game/protos.h"


void fx_spawn_hud_enable_mover(void)
{
    GameObject *o;
    int i;

    if ((o = obj_create(6, 1, 4, 0)) != 0) {
        o->active = 1;
        o->visible = 0;
        o->slot = 2;
        o->flags = 9;
        o->prio = 32;
        o->update = fx_tick_hud_enable_mover;
        o->attach_mtx = 0;
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->owner = 0;
        o->vel.x = 0.0f;
        o->vel.y = -190.0f;
        if (g_tv_mode != 0) {
            o->vel.y += 16.0f;
        }
        o->pos.z = -20.0f;
        o->pos.x = -(o->pos.z * o->vel.x * 1.0f) / 640.0f;
        o->pos.y = -(o->pos.z * o->vel.y * 1.0f) / 640.0f;
        for (i = 0; i < 4; i++) {
            ObjPart *part;
            obj_part_set_model(o->part[i], g_res_kyoutsuu, -116);
            (part = o->part[i])->active = 1;
            part->flags = 0x31f;
            part->pos.z = 0.0f;
            part->vel.x = k_hud_enable_mover_spawn_vel[i][0] * 0.75f;
            part->vel.y = k_hud_enable_mover_spawn_vel[i][1] * 0.75f;
            part->pos.x = -(o->pos.z * part->vel.x * 1.0f) / 640.0f;
            part->pos.y = -(o->pos.z * part->vel.y * 1.0f) / 640.0f;
            part->scale.x = -(o->pos.z * 0.75f) / 640.0f;
            part->scale.y = -(o->pos.z * 0.75f) / 640.0f;
        }
    }
}
