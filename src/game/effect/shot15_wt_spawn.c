/* @unit 0c0b9b0c-0c0b9c54 -extra=a=400 -macsave=1 */
#define OWN_fx_spawn_15
#define OWN_g_players
#define OWN_obj_part_set_model
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    signed char f0, f1, f2, f3, f4, f5, f6, f7, f8;
} StageRecView;
extern void obj_part_set_model(ObjPart *, void *, char);
extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*SPR_BANK_SIZE))

/* Fires Wang-Tang's large energy ball (shot 15) from one of his joints, chosen by k, with attack
   record 113. It is drawn 1.5 times the normal size. */
void fx_spawn_15(GameObject *owner, unsigned char k)
{
    GameObject *obj;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 2, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = owner->slot;
        obj->update = fx_update_15;
        obj->owner = owner;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->rot.x = owner->rot.x;
        obj->rot.y = owner->rot.y;
        obj->rot.z = owner->rot.z;
        obj->scale.x = 1.5f;
        obj->scale.y = 1.5f;
        obj->scale.z = 1.5f;
        thunk_math_mat_get_translate(
            &PLAYER(owner->slot)->body[PLAYER(owner->slot)->power_form][k_wt_spawn_parts[k]],
            &obj->pos);
        obj_set_record_char(obj, 113);
        obj->hit_a = 1;
        obj->hit_b = 1;
        for (i = 0; i < 2; i++) {
            obj_part_set_model(obj->part[i], SPR(owner->slot), i * 5);
            obj->part[i]->active = 1;
            obj->part[i]->flags = DRAW_POS_ROT;
        }
    }
}
