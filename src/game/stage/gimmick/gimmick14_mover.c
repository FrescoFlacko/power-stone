/* @unit 0c0aeab8-0c0aeca8 -extra=a=400 */
/* Gimmick 14: a hanging part that comes down with a fighter who hangs on to it. */
#define OWN_obj_find_contact_player
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern Fighter *obj_find_contact_player(GameObject *);

/* Gimmick 14: creates it. */
void stage_gimmick_14_spawn(StageRec *rec)
{
    GameObject *obj;
    ObjPart *part;

    if ((obj = obj_create(OBJ_CLASS_STAGE, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = SLOT_NONE;
        obj->flags = DRAW_POS;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->count_a = 0;
        obj->update = stage_gimmick_14_update;
        obj->kind = 17;
        obj->rec = rec;
        obj->variant = rec->variant;
        obj->hit_a = rec->hit_a;
        obj->hit_b = rec->hit_b;
        obj->rec_index = rec->rec_index;
        obj_set_record(obj, obj->rec_index);
        obj->hit_on[0] = 1;
        obj->hit_on[1] = 1;
        obj->special_flag = rec->special_flag;
        stage_obj_load_layout_pos(obj);
        obj->scale = k_gimmick_14_scale;
        part = obj->part[0];
        obj_part_set_model(part, g_res_stage_b, rec->model);
        part->active = 1;
        part->flags = DRAW_POS;
    }
}

/* Gimmick 14: falls as soon as a fighter hangs on it, breaks on whatever it meets and drops one item, or two for
   subtype 2. */
void stage_gimmick_14_update(GameObject *obj)
{
    Fighter *fighter;

    switch (obj->state) {
    case 0:
        if ((fighter = obj_find_contact_player(obj)) != 0 && fighter->state_id == PL_STATE_HANG) {
            obj->state++;
            obj->slot = fighter->slot;
            obj->timer = 0;
            obj->vel.y = 0.0f;
            obj->hit_on[0] = 0;
        }
        break;
    case 1:
        if (hit_has_any_contact(obj) && !obj_find_contact_player(obj)) {
            switch (obj->variant) {
            case 0:
                fx_spawn_thrown_item_kind(&obj->pos, 1);
                break;
            case 1:
                fx_spawn_thrown_item_kind(&obj->pos, 1);
                break;
            case 2:
                fx_spawn_thrown_item_kind(&obj->pos, 2);
                fx_spawn_thrown_item_kind(&obj->pos, 2);
                break;
            }
            stage_obj_on_break(obj);
            obj->state++;
            return;
        }
        if (++obj->timer >= 180) {
            obj->state++;
            break;
        }
        obj->vel.y += -1.0f;
        obj->pos.y += obj->vel.y;
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
