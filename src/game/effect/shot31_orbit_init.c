/* @unit 0c0c3268-0c0c3544 -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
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
    char p11c[0x2A8 - 0x11C];
    signed char f2a8; /* 0x2A8 */
    char p2a9[0x2D8 - 0x2A9];
    signed char f2d8; /* 0x2D8 */
    char p2d9[0x2E0 - 0x2D9];
    ObjPart *part[10]; /* 0x2E0 */
    signed char f308[8]; /* 0x308 */
};
extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern char g_spr_bank_player_fx[];
extern void fx_update_31(Obj *o);

void fx_spawn_31(Obj *owner)
{
    Obj *o;

    if ((o = (Obj *)obj_create(1, 1, 2, 0)) == 0) {
        return;
    }
    o->active = 1;
    o->id = owner->id;
    o->visible = 1;
    o->flags = 31;
    o->prio = 25;
    o->update = fx_update_31;
    o->scale.x = o->scale.y = o->scale.z = 1.0f;
    o->owner = owner;
    thunk_math_mat_get_translate(&PLAYER(owner->id)->body[PLAYER(owner->id)->power_form][4],
                                 &o->pos);
    o->pos.y += 100.0f;
    o->kind = 0;
    o->part[0]->active = 1;
    o->part[0]->flags = 31;
    obj_part_set_model(o->part[0], g_spr_bank_player_fx + (signed char)(o->id * 24), 46);
    o->part[0]->scale.x = o->part[0]->scale.y = o->part[0]->scale.z = 0.099999994f;
    o->part[1]->active = 1;
    o->part[1]->flags = 63;
    obj_part_set_model(o->part[1], g_spr_bank_player_fx + (signed char)(o->id * 24), 47);
    o->part[1]->scale.x = o->part[1]->scale.y = o->part[1]->scale.z = 0.099999994f;
    o->f101 = 2;
    o->f102 = 2;
    obj_set_record_char((GameObject *)o, 114);
    o->f308[0] = o->f308[1] = 0;
}

void fx31_sync_inner_scale(Obj *o)
{
    if (o->kind == 0) {
        o->part[1]->scale.x = o->scale.x * 0.099999994f;
        o->part[1]->scale.y = o->scale.y * 0.099999994f;
        o->part[1]->scale.z = o->scale.z * 0.099999994f;
    }
}

void fx31_set_kind(Obj *o, int kind)
{
    o->kind = kind;
    if (kind) {
        obj_part_change_model(o->part[0], g_spr_bank_player_fx + (signed char)(o->id * 24), 48);
        o->part[1]->flags = 31;
        obj_part_change_model(o->part[1], g_spr_bank_player_fx + (signed char)(o->id * 24), 51);
        o->part[0]->scale.x = o->part[0]->scale.y = o->part[0]->scale.z = 0.099999994f;
        o->part[1]->scale.x = o->part[1]->scale.y = o->part[1]->scale.z = 0.099999994f;
        o->part[0]->rot.x = o->part[0]->rot.y = o->part[0]->rot.z = 0;
        o->part[1]->rot.x = o->part[1]->rot.y = o->part[1]->rot.z = 0;
    } else {
        obj_part_change_model(o->part[0], g_spr_bank_player_fx + (signed char)(o->id * 24), 46);
        o->part[1]->flags = 63;
        obj_part_change_model(o->part[1], g_spr_bank_player_fx + (signed char)(o->id * 24), 47);
        o->part[0]->scale.x = o->part[0]->scale.y = o->part[0]->scale.z = 0.099999994f;
        fx31_sync_inner_scale(o);
    }
}

void fx31_spin_kid_angles(Obj *o)
{
    o->part[0]->rot.x += 364;
    o->part[0]->rot.x &= 0xFFFF;
    o->part[0]->rot.y += 1820;
    o->part[0]->rot.y &= 0xFFFF;
}
