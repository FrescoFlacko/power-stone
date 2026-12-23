/* @unit 0c0b04d4-0c0b0600 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

#define SPR(n) (g_spr_bank_player_fx + (signed char)((n)*24))

void stage_gimmick_spawn_hazard_sprite(GameObject *src)
{
    GameObject *o;
    ObjPart *p;
    float s;

    if ((o = obj_create(2, 1, 2, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = 2;
        o->flags = 1;
        o->prio = 25;
        o->sub = o->state = 0;
        o->timer = 0;
        o->count_a = 0;
        o->update = stage_gimmick_update_hazard_sprite;
        o->kind = 13;
        o->f30e = src->f30e;
        o->hit_a = 21;
        o->hit_b = 2;
        o->hit_on[1] = 1;
        obj_set_record(o, 55);
        o->pos = src->pos;
        o->scale = k_gimmick_spawn_hazard_sprite_scale;
        p = o->part[0];
        obj_part_set_model(p, g_res_stage_b, g_gimmick_frame_tbl[o->f30e][0]);
        p->active = 1;
        p->flags = 49;
        switch (o->f30e) {
        case 0:
        case 2:
            s = 4.0f;
            goto set;
        case 1:
            s = 2.0f;
        set:
            p->scale.x = s;
            p->scale.y = s;
            break;
        }
        p = o->part[1];
        obj_part_set_model(p, g_res_stage_b, k_stage_hazard_sprite_models[o->f30e]);
        p->active = 1;
        p->flags = 17;
    }
}
