/* @unit 0c0be448-0c0be5a4 -macsave=1 -extra=a=400 */
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern void fx_update_state11_aura(GameObject *o);

/* Attaches a transparent aura model to the fighter's joint 12 for the special move. */
void fx_spawn_state11_aura(GameObject *owner)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 1, 0)) == 0) {
        return;
    }
    obj->active = 1;
    obj->slot = owner->slot;
    obj->visible = 1;
    obj->flags = DRAW_POS_ROT_SCALE;
    obj->prio = LIGHTS_DEFAULT;
    obj->update = fx_update_state11_aura;
    obj->pos = owner->pos;
    obj->rot = owner->rot;
    obj->vel.x = obj->vel.y = obj->vel.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    obj->part[0]->active = 1;
    obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
    obj_part_set_model(obj->part[0],
                       ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * SPR_BANK_SIZE),
                       3);
    thunk_math_mat_get_translate(&PLAYER(owner->slot)->body[PLAYER(owner->slot)->power_form][12],
                                 &obj->pos);
    obj->part[0]->scale.x = obj->part[0]->scale.y = obj->part[0]->scale.z = 1.0f;
    obj->part[0]->mtx_ptr =
        (void *)((int)&((Fighter *)owner)->body[((Fighter *)owner)->power_form][12]);
    obj->part[0]->pos.x += 0.0f;
    obj->part[0]->color.a = 0.0f;
    obj->owner = owner;
    obj->state = 0;
    obj->count_a = 0;
}
