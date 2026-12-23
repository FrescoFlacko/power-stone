/* @unit 0c05d338-0c05d4e4 -extra=a=400 */
#define OWN_g_res_kyoutsuu
#include "game/globals.h"
#include "game/protos.h"

typedef struct Obj Obj;
struct Obj {
    unsigned char active; /* 0x000 */
    unsigned char visible; /* 0x001 */
    unsigned char cls;
    signed char id; /* 0x003 */
    signed char kind; /* 0x004 */
    unsigned char prio; /* 0x005 */
    short flags; /* 0x006 */
    signed char state; /* 0x008 */
    signed char sub; /* 0x009 */
    signed char step; /* 0x00A */
    signed char fb; /* 0x00B */
    signed char fc;
    signed char fd;
    signed char fe; /* 0x00E */
    signed char ff; /* 0x00F */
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
    short fee;
    short ff0;
    short ff2;
    char pf4[0x101 - 0xF4];
    signed char f101, f102, f103, f104, f105, f106, f107, f108, f109, f10a;
    char p10b[0x118 - 0x10B];
    int f118; /* 0x118 */
    char p11c[0x274 - 0x11C];
    float f274; /* 0x274 */
    char p278[0x2A8 - 0x278];
    signed char f2a8; /* 0x2A8 */
    char p2a9[0x2D8 - 0x2A9];
    signed char f2d8; /* 0x2D8 */
    signed char f2d9, f2da, f2db;
    signed char nparts; /* 0x2DC */
    char p2dd[0x2E0 - 0x2DD];
    ObjPart *part[10]; /* 0x2E0 */
    char p308[5];
    signed char f30d, f30e, f30f; /* 0x30D */
    signed char f310[2]; /* 0x310 */
    char p312[0x31C - 0x312];
};
typedef struct {
    Vec3 pos;
    Rot3 rot;
} Spot;
extern Spot k_item_spawn_spots[11][3];
extern int g_res_kyoutsuu;
extern void item_chest_tick(Obj *o);

void item_create(signed char slot, signed char kind)
{
    Obj *o;
    signed char i;

    if ((o = (Obj *)obj_create(2, 1, 7, 0)) == 0) {
        return;
    }
    o->active = 1;
    o->id = 2;
    o->visible = 1;
    o->p308[4] = kind;
    o->kind = 7;
    o->state = 0;
    o->sub = 0;
    o->fd = slot;
    o->flags = 5;
    o->prio = 25;
    o->update = item_chest_tick;
    o->f30d = 0;
    o->f30f = 0;
    o->f2d9 = 1;
    o->f2da = 1;
    o->f118 = 0;
    o->f101 = 0;
    o->f102 = 1;
    o->f105 = 1;
    o->f106 = 1;
    o->pos = k_item_spawn_spots[g_game_state.stage][slot].pos;
    o->rot = k_item_spawn_spots[g_game_state.stage][slot].rot;
    o->scale = k_item_scale;
    for (i = 0; i < 7; i++) {
        obj_part_set_model(o->part[i], (void *)&g_res_kyoutsuu, k_power_stone_part_models[i]);
        o->part[i]->active = 0;
        o->part[i]->flags = k_power_stone_part_flags[i];
        o->part[i]->pos = k_power_stone_part_pos[i];
    }
    o->part[6]->active = 1;
    o->part[6]->scale.x = 0.0f;
    o->part[6]->scale.z = 0.0f;
}
