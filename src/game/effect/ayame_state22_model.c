/* @unit 0c03a12c-0c03a278 -extra=a=400 */

#define OWN_obj_part_set_model
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

extern void obj_part_set_model(ObjPart *part, void *res, char id);

/* Spawns the three jointed models of Ayame's state 22 attack */
void fx_spawn_ayame_state22_petals(GameObject *owner)
{
    GameObject *obj;
    ObjPart *part;
    int i, j;

    for (i = 0; i < 3; i++) {
        if ((obj = obj_create(OBJ_CLASS_FX, 1, 6, 0)) != 0) {
            obj->active = 1;
            obj->visible = 1;
            obj->slot = owner->slot;
            obj->flags = DRAW_POS | DRAW_ROT_Y;
            obj->prio = LIGHTS_DEFAULT;
            obj->state = 0;
            obj->sub = 0;
            obj->timer = 0;
            obj->count_a = 0;
            obj->pos = owner->pos;
            obj->rot = owner->rot;
            obj->scale = k_fx_spawn_ayame_state22_petals_scale;
            obj->attach_mtx = 0;
            i %= 3;
            obj->update = k_fx_spawn_ayame_state22_petals_update_tbl[i];
            for (j = 0; j < 6; j++) {
                part = obj->part[j];
                obj_part_set_model(part,
                                   ((char *)g_spr_bank_player_fx) +
                                       (signed char)(owner->slot * SPR_BANK_SIZE),
                                   j + 12);
                part->active = 1;
            }
            obj->part[0]->mtx_ptr = 0;
            obj->part[0]->flags = DRAW_POS | DRAW_ROT_X | DRAW_ROT_Y;
            for (j = 1; j < 6; j++) {
                obj->part[j]->mtx_ptr = obj->part[k_ayame_state22_part_parents[j]]->mtx;
                obj->part[j]->flags = DRAW_POS_ROT;
            }
        }
    }
}
