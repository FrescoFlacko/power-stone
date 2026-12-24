/* @unit 0c03f2c8-0c03f434 -macsave=1 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    short a, b, c;
} Entry;
extern Entry k_valgas_sp_defs[10];

/* Spawns Valgas's charge-up effect: nine hidden sprites and one core. The object's rot.x is not an
   angle here but the index of the current row in k_valgas_sp_defs. */
void fx_spawn_valgas_sp(GameObject *owner)
{
    GameObject *obj;
    ObjPart *part;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 10, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS | DRAW_BILLBOARD;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_valgas_sp;
        obj->scale = k_valgas_sp_init_scale_one;
        obj->rot = k_valgas_sp_init_rot;
        obj->attach_mtx = 0;
        obj->owner = owner;
        obj->timer = 0;
        obj->rot.x = 0;
        obj->count_c = k_valgas_sp_defs[obj->rot.x].a;
        obj->count_b = k_valgas_sp_defs[obj->rot.x].b;
        obj->count_a = 1;
        for (i = 0; i < 9; i++) {
            part = obj->part[i];
            part->active = 0;
            obj_part_set_model(
                part, ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * SPR_BANK_SIZE),
                34);
            part->flags = DRAW_POS_ROT_SCALE;
            part->pos.z = 1.0f;
        }
        part = obj->part[9];
        part->active = 1;
        obj_part_set_model(
            part, ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * SPR_BANK_SIZE), 38);
        part->flags = DRAW_POS_ROT_SCALE | DRAW_TINT;
        (*(Vec3 *)&part->color.r) = k_valgas_sp_init_scale_one;
        part->scale = k_valgas_sp_init_scale_zero;
        part->vel.x = 0.399999976f;
        part->rvel.x = 0;
        part->pos.z = 0.0f;
    }
}
