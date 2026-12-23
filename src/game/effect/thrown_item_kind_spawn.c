/* @unit 0c0b6a9c-0c0b6c5c -extra=a=400 */
#define OWN_fx_spawn_thrown_item_kind
#include "game/globals.h"
#include "game/protos.h"


void fx_spawn_thrown_item_kind(Vec3 *pos, char kind)
{
    GameObject *o;
    ObjPart *part;

    if ((o = obj_create(2, 1, 2, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = 2;
        o->flags = 1;
        o->prio = 25;
        o->state = 0;
        o->sub = 0;
        o->timer = 0;
        o->count_a = math_rand_next() % 16;
        o->update = fx_update_thrown_item_kind;
        o->f30e = kind;
        o->f30f = 2;
        switch (kind) {
        case 0:
        case 3:
            o->hit_a = 6;
            o->hit_b = 14;
            obj_set_record(o, 10);
            break;
        case 1:
            o->hit_a = 33;
            o->hit_b = 14;
            obj_set_record(o, 38);
            break;
        case 2:
            o->hit_a = 21;
            o->hit_b = 14;
            obj_set_record(o, 64);
            break;
        }
        o->hit_on[1] = 1;
        o->pos = *pos;
        o->rot = k_fx_spawn_thrown_item_kind_rot;
        o->scale = k_fx_spawn_thrown_item_kind_scale;
        o->vel = k_fx_spawn_thrown_item_kind_vel;
        o->acc = k_fx_spawn_thrown_item_kind_acc;
        part = o->part[0];
        obj_part_set_model(part, g_res_kyoutsuu, o->count_a / 2 % 8 + 132);
        part->active = 1;
        part->flags = 0x231;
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
