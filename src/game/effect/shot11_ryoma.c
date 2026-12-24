/* @unit 0c0b8968-0c0b8b00 -macsave=1 -extra=a=400 */

#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))

/* Creates Ryoma's homing thunder ball (shot 11) at joint 8, moving at 8 units a frame. It cannot
   hit yet. */
void fx_spawn_11(register GameObject *owner)
{
    register GameObject *obj;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 2, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->kind = owner->kind;
        obj->visible = 1;
        obj->owner = owner->owner;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_update_11;
        obj->rot.x = 0;
        obj->rot.y = owner->rot.y;
        obj->rot.z = 0;
        thunk_math_mat_get_translate(&PLAYER(owner->slot)->body[PLAYER(owner->slot)->power_form][8],
                                     &obj->pos);
        obj->vel.x += math_cos_angle16(HEADING_BASE - obj->rot.y) * 8.0f;
        obj->vel.z += math_sin_angle16(HEADING_BASE - obj->rot.y) * 8.0f;
        obj->vel.y = 0.0f;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->hit_a = 0;
        obj->hit_b = 0;
        obj_set_record_char(obj, 117);
        for (i = 0; i < obj->nparts; i++) {
            obj->part[i]->active = 1;
            obj->part[i]->flags = k_ryoma_shot11_part_flags[i];
            obj_part_set_model(
                obj->part[i],
                ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * SPR_BANK_SIZE), i + 3);
        }
    }
}
