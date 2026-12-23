/* @unit 0c0c74bc-0c0c7668 -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "game/protos.h"

extern char g_spr_bank_player_fx[];
#define SPR(n) (g_spr_bank_player_fx + (signed char)((n)*24))
extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))

void fx_homing_shell_create(GameObject *owner, unsigned char kind)
{
    GameObject *o;

    if ((o = obj_create(1, 1, 2, 0)) == 0) {
        return;
    }
    o->active = 1;
    o->slot = owner->slot;
    o->visible = 1;
    o->flags = 31;
    o->prio = 25;
    o->update = fx_homing_shell_update;
    thunk_math_mat_get_translate(
        &PLAYER(owner->slot)->body[PLAYER(owner->slot)->power_form][k_homing_shell_parts[kind]], &o->pos);
    o->rot = owner->rot;
    o->rot.x = k_fx_homing_shell_rot_a[kind];
    o->scale.x = o->scale.y = o->scale.z = 0.099999994f;
    o->attach_mtx = 0;
    o->part[0]->active = 1;
    o->part[0]->flags = 0x41F;
    obj_part_set_model(o->part[0], SPR(owner->slot), 0);
    o->part[0]->scale = k_fx_homing_shell_scale;
    o->part[0]->color.a = 1.0f;
    o->owner = owner;
    o->part[1]->active = 1;
    o->part[1]->flags = 63;
    obj_part_set_model(o->part[1], SPR(owner->slot), 1);
    o->part[1]->scale.x = o->part[1]->scale.y = o->part[1]->scale.z = 0.099999994f;
    o->owner = owner;
    o->count_c = kind;
    o->hit_a = 1;
    o->hit_b = 0;
    obj_set_record_char(o, 116);
}
