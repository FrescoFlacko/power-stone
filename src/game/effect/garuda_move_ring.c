/* @unit 0c0bfecc-0c0c00aa -extra=a=400 -macsave=1 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#define OWN_obj_part_set_model
#define OWN_obj_set_record
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"

extern void obj_part_set_model(ObjPart *, void *, int);
extern void obj_set_record(GameObject *, int);
extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern ResModel g_spr_bank_player_fx[2];
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);

void fx_spawn_garuda_spin_aura(Fighter *owner, char k)
{
    GameObject *o;

    if ((o = obj_create(1, 1, 2, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        o->update = fx_update_garuda_spin_aura;
        o->pos = owner->pos;
        o->rot = owner->rot;
        o->vel.x = o->vel.y = o->vel.z = 0.0f;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->owner = (GameObject *)owner;
        thunk_math_mat_get_translate(PLAYER(owner->slot)->body[PLAYER(owner->slot)->power_form],
                                     &o->pos);
        o->timer = 0;
        obj_part_set_model(o->part[0], &g_spr_bank_player_fx[owner->slot], 20);
        o->part[0]->active = 1;
        o->part[0]->flags = 0x21F;
        o->part[0]->mtx_ptr = owner->body[owner->power_form];
        o->part[0]->scale.x = o->part[0]->scale.y = o->part[0]->scale.z = k_fx_spawn_garuda_spin_aura_scale_a[k];
        o->part[0]->color.r = o->part[0]->color.g = o->part[0]->color.b = 0.0f;
        obj_part_set_model(o->part[1], &g_spr_bank_player_fx[owner->slot], 20);
        o->part[1]->active = 1;
        o->part[1]->flags = 0x21F;
        o->part[1]->mtx_ptr = owner->body[owner->power_form];
        o->part[1]->scale.x = k_fx_spawn_garuda_spin_aura_scale_b[k];
        o->part[1]->scale.y = o->part[1]->scale.z = k_fx_spawn_garuda_spin_aura_scale_a[k];
        o->part[1]->color.r = o->part[1]->color.g = o->part[1]->color.b = 0.0f;
    }
}
