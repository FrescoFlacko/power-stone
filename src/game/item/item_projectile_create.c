/* @unit 0c05a96c-0c05ad7c -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    signed char a, b;
    short c;
} ItemTimer;
typedef struct {
    Vec3 pos;
    Rot3 rot;
} ItemPlace;
typedef struct {
    ItemPlace p[3];
} ItemPlaces;
extern ItemTimer k_item_weapon_timers[];
extern char k_item_spawn_spots[];
#define PLACE(n, i) ((ItemPlace *)(k_item_spawn_spots + (short)((n)*72) + (signed char)((i)*24)))

void item_spawn_weapon(signed char slot, signed char kind)
{
    GameObject *o;
    int i;

    if ((o = obj_create(3, 1, k_item_weapon_part_counts[kind], 0)) == 0) {
        return;
    }
    o->active = 1;
    o->visible = 1;
    o->slot = 2;
    o->flags = 15;
    o->prio = 25;
    o->state = 0;
    o->sub = 0;
    o->step = 0;
    o->step2 = 0;
    o->f0d = slot;
    o->mode = 16;
    o->f30f = 2;
    o->update = k_item_spawn_weapon_update_tbl[kind];
    o->kind = 6;
    o->item_kind = kind;
    o->hit_b = k_item_weapon_kinds[kind][0];
    o->hit_on[0] = 1;
    o->hit_on[1] = 1;
    o->count_b = k_item_weapon_timers[o->item_kind].a;
    if (o->count_b) {
        o->count_c = k_item_weapon_timers[o->item_kind].b;
    } else {
        o->count_c = k_item_weapon_timers[o->item_kind].c;
    }
    o->special_flag = 0;
    o->f2da = 1;
    o->pos = PLACE(g_game_state.stage, slot)->pos;
    o->rot = PLACE(g_game_state.stage, slot)->rot;
    o->scale = k_item_spawn_weapon_scale;
    obj_part_set_model(o->part[0], &g_res_item, k_item_weapon_models[kind][0]);
    o->part[0]->active = 1;
    if (0U) {
        o->item_kind = k_item_weapon_kinds[kind][0];
    }
    switch (o->item_kind) {
    case 8:
        item_bomb_init_fuse_parts(o, 1);
        o->part[0]->flags = 0x20F;
        o->part[0]->color.r = 1.0f;
        o->part[0]->color.g = 1.0f;
        o->part[0]->color.b = 1.0f;
        break;
    case 7:
        item_bomb_init_fuse_parts(o, 2);
        o->part[0]->flags = 0x20F;
        o->part[0]->color.r = 1.0f;
        o->part[0]->color.g = 1.0f;
        o->part[0]->color.b = 1.0f;
        break;
    case 9:
        item_bomb_init_fuse_parts(o, 0);
        o->part[0]->flags = 0x20F;
        o->part[0]->color.r = 1.0f;
        o->part[0]->color.g = 1.0f;
        o->part[0]->color.b = 1.0f;
        break;
    case 1:
        o->part[0]->flags = 15;
        obj_part_set_model(o->part[1], &g_res_kyoutsuu, 121);
        o->part[1]->active = 0;
        o->part[1]->flags = 31;
        o->part[1]->pos.x = 0.0f;
        o->part[1]->pos.y = 12.3999996f;
        o->part[1]->pos.z = 76.0f;
        o->part[1]->scale.x = 0.0f;
        o->part[1]->scale.y = 0.0f;
        o->part[1]->scale.z = 0.0f;
        break;
    case 10:
        o->part[0]->flags = 15;
        obj_part_set_model(o->part[1], &g_res_kyoutsuu, 132);
        o->part[1]->active = 1;
        o->part[1]->flags = 63;
        o->part[1]->scale.x = 0.19999999f;
        o->part[1]->scale.y = 0.19999999f;
        o->part[1]->scale.z = 0.19999999f;
        break;
    case 2:
        o->part[0]->flags = 31;
        o->part[0]->scale.x = 1.5f;
        o->part[0]->scale.y = 1.5f;
        o->part[0]->scale.z = 1.5f;
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        o->part[0]->flags = 15;
        o->part[0]->pos.y = 50.0f;
        break;
    case 12:
        o->part[0]->flags = 31;
        o->part[0]->pos.y = -30.0f;
        o->part[0]->scale.x = 1.0f;
        o->part[0]->scale.y = 0.19999999f;
        o->part[0]->scale.z = 1.0f;
        break;
    case 13:
        o->part[0]->flags = 15;
        obj_part_set_model(o->part[1], &g_res_item, 19);
        o->part[1]->active = 1;
        o->part[1]->flags = 15;
        for (i = 2; i < 5; i++) {
            obj_part_set_model(o->part[i], &g_res_item, 20);
            o->part[i]->active = 0;
            o->part[i]->flags = 15;
        }
        obj_part_set_model(o->part[5], &g_res_item, 25);
        o->part[5]->flags = 41;
        o->part[5]->pos.y = 7.0f;
        o->part[5]->pos.z = 93.1719971f;
        break;
    case 14:
        o->part[0]->flags = 15;
        obj_part_set_model(o->part[1], &g_res_item, 30);
        o->part[1]->active = 1;
        o->part[1]->flags = 0x219;
        break;
    default:
        o->part[0]->flags = 15;
        break;
    }
}
