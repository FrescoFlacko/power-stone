/* @unit 0c03a12c-0c03a278 -extra=a=400 */

#define OWN_obj_part_set_model
#include "game/globals.h"
#include "game/protos.h"

extern void obj_part_set_model(ObjPart *part, void *res, char id);

void fx_spawn_ayame_state22_petals(GameObject *owner)
{
    GameObject *o;
    ObjPart *part;
    int i, j;

    for (i = 0; i < 3; i++) {
        if ((o = obj_create(5, 1, 6, 0)) != 0) {
            o->active = 1;
            o->visible = 1;
            o->slot = owner->slot;
            o->flags = 5;
            o->prio = 25;
            o->state = 0;
            o->sub = 0;
            o->timer = 0;
            o->count_a = 0;
            o->pos = owner->pos;
            o->rot = owner->rot;
            o->scale = k_fx_spawn_ayame_state22_petals_scale;
            o->attach_mtx = 0;
            i %= 3;
            o->update = k_fx_spawn_ayame_state22_petals_update_tbl[i];
            for (j = 0; j < 6; j++) {
                part = o->part[j];
                obj_part_set_model(
                    part, ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * 24), j + 12);
                part->active = 1;
            }
            o->part[0]->mtx_ptr = 0;
            o->part[0]->flags = 7;
            for (j = 1; j < 6; j++) {
                o->part[j]->mtx_ptr = o->part[k_ayame_state22_part_parents[j]]->mtx;
                o->part[j]->flags = 15;
            }
        }
    }
}
