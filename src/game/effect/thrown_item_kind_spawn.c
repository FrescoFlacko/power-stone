/* @unit 0c0b6a9c-0c0b6c5c -extra=a=400 */
#define OWN_fx_spawn_thrown_item_kind
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"


/* Spawns a piece thrown up by an item at pos. kind picks its hit strength, attack record and size.
   */
void fx_spawn_thrown_item_kind(Vec3 *pos, char kind)
{
    GameObject *obj;
    ObjPart *part;

    if ((obj = obj_create(OBJ_CLASS_STAGE, 1, 2, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = 2;
        obj->flags = DRAW_POS;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->timer = 0;
        obj->count_a = math_rand_next() % 16;
        obj->update = fx_update_thrown_item_kind;
        obj->variant = kind;
        obj->shadow_size = 2;
        switch (kind) {
        case 0:
        case 3:
            obj->hit_a = 6;
            obj->hit_b = 14;
            obj_set_record(obj, 10);
            break;
        case 1:
            obj->hit_a = 33;
            obj->hit_b = 14;
            obj_set_record(obj, 38);
            break;
        case 2:
            obj->hit_a = 21;
            obj->hit_b = 14;
            obj_set_record(obj, 64);
            break;
        }
        obj->hit_on[1] = 1;
        obj->pos = *pos;
        obj->rot = k_fx_spawn_thrown_item_kind_rot;
        obj->scale = k_fx_spawn_thrown_item_kind_scale;
        obj->vel = k_fx_spawn_thrown_item_kind_vel;
        obj->acc = k_fx_spawn_thrown_item_kind_acc;
        part = obj->part[0];
        obj_part_set_model(part, g_res_kyoutsuu, obj->count_a / 2 % 8 + 132);
        part->active = 1;
        part->flags = DRAW_POS | DRAW_SCALE | DRAW_BILLBOARD | DRAW_TINT;
        part->color.r = 1.0f;
        part->color.g = 1.0f;
        part->color.b = 1.0f;
        switch (kind) {
        case 0:
            part->scale.x = 0.7f;
            part->scale.y = 0.7f;
            break;
        case 1:
        case 2:
            part->scale.x = 1.0f;
            part->scale.y = 1.0f;
            break;
        case 3:
            part->scale.x = 1.5f;
            part->scale.y = 1.0f;
            break;
        }
    }
}
