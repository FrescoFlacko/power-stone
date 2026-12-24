/* @unit 0c0c18ec-0c0c1b64 @fill 00 -macsave=1 -extra=a=400 */

#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#define OWN_obj_part_set_model
#define OWN_obj_set_record_char
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    char pad0[0x840];
    char m33[0xdc0 - 0x840];
} MatGroup;

typedef struct {
    char pad0[3];
    char slot;
    char pad4[6];
    char step;
    char padb[0x300 - 0x0b];
    MatGroup mats[2];
    char pad1e80[0x71f1 - 0x1e80];
    char power_form;
    char pad71f2[0x7223 - 0x71f2];
    char attack_kind;
    char pad7224[0x72d0 - 0x7224];
} Player;

typedef struct Obj Obj;
struct Obj {
    unsigned char active, visible, f2;
    char slot;
    unsigned char f4, prio;
    short flags;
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
    short timer;
    short count_a;
    char padf0[0x101 - 0xf0];
    unsigned char hit_a;
    unsigned char hit_b;
    char pad103[0x2e0 - 0x103];
    ObjPart *part;
};

extern Player g_players[2];
extern ResModel g_spr_bank_player_fx[2];

extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void obj_set_record_char(GameObject *, int);

void fx_update_24(Obj *o);

/* Spawns shot 24, a growing billboard at one of the owner's joints, with attack record 112. */
void fx_spawn_24(Obj *owner)
{
    Obj *obj;

    if ((obj = (Obj *)obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = 0x19;
        obj->update = fx_update_24;
        obj->pos = owner->pos;
        obj->rot = owner->rot;
        obj->scale.x = obj->scale.y = obj->scale.z = 0.099999994f;
        thunk_math_mat_get_translate(
            (Joint *)&g_players[owner->slot].mats[g_players[owner->slot].power_form].m33,
            &obj->pos);
        obj_part_set_model(obj->part, &g_spr_bank_player_fx[owner->slot], 1);
        obj->part->active = 1;
        obj->part->flags = DRAW_POS_ROT_SCALE | DRAW_BILLBOARD;
        obj->part->scale.x = obj->scale.x;
        obj->part->scale.y = obj->scale.y;
        obj->part->scale.z = obj->scale.z;
        obj->owner = (Player *)owner;
        obj->hit_a = 1;
        obj->hit_b = 1;
        obj_set_record_char((GameObject *)obj, 0x70);
    }
}

/* Grows the billboard to full size while it cycles through eight models, five frames each. It ends
   when the owner's attack ends or moves past step 1. */
void fx_update_24(Obj *obj)
{
    if (!obj->owner) {
        obj_destroy((GameObject *)obj);
        return;
    }
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 4;
        obj->count_a = 0;
    case 1:
        if (obj->scale.z < 1.0f) {
            obj->scale.z += 0.01f;
        }
        obj->scale.x = obj->scale.y = obj->scale.z;
        obj->part->scale.x = obj->scale.x;
        obj->part->scale.y = obj->scale.y;
        obj->part->scale.z = obj->scale.z;
        if (--obj->timer < 0) {
            obj->timer = 4;
            if (++obj->count_a > 7) {
                obj->count_a = 0;
            }
            obj_part_set_model(obj->part, &g_spr_bank_player_fx[obj->slot], (char)obj->count_a + 1);
            obj->part->active = 1;
            obj->part->flags = DRAW_POS_ROT_SCALE | DRAW_BILLBOARD;
            obj->part->scale.x = obj->scale.x;
            obj->part->scale.y = obj->scale.y;
            obj->part->scale.z = obj->scale.z;
        }
        if (!obj->owner->attack_kind || obj->owner->step > 1) {
            obj->state++;
        }
        break;
    default:
        obj_destroy((GameObject *)obj);
        break;
    }
}
