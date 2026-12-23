/* @unit 0c0be448-0c0be5a4 -macsave=1 -extra=a=400 */
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern void fx_update_state11_aura(GameObject *o);

void fx_spawn_state11_aura(GameObject *owner)
{
    GameObject *o;

    if ((o = obj_create(1, 1, 1, 0)) == 0) {
        return;
    }
    o->active = 1;
    o->slot = owner->slot;
    o->visible = 1;
    o->flags = 31;
    o->prio = 25;
    o->update = fx_update_state11_aura;
    o->pos = owner->pos;
    o->rot = owner->rot;
    o->vel.x = o->vel.y = o->vel.z = 0.0f;
    o->scale.x = o->scale.y = o->scale.z = 1.0f;
    o->part[0]->active = 1;
    o->part[0]->flags = 1055;
    obj_part_set_model(o->part[0], ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * 24),
                       3);
    thunk_math_mat_get_translate(&PLAYER(owner->slot)->body[PLAYER(owner->slot)->power_form][12],
                                 &o->pos);
    o->part[0]->scale.x = o->part[0]->scale.y = o->part[0]->scale.z = 1.0f;
    o->part[0]->mtx_ptr =
        (void *)((int)&((Fighter *)owner)->body[((Fighter *)owner)->power_form][12]);
    o->part[0]->pos.x += 0.0f;
    o->part[0]->color.a = 0.0f;
    o->owner = owner;
    o->state = 0;
    o->count_a = 0;
}
