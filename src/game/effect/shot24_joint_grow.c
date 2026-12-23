/* @unit 0c0c18ec-0c0c1b64 @fill 00 -macsave=1 -extra=a=400 */

#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#define OWN_obj_part_set_model
#define OWN_obj_set_record_char
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    char pad0[0x840];
    char m33[0xdc0 - 0x840];
} MatGroup;

typedef struct {
    char pad0[3];
    char slot;
    char pad4[6];
    char f0a;
    char padb[0x300 - 0x0b];
    MatGroup mats[2];
    char pad1e80[0x71f1 - 0x1e80];
    char f71f1;
    char pad71f2[0x7223 - 0x71f2];
    char f7223;
    char pad7224[0x72d0 - 0x7224];
} Player;

typedef struct Obj Obj;
struct Obj {
    unsigned char f0, f1, f2;
    char slot;
    unsigned char f4, f5;
    short f6;
    char state;
    char pad9[7];
    void (*update)(Obj *);
    char pad14[8];
    Player *owner;
    Vec3 pos;
    Rot3 rot;
    char pad38[0x50 - 0x38];
    Vec3 scale;
    char pad5c[0xec - 0x5c];
    short fec;
    short fee;
    char padf0[0x101 - 0xf0];
    unsigned char f101;
    unsigned char f102;
    char pad103[0x2e0 - 0x103];
    ObjPart *part;
};

extern Player g_players[2];
extern ResModel g_spr_bank_player_fx[2];

extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void obj_set_record_char(GameObject *, int);

void fx_update_24(Obj *o);

void fx_spawn_24(Obj *owner)
{
    Obj *o;

    if ((o = (Obj *)obj_create(5, 1, 1, 0)) != 0) {
        o->f0 = 1;
        o->slot = owner->slot;
        o->f1 = 1;
        o->f6 = 0x1f;
        o->f5 = 0x19;
        o->update = fx_update_24;
        o->pos = owner->pos;
        o->rot = owner->rot;
        o->scale.x = o->scale.y = o->scale.z = 0.099999994f;
        thunk_math_mat_get_translate(
            (Joint *)&g_players[owner->slot].mats[g_players[owner->slot].f71f1].m33, &o->pos);
        obj_part_set_model(o->part, &g_spr_bank_player_fx[owner->slot], 1);
        o->part->active = 1;
        o->part->flags = 0x3f;
        o->part->scale.x = o->scale.x;
        o->part->scale.y = o->scale.y;
        o->part->scale.z = o->scale.z;
        o->owner = (Player *)owner;
        o->f101 = 1;
        o->f102 = 1;
        obj_set_record_char((GameObject *)o, 0x70);
    }
}

void fx_update_24(Obj *o)
{
    if (!o->owner) {
        obj_destroy((GameObject *)o);
        return;
    }
    switch (o->state) {
    case 0:
        o->state++;
        o->fec = 4;
        o->fee = 0;
    case 1:
        if (o->scale.z < 1.0f) {
            o->scale.z += 0.01f;
        }
        o->scale.x = o->scale.y = o->scale.z;
        o->part->scale.x = o->scale.x;
        o->part->scale.y = o->scale.y;
        o->part->scale.z = o->scale.z;
        if (--o->fec < 0) {
            o->fec = 4;
            if (++o->fee > 7) {
                o->fee = 0;
            }
            obj_part_set_model(o->part, &g_spr_bank_player_fx[o->slot], (char)o->fee + 1);
            o->part->active = 1;
            o->part->flags = 0x3f;
            o->part->scale.x = o->scale.x;
            o->part->scale.y = o->scale.y;
            o->part->scale.z = o->scale.z;
        }
        if (!o->owner->f7223 || o->owner->f0a > 1) {
            o->state++;
        }
        break;
    default:
        obj_destroy((GameObject *)o);
        break;
    }
}
