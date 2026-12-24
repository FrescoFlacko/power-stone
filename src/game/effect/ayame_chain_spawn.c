/* @unit 0c039090-0c03921c -macsave=1 -extra=a=400 */

#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))

/* Spawns a trail of ten tinted billboards that starts at the owner's root joint. Each one has its
   own size from a table. */
void fx_spawn_ayame_chain(GameObject *owner)
{
    GameObject *obj;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 10, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = owner->slot;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->step = 0;
        obj->step2 = 0;
        obj->timer = 0;
        obj->count_a = 0;
        obj->owner = owner;
        obj->pos = k_ayame_chain_spawn_pos;
        obj->rot = k_ayame_chain_spawn_rot;
        obj->scale = k_ayame_chain_spawn_scale_one;
        obj->vel = k_ayame_chain_spawn_pos;
        obj->attach_mtx = 0;
        obj->update = fx_tick_ayame_chain;
        for (i = 0; i < 10; i++) {
            ObjPart *part = obj->part[i];
            obj_part_set_model(
                part, ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * SPR_BANK_SIZE),
                6);
            part->active = 1;
            part->flags = DRAW_POS | DRAW_SCALE | DRAW_BILLBOARD | DRAW_TINT;
            part->scale.x = k_ayame_chain_spawn_scale_b[i];
            part->scale.y = k_ayame_chain_spawn_scale_b[i];
            part->color.r = 1.0f;
            part->color.g = 1.0f;
            part->color.b = 1.0f;
        }
        thunk_math_mat_get_translate(&PLAYER(obj->slot)->body[PLAYER(obj->slot)->power_form][0],
                                     &obj->part[0]->pos);
        for (i = 1; i < 10; i++) {
            obj->part[i]->pos = obj->part[0]->pos;
        }
    }
}
