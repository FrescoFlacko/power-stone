/* @unit 0c05a96c-0c05ad7c -extra=a=400 */
/* Creation of the weapon that comes out of a chest. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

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

/* Spawns a weapon item from a chest */
void item_spawn_weapon(signed char slot, signed char kind)
{
    GameObject *obj;
    int i;

    if ((obj = obj_create(OBJ_CLASS_SHOT, 1, k_item_weapon_part_counts[kind], 0)) == 0) {
        return;
    }
    obj->active = 1;
    obj->visible = 1;
    obj->slot = SLOT_NONE;
    obj->flags = DRAW_POS_ROT;
    obj->prio = LIGHTS_DEFAULT;
    obj->state = 0;
    obj->sub = 0;
    obj->step = 0;
    obj->step2 = 0;
    obj->work_b = slot;
    obj->mode = ITEM_MODE_FALLING;
    obj->shadow_size = 2;
    obj->update = k_item_spawn_weapon_update_tbl[kind];
    obj->kind = 6;
    obj->item_kind = kind;
    obj->hit_b = k_item_weapon_kinds[kind][0];
    obj->hit_on[0] = 1;
    obj->hit_on[1] = 1;
    obj->count_b = k_item_weapon_timers[obj->item_kind].a;
    if (obj->count_b) {
        obj->count_c = k_item_weapon_timers[obj->item_kind].b;
    } else {
        obj->count_c = k_item_weapon_timers[obj->item_kind].c;
    }
    obj->special_flag = PUSH_NORMAL;
    obj->slide_off = 1;
    obj->pos = PLACE(g_game_state.stage, slot)->pos;
    obj->rot = PLACE(g_game_state.stage, slot)->rot;
    obj->scale = k_item_spawn_weapon_scale;
    obj_part_set_model(obj->part[0], &g_res_item, k_item_weapon_models[kind][0]);
    obj->part[0]->active = 1;
    if (0U) { /* no effect: steers SHC's registers */
        obj->item_kind = k_item_weapon_kinds[kind][0];
    }
    switch (obj->item_kind) {
    case ITEM_KIND_BOMB_B:
        item_bomb_init_fuse_parts(obj, 1);
        obj->part[0]->flags = DRAW_POS_ROT | DRAW_TINT;
        obj->part[0]->color.r = 1.0f;
        obj->part[0]->color.g = 1.0f;
        obj->part[0]->color.b = 1.0f;
        break;
    case ITEM_KIND_BOMB_A:
        item_bomb_init_fuse_parts(obj, 2);
        obj->part[0]->flags = DRAW_POS_ROT | DRAW_TINT;
        obj->part[0]->color.r = 1.0f;
        obj->part[0]->color.g = 1.0f;
        obj->part[0]->color.b = 1.0f;
        break;
    case ITEM_KIND_BIG_BOMB:
        item_bomb_init_fuse_parts(obj, 0);
        obj->part[0]->flags = DRAW_POS_ROT | DRAW_TINT;
        obj->part[0]->color.r = 1.0f;
        obj->part[0]->color.g = 1.0f;
        obj->part[0]->color.b = 1.0f;
        break;
    case ITEM_KIND_STREAM_GUN:
        obj->part[0]->flags = DRAW_POS_ROT;
        obj_part_set_model(obj->part[1], &g_res_kyoutsuu, 121);
        obj->part[1]->active = 0;
        obj->part[1]->flags = DRAW_POS_ROT_SCALE;
        obj->part[1]->pos.x = 0.0f;
        obj->part[1]->pos.y = 12.3999996f;
        obj->part[1]->pos.z = 76.0f;
        obj->part[1]->scale.x = 0.0f;
        obj->part[1]->scale.y = 0.0f;
        obj->part[1]->scale.z = 0.0f;
        break;
    case ITEM_KIND_BOTTLE:
        obj->part[0]->flags = DRAW_POS_ROT;
        obj_part_set_model(obj->part[1], &g_res_kyoutsuu, 132);
        obj->part[1]->active = 1;
        obj->part[1]->flags = DRAW_POS_ROT_SCALE | DRAW_BILLBOARD;
        obj->part[1]->scale.x = 0.19999999f;
        obj->part[1]->scale.y = 0.19999999f;
        obj->part[1]->scale.z = 0.19999999f;
        break;
    case ITEM_KIND_BURST_GUN_A:
        obj->part[0]->flags = DRAW_POS_ROT_SCALE;
        obj->part[0]->scale.x = 1.5f;
        obj->part[0]->scale.y = 1.5f;
        obj->part[0]->scale.z = 1.5f;
        break;
    case ITEM_KIND_SWING_A:
    case ITEM_KIND_SWING_B:
    case ITEM_KIND_SWING_C:
    case ITEM_KIND_GROUND_STRIKE:
        obj->part[0]->flags = DRAW_POS_ROT;
        obj->part[0]->pos.y = 50.0f;
        break;
    case ITEM_KIND_STRETCH:
        obj->part[0]->flags = DRAW_POS_ROT_SCALE;
        obj->part[0]->pos.y = -30.0f;
        obj->part[0]->scale.x = 1.0f;
        obj->part[0]->scale.y = 0.19999999f;
        obj->part[0]->scale.z = 1.0f;
        break;
    case ITEM_KIND_AUTO_GUN:
        obj->part[0]->flags = DRAW_POS_ROT;
        obj_part_set_model(obj->part[1], &g_res_item, 19);
        obj->part[1]->active = 1;
        obj->part[1]->flags = DRAW_POS_ROT;
        for (i = 2; i < 5; i++) {
            obj_part_set_model(obj->part[i], &g_res_item, 20);
            obj->part[i]->active = 0;
            obj->part[i]->flags = DRAW_POS_ROT;
        }
        obj_part_set_model(obj->part[5], &g_res_item, 25);
        obj->part[5]->flags = DRAW_POS | DRAW_ROT_Z | DRAW_BILLBOARD;
        obj->part[5]->pos.y = 7.0f;
        obj->part[5]->pos.z = 93.1719971f;
        break;
    case ITEM_KIND_BURST_GUN_B:
        obj->part[0]->flags = DRAW_POS_ROT;
        obj_part_set_model(obj->part[1], &g_res_item, 30);
        obj->part[1]->active = 1;
        obj->part[1]->flags = DRAW_POS | DRAW_ROT_Z | DRAW_SCALE | DRAW_TINT;
        break;
    default:
        obj->part[0]->flags = DRAW_POS_ROT;
        break;
    }
}
