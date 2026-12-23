/* @unit 0c0aeab8-0c0aeca8 -extra=a=400 */
#define OWN_obj_find_contact_player
#include "game/globals.h"
#include "game/protos.h"

extern Fighter *obj_find_contact_player(GameObject *);

void stage_gimmick_14_spawn(StageRec *rec)
{
    GameObject *o;
    ObjPart *part;

    if ((o = obj_create(2, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = 2;
        o->flags = 1;
        o->prio = 25;
        o->state = 0;
        o->sub = 0;
        o->count_a = 0;
        o->update = stage_gimmick_14_update;
        o->kind = 17;
        o->rec = rec;
        o->f30e = rec->f1;
        o->hit_a = rec->hit_a;
        o->hit_b = rec->hit_b;
        o->rec_index = rec->rec_index;
        obj_set_record(o, o->rec_index);
        o->hit_on[0] = 1;
        o->hit_on[1] = 1;
        o->special_flag = rec->f8;
        stage_obj_load_layout_pos(o);
        o->scale = k_gimmick_14_scale;
        part = o->part[0];
        obj_part_set_model(part, g_res_stage_b, rec->model);
        part->active = 1;
        part->flags = 1;
    }
}

void stage_gimmick_14_update(GameObject *o)
{
    Fighter *pl;

    switch (o->state) {
    case 0:
        if ((pl = obj_find_contact_player(o)) != 0 && pl->state_id == 36) {
            o->state++;
            o->slot = pl->slot;
            o->timer = 0;
            o->vel.y = 0.0f;
            o->hit_on[0] = 0;
        }
        break;
    case 1:
        if (hit_has_any_contact(o) && !obj_find_contact_player(o)) {
            switch (o->f30e) {
            case 0:
                fx_spawn_thrown_item_kind(&o->pos, 1);
                break;
            case 1:
                fx_spawn_thrown_item_kind(&o->pos, 1);
                break;
            case 2:
                fx_spawn_thrown_item_kind(&o->pos, 2);
                fx_spawn_thrown_item_kind(&o->pos, 2);
                break;
            }
            stage_obj_on_break(o);
            o->state++;
            return;
        }
        if (++o->timer >= 180) {
            o->state++;
            break;
        }
        o->vel.y += -1.0f;
        o->pos.y += o->vel.y;
        break;
    default:
        obj_destroy(o);
        break;
    }
}
