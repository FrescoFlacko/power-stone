/* @unit 0c05d338-0c05d4e4 -extra=a=400 */
/* Treasure chest: creation. */
#define OWN_g_res_kyoutsuu
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct Obj Obj;
struct Obj {
    unsigned char active; /* 0x000 */
    unsigned char visible; /* 0x001 */
    unsigned char cls;
    signed char slot; /* 0x003 */
    signed char kind; /* 0x004 */
    unsigned char prio; /* 0x005 */
    short flags; /* 0x006 */
    signed char state; /* 0x008 */
    signed char sub; /* 0x009 */
    signed char step; /* 0x00A */
    signed char step2; /* 0x00B */
    signed char f0c;
    signed char f0d;
    signed char f0e; /* 0x00E */
    signed char f0f; /* 0x00F */
    void (*update)(Obj *); /* 0x010 */
    char p14[0x1C - 0x14];
    Obj *owner; /* 0x01C */
    Vec3 pos; /* 0x020 */
    Rot3 rot; /* 0x02C */
    Vec3 vel; /* 0x038 */
    Vec3 acc; /* 0x044 */
    Vec3 scale; /* 0x050 */
    float alpha; /* 0x05C */
    Vec3 tint; /* 0x060 */
    char p6c[0xEC - 0x6C];
    short timer; /* 0x0EC */
    short count_a;
    short count_b;
    short count_c;
    char pf4[0x101 - 0xF4];
    signed char hit_a, hit_b, f103, f104, f105, f106, f107, hit_count, f109, hit_effect_on;
    char p10b[0x118 - 0x10B];
    int f118; /* 0x118 */
    char p11c[0x274 - 0x11C];
    float ground_contact; /* 0x274 */
    char p278[0x2A8 - 0x278];
    signed char ncontacts; /* 0x2A8 */
    char p2a9[0x2D8 - 0x2A9];
    signed char nwalls; /* 0x2D8 */
    signed char special_flag, f2da, f2db;
    signed char nparts; /* 0x2DC */
    char p2dd[0x2E0 - 0x2DD];
    ObjPart *part[10]; /* 0x2E0 */
    char p308[5];
    signed char mode, f30e, f30f; /* 0x30D */
    signed char touched[2]; /* 0x310 */
    char p312[0x31C - 0x312];
};
typedef struct {
    Vec3 pos;
    Rot3 rot;
} Spot;
extern Spot k_item_spawn_spots[11][3];
extern int g_res_kyoutsuu;
extern void item_chest_tick(Obj *o);

/* Puts a chest on a spawn spot; `kind` is the item inside. */
void item_create(signed char slot, signed char kind)
{
    Obj *obj;
    signed char i;

    if ((obj = (Obj *)obj_create(OBJ_CLASS_STAGE, 1, 7, 0)) == 0) {
        return;
    }
    obj->active = 1;
    obj->slot = SLOT_NONE;
    obj->visible = 1;
    obj->p308[4] = kind;
    obj->kind = 7;
    obj->state = 0;
    obj->sub = 0;
    obj->f0d = slot;
    obj->flags = DRAW_POS | DRAW_ROT_Y;
    obj->prio = LIGHTS_DEFAULT;
    obj->update = item_chest_tick;
    obj->mode = ITEM_MODE_FREE;
    obj->f30f = 0;
    obj->special_flag = PUSH_FIXED;
    obj->f2da = 1;
    obj->f118 = 0;
    obj->hit_a = 0;
    obj->hit_b = 1;
    obj->f105 = 1;
    obj->f106 = 1;
    obj->pos = k_item_spawn_spots[g_game_state.stage][slot].pos;
    obj->rot = k_item_spawn_spots[g_game_state.stage][slot].rot;
    obj->scale = k_item_scale;
    for (i = 0; i < 7; i++) {
        obj_part_set_model(obj->part[i], (void *)&g_res_kyoutsuu, k_power_stone_part_models[i]);
        obj->part[i]->active = 0;
        obj->part[i]->flags = k_power_stone_part_flags[i];
        obj->part[i]->pos = k_power_stone_part_pos[i];
    }
    obj->part[6]->active = 1;
    obj->part[6]->scale.x = 0.0f;
    obj->part[6]->scale.z = 0.0f;
}
