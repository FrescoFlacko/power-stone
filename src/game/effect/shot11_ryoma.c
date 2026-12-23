/* @unit 0c0b8968-0c0b8b00 -macsave=1 -extra=a=400 */

#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))

void fx_spawn_11(register GameObject *owner)
{
    register GameObject *o;
    int i;

    if ((o = obj_create(1, 1, 2, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->kind = owner->kind;
        o->visible = 1;
        o->owner = owner->owner;
        o->flags = 31;
        o->prio = 25;
        o->update = fx_update_11;
        o->rot.x = 0;
        o->rot.y = owner->rot.y;
        o->rot.z = 0;
        thunk_math_mat_get_translate(&PLAYER(owner->slot)->body[PLAYER(owner->slot)->power_form][8],
                                     &o->pos);
        o->vel.x += math_cos_angle16(0x14000 - o->rot.y) * 8.0f;
        o->vel.z += math_sin_angle16(0x14000 - o->rot.y) * 8.0f;
        o->vel.y = 0.0f;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->hit_a = 0;
        o->hit_b = 0;
        obj_set_record_char(o, 117);
        for (i = 0; i < o->nparts; i++) {
            o->part[i]->active = 1;
            o->part[i]->flags = k_ryoma_shot11_part_flags[i];
            obj_part_set_model(o->part[i],
                               ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * 24),
                               i + 3);
        }
    }
}
