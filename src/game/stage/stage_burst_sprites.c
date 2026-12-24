/* @unit 0c0acaf8-0c0acc54 -extra=a=400 */
/* Pieces of a breaking wall: creation. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern int g_res_stage_c;

/* Spawns the ten pieces for wall `kind` (gimmick 27). */
void fx_spawn_burst_sprites(signed char kind)
{
    GameObject *obj;
    ObjPart *part;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 10, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = SLOT_NONE;
        obj->flags = DRAW_POS;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->timer = 0;
        obj->count_a = kind;
        obj->pos = k_fx_spawn_burst_sprites_pos_zero;
        obj->rot = k_fx_spawn_burst_sprites_rot;
        obj->update = fx_update_debris_10;
        for (i = 0; i < 10; i++) {
            part = obj->part[i];
            obj_part_set_model(part, ((char *)&g_res_stage_c), i + 15);
            part->active = 1;
            part->flags = DRAW_POS | DRAW_ALPHA;
            part->pos = k_fx_spawn_burst_sprites_pos_b[i];
            if (kind) {
                part->pos.x *= -1.0f;
            }
            part->rot = k_fx_spawn_burst_sprites_rot;
            if (kind) {
                part->rot.y = ANGLE_180;
            }
            part->vel = k_fx_spawn_burst_sprites_pos_zero;
            part->color.a = 1.0f;
        }
        snd_play_stage_obj_se(g_stage_id, 2, 3);
    }
}
