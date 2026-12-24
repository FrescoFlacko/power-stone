/* @unit 0c049b7c-0c049d14 -extra=a=400 */

#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"


/* Spawns the four-quadrant position marker at the bottom of the screen, hidden at first. Offsets
   are given in screen pixels and converted to units at depth -20. */
void fx_spawn_hud_enable_mover(void)
{
    GameObject *obj;
    int i;

    if ((obj = obj_create(OBJ_CLASS_DELAYED, 1, 4, 0)) != 0) {
        obj->active = 1;
        obj->visible = 0;
        obj->slot = 2;
        obj->flags = DRAW_POS | DRAW_ROT_Z;
        obj->prio = LIGHT_STEADY;
        obj->update = fx_tick_hud_enable_mover;
        obj->attach_mtx = 0;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->owner = 0;
        obj->vel.x = 0.0f;
        obj->vel.y = -190.0f;
        if (g_tv_mode != 0) {
            obj->vel.y += 16.0f;
        }
        obj->pos.z = -20.0f;
        obj->pos.x = -(obj->pos.z * obj->vel.x * 1.0f) / SCREEN_W;
        obj->pos.y = -(obj->pos.z * obj->vel.y * 1.0f) / SCREEN_W;
        for (i = 0; i < 4; i++) {
            ObjPart *part;
            obj_part_set_model(obj->part[i], g_res_kyoutsuu, -116);
            (part = obj->part[i])->active = 1;
            part->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW | DRAW_TINT;
            part->pos.z = 0.0f;
            part->vel.x = k_hud_enable_mover_spawn_vel[i][0] * 0.75f;
            part->vel.y = k_hud_enable_mover_spawn_vel[i][1] * 0.75f;
            part->pos.x = -(obj->pos.z * part->vel.x * 1.0f) / SCREEN_W;
            part->pos.y = -(obj->pos.z * part->vel.y * 1.0f) / SCREEN_W;
            part->scale.x = -(obj->pos.z * 0.75f) / SCREEN_W;
            part->scale.y = -(obj->pos.z * 0.75f) / SCREEN_W;
        }
    }
}
