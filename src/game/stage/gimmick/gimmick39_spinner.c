/* @unit 0c0b5620-0c0b5770 -extra=a=400 */
#define OWN_obj_find_contact_player
#include "game/globals.h"
#include "game/protos.h"

extern GameObject *obj_find_contact_player(GameObject *o);

void stage_gimmick_39_spawn(StageRec *rec)
{
    GameObject *o;
    ObjPart *part;

    if ((o = obj_create(4, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = 2;
        o->flags = 9;
        o->prio = 25;
        o->state = 0;
        o->timer = 0;
        o->count_a = 0;
        o->update = stage_gimmick_39_update;
        o->rec = rec;
        stage_obj_load_layout_pos(o);
        o->scale = k_gimmick_39_scale;
        o->hit_b = rec->hit_b;
        part = o->part[0];
        obj_part_set_model(part, &g_res_stage_b, rec->model);
        part->active = 1;
        part->flags = 1;
    }
}

void stage_gimmick_39_update(GameObject *o)
{
    if (--o->timer < 0) {
        o->timer = 0;
    } else {
        if (o->count_a) {
            o->rot.z += o->timer * 16;
        } else {
            o->rot.z -= o->timer * 16;
        }
        o->rot.z &= 0xFFFF;
    }
    switch (o->state) {
    case 0:
        o->owner = obj_find_contact_player(o);
        if (o->owner != 0) {
            o->state++;
            if (o->owner->pos.x > o->pos.x) {
                o->count_a = 1;
            } else {
                o->count_a = 0;
            }
            o->timer = 60;
        }
        break;
    default:
        if (obj_find_contact_player(o) == 0) {
            o->state = 0;
        }
        break;
    }
}
