/* @unit 0c0c7aa0-0c0c7c2c -extra=a=400 */

#include "game/globals.h"
#include "game/protos.h"


void fx_burst_create(GameObject *owner, unsigned char arg1)
{
    GameObject *o;
    int i;

    if ((o = obj_create(1, 1, 2, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->flags = 33;
        o->prio = 25;
        o->update = fx_burst_update;
        o->pos = owner->pos;
        o->rot = owner->rot;
        o->scale = k_fx_burst_scale;
        o->special_flag = 2;
        o->owner = owner;
        o->count_c = arg1;
        o->hit_a = 0;
        o->hit_b = 0;
        obj_set_record_char(o, 122);
        o->hit_on[0] = 1;
        o->hit_on[1] = 1;
        o->hit_on[2] = 1;
        for (i = 0; i < 2; i++) {
            obj_part_set_model(o->part[i],
                               ((char *)g_spr_bank_player_fx) + (signed char)(o->slot * 24), 33);
            o->part[i]->active = 1;
            o->part[i]->flags = 0x21f;
            o->part[i]->pos = k_fx_burst_pos;
            o->part[i]->rot = k_fx_burst_rot;
            o->part[i]->scale = k_fx_burst_scale;
            (*(Vec3 *)&o->part[i]->color.r) = k_fx_burst_scale;
            o->part[i]->color.r = o->part[i]->color.b = o->part[i]->color.g = 1.0f;
        }
    }
}
