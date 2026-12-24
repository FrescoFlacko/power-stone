/* @unit 0c0bdf9c-0c0be25c -macsave=1 -extra=a=400 */
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern int pl_motion_length(GameObject *pl);

/* Spawns a debris model on one of the owner's joints: mode 0 at joint 8, mode 1 at joint 12 and
   mode 2 on joint 2. It lasts until ten frames before the owner's motion ends. */
void fx_spawn_garuda_debris(GameObject *owner, char mode)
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
    obj->update = fx_update_garuda_debris;
    obj->pos = owner->pos;
    obj->rot = owner->rot;
    obj->vel.x = obj->vel.y = obj->vel.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    obj->part[0]->active = 1;
    obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
    obj_part_set_model(obj->part[0],
                       ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * SPR_BANK_SIZE),
                       2);
    switch (mode) {
    case 0:
        thunk_math_mat_get_translate(&PLAYER(owner->slot)->body[PLAYER(owner->slot)->power_form][8],
                                     &obj->pos);
        obj->part[0]->scale.x = obj->part[0]->scale.y = obj->part[0]->scale.z = 0.69999998f;
        obj->part[0]->mtx_ptr =
            (void *)((int)&((Fighter *)owner)->body[((Fighter *)owner)->power_form][8]);
        obj->part[0]->rot.x += ANGLE_90;
        obj->part[0]->pos.x -= 10.0f;
        break;
    case 1:
        thunk_math_mat_get_translate(
            &PLAYER(owner->slot)->body[PLAYER(owner->slot)->power_form][12], &obj->pos);
        obj->part[0]->scale.x = obj->part[0]->scale.y = obj->part[0]->scale.z = 0.0f;
        obj->part[0]->mtx_ptr =
            (void *)((int)&((Fighter *)owner)->body[((Fighter *)owner)->power_form][12]);
        obj->part[0]->rot.x += ANGLE_90;
        obj->part[0]->pos.x += 0.0f;
        break;
    case 2:
        thunk_math_mat_get_translate(&PLAYER(owner->slot)->body[PLAYER(owner->slot)->power_form][1],
                                     &obj->pos);
        obj->part[0]->scale.x = obj->part[0]->scale.y = obj->part[0]->scale.z = 0.0f;
        obj->part[0]->mtx_ptr =
            (void *)((int)&((Fighter *)owner)->body[((Fighter *)owner)->power_form][2]);
        obj->part[0]->rot.x -= ANGLE_90;
        obj->part[0]->rot.y += ANGLE_90;
        obj->part[0]->pos.z += 20.0f;
        break;
    }
    obj->part[0]->color.a = 0.0f;
    obj->sub = mode;
    obj->owner = owner;
    obj->state = 0;
    obj->timer = pl_motion_length(owner) - 10;
    obj->count_a = 0;
}
