/* @unit 0c0bfecc-0c0c00aa -extra=a=400 -macsave=1 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#define OWN_obj_part_set_model
#define OWN_obj_set_record
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

extern void obj_part_set_model(ObjPart *, void *, int);
extern void obj_set_record(GameObject *, int);
extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern ResModel g_spr_bank_player_fx[2];
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);

/* Spawns two counter-rotating aura parts around Garuda */
void fx_spawn_garuda_spin_aura(Fighter *owner, char k)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 2, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_update_garuda_spin_aura;
        obj->pos = owner->pos;
        obj->rot = owner->rot;
        obj->vel.x = obj->vel.y = obj->vel.z = 0.0f;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->owner = (GameObject *)owner;
        thunk_math_mat_get_translate(PLAYER(owner->slot)->body[PLAYER(owner->slot)->power_form],
                                     &obj->pos);
        obj->timer = 0;
        obj_part_set_model(obj->part[0], &g_spr_bank_player_fx[owner->slot], 20);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_TINT;
        obj->part[0]->mtx_ptr = owner->body[owner->power_form];
        obj->part[0]->scale.x = obj->part[0]->scale.y = obj->part[0]->scale.z =
            k_fx_spawn_garuda_spin_aura_scale_a[k];
        obj->part[0]->color.r = obj->part[0]->color.g = obj->part[0]->color.b = 0.0f;
        obj_part_set_model(obj->part[1], &g_spr_bank_player_fx[owner->slot], 20);
        obj->part[1]->active = 1;
        obj->part[1]->flags = DRAW_POS_ROT_SCALE | DRAW_TINT;
        obj->part[1]->mtx_ptr = owner->body[owner->power_form];
        obj->part[1]->scale.x = k_fx_spawn_garuda_spin_aura_scale_b[k];
        obj->part[1]->scale.y = obj->part[1]->scale.z = k_fx_spawn_garuda_spin_aura_scale_a[k];
        obj->part[1]->color.r = obj->part[1]->color.g = obj->part[1]->color.b = 0.0f;
    }
}
