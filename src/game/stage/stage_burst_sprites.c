/* @unit 0c0acaf8-0c0acc54 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

extern int g_res_stage_c;

void fx_spawn_burst_sprites(signed char kind)
{
    GameObject *o;
    ObjPart *part;
    int i;

    if ((o = obj_create(5, 1, 10, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = 2;
        o->flags = 1;
        o->prio = 25;
        o->state = 0;
        o->sub = 0;
        o->timer = 0;
        o->count_a = kind;
        o->pos = k_fx_spawn_burst_sprites_pos_zero;
        o->rot = k_fx_spawn_burst_sprites_rot;
        o->update = fx_update_debris_10;
        for (i = 0; i < 10; i++) {
            part = o->part[i];
            obj_part_set_model(part, ((char *)&g_res_stage_c), i + 15);
            part->active = 1;
            part->flags = 0x401;
            part->pos = k_fx_spawn_burst_sprites_pos_b[i];
            if (kind) {
                part->pos.x *= -1.0f;
            }
            part->rot = k_fx_spawn_burst_sprites_rot;
            if (kind) {
                part->rot.y = 0x8000;
            }
            part->vel = k_fx_spawn_burst_sprites_pos_zero;
            part->color.a = 1.0f;
        }
        snd_play_stage_obj_se(g_stage_id, 2, 3);
    }
}
