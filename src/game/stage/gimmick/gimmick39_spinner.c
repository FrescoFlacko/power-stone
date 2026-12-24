/* @unit 0c0b5620-0c0b5770 -extra=a=400 */
/* Gimmick 39: a part that turns when a fighter pushes it. */
#define OWN_obj_find_contact_player
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern GameObject *obj_find_contact_player(GameObject *o);

/* Gimmick 39: creates it. */
void stage_gimmick_39_spawn(StageRec *rec)
{
    GameObject *obj;
    ObjPart *part;

    if ((obj = obj_create(OBJ_CLASS_GIMMICK, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = SLOT_NONE;
        obj->flags = DRAW_POS | DRAW_ROT_Z;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->timer = 0;
        obj->count_a = 0;
        obj->update = stage_gimmick_39_update;
        obj->rec = rec;
        stage_obj_load_layout_pos(obj);
        obj->scale = k_gimmick_39_scale;
        obj->hit_b = rec->hit_b;
        part = obj->part[0];
        obj_part_set_model(part, &g_res_stage_b, rec->model);
        part->active = 1;
        part->flags = DRAW_POS;
    }
}

/* Gimmick 39: a touch turns it, away from the fighter's side, for 60 frames with falling speed; the next push
   needs a new touch. */
void stage_gimmick_39_update(GameObject *obj)
{
    if (--obj->timer < 0) {
        obj->timer = 0;
    } else {
        if (obj->count_a) {
            obj->rot.z += obj->timer * 16;
        } else {
            obj->rot.z -= obj->timer * 16;
        }
        obj->rot.z &= ANGLE_MASK;
    }
    switch (obj->state) {
    case 0:
        obj->owner = obj_find_contact_player(obj);
        if (obj->owner != 0) {
            obj->state++;
            if (obj->owner->pos.x > obj->pos.x) {
                obj->count_a = 1;
            } else {
                obj->count_a = 0;
            }
            obj->timer = 60;
        }
        break;
    default:
        if (obj_find_contact_player(obj) == 0) {
            obj->state = 0;
        }
        break;
    }
}
