/* @unit 0c039090-0c03921c -macsave=1 -extra=a=400 */

#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))

void fx_spawn_ayame_chain(GameObject *owner)
{
    GameObject *o;
    int i;

    if ((o = obj_create(5, 1, 10, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = owner->slot;
        o->flags = 15;
        o->prio = 25;
        o->state = 0;
        o->sub = 0;
        o->step = 0;
        o->step2 = 0;
        o->timer = 0;
        o->count_a = 0;
        o->owner = owner;
        o->pos = k_ayame_chain_spawn_pos;
        o->rot = k_ayame_chain_spawn_rot;
        o->scale = k_ayame_chain_spawn_scale_one;
        o->vel = k_ayame_chain_spawn_pos;
        o->attach_mtx = 0;
        o->update = fx_tick_ayame_chain;
        for (i = 0; i < 10; i++) {
            ObjPart *part = o->part[i];
            obj_part_set_model(part,
                               ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * 24), 6);
            part->active = 1;
            part->flags = 0x231;
            part->scale.x = k_ayame_chain_spawn_scale_b[i];
            part->scale.y = k_ayame_chain_spawn_scale_b[i];
            part->color.r = 1.0f;
            part->color.g = 1.0f;
            part->color.b = 1.0f;
        }
        thunk_math_mat_get_translate(&PLAYER(o->slot)->body[PLAYER(o->slot)->power_form][0],
                                     &o->part[0]->pos);
        for (i = 1; i < 10; i++) {
            o->part[i]->pos = o->part[0]->pos;
        }
    }
}
