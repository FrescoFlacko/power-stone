/* @unit 0c0c74bc-0c0c7668 -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

extern char g_spr_bank_player_fx[];
#define SPR(n) (g_spr_bank_player_fx + (signed char)((n)*SPR_BANK_SIZE))
extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))

/* Fires a homing shell from one of the owner's joints, chosen with its tilt by kind, using attack
   record 116. */
void fx_homing_shell_create(GameObject *owner, unsigned char kind)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 2, 0)) == 0) {
        return;
    }
    obj->active = 1;
    obj->slot = owner->slot;
    obj->visible = 1;
    obj->flags = DRAW_POS_ROT_SCALE;
    obj->prio = LIGHTS_DEFAULT;
    obj->update = fx_homing_shell_update;
    thunk_math_mat_get_translate(
        &PLAYER(owner->slot)->body[PLAYER(owner->slot)->power_form][k_homing_shell_parts[kind]],
        &obj->pos);
    obj->rot = owner->rot;
    obj->rot.x = k_fx_homing_shell_rot_a[kind];
    obj->scale.x = obj->scale.y = obj->scale.z = 0.099999994f;
    obj->attach_mtx = 0;
    obj->part[0]->active = 1;
    obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
    obj_part_set_model(obj->part[0], SPR(owner->slot), 0);
    obj->part[0]->scale = k_fx_homing_shell_scale;
    obj->part[0]->color.a = 1.0f;
    obj->owner = owner;
    obj->part[1]->active = 1;
    obj->part[1]->flags = DRAW_POS_ROT_SCALE | DRAW_BILLBOARD;
    obj_part_set_model(obj->part[1], SPR(owner->slot), 1);
    obj->part[1]->scale.x = obj->part[1]->scale.y = obj->part[1]->scale.z = 0.099999994f;
    obj->owner = owner;
    obj->count_c = kind;
    obj->hit_a = 1;
    obj->hit_b = 0;
    obj_set_record_char(obj, 116);
}
