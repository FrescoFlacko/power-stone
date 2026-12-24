/* @unit 0c03de24-0c03dfd0 -macsave=1 -extra=a=400 */
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*SPR_BANK_SIZE))
extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))

/* Spawns a small billboard at Valgas's joint 15. */
void fx_spawn_valgas_jnt_flash(GameObject *owner)
{
    GameObject *obj;
    ObjPart *part;
    float scale;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_valgas_jnt_flash;
        obj->pos = k_valgas_jnt_flash_pos;
        obj->scale = k_valgas_jnt_flash_scale;
        obj->rot = k_valgas_jnt_flash_rot;
        obj->attach_mtx = 0;
        obj->owner = owner;
        part = obj->part[0];
        part->active = 1;
        obj_part_set_model(part, SPR(owner->slot), 2);
        part->flags = DRAW_POS_ROT_SCALE | DRAW_BILLBOARD | DRAW_TINT;
        scale = 0.39999998f;
        part->scale.x = scale;
        part->scale.y = scale;
        *(Vec3 *)&part->color.r = k_valgas_jnt_flash_scale;
        thunk_math_mat_get_translate(
            &PLAYER(owner->slot)->body[PLAYER(owner->slot)->power_form][15], &part->pos);
    }
}

/* Raises the billboard four units a frame, holds its colour for four frames and then darkens it
   over eight. */
void fx_tick_valgas_jnt_flash(GameObject *obj)
{
    ObjPart *part = obj->part[0];

    part->pos.y += 4.0f;
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 4;
    case 1:
        if (--obj->timer == 0) {
            obj->state++;
        }
        break;
    case 2:
        part->color.r -= 0.125f;
        part->color.g -= 0.125f;
        part->color.b -= 0.125f;
        if (part->color.b <= 0.0f) {
            obj->state++;
        }
        break;
    case 3:
        obj_destroy(obj);
        break;
    }
}
