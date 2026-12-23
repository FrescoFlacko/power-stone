/* @unit 0c037848-0c037ab8 -macsave=1 -extra=a=400 */

#define OWN_g_players
#define OWN_obj_part_set_model
#include "game/globals.h"
#include "game/protos.h"

typedef struct Obj Obj;
struct Obj {
    unsigned char f0;
    unsigned char f1;
    unsigned char f2;
    signed char id;
    signed char f4;
    unsigned char f5;
    short f6;
    signed char phase;
    char pad09[0x10 - 9];
    void (*update)(Obj *);
    char pad14[0x1C - 0x14];
    Obj *owner;
    Vec3 pos;
    Rot3 rot;
    char pad38[0xEC - 0x38];
    short timer;
    char padee[0xF2 - 0xEE];
    short ff2;
    char padf4[0x2E0 - 0xF4];
    ObjPart *part[2];
    char pad2e8[0x71BA - 0x2E8];
    signed char f71ba;
};

typedef struct {
    char p0[0x300];
    Joint mats[8][20];
    char pad[0x71F1 - 0x300 - 8 * 20 * 0xB0];
    signed char f71f1;
} Pl;

extern char g_players[];
#define PLAYER(n) ((Pl *)(g_players + (unsigned short)((n)*0x72D0)))
extern void obj_part_set_model(ObjPart *, void *, char);

void obj_tick_wt_joint_hit_ring(Obj *o);

void obj_spawn_wt_joint_hit_ring(Obj *owner)
{
    Obj *o;
    int i;

    if ((o = (Obj *)obj_create(1, 1, 2, 0)) != 0) {
        o->f0 = 1;
        o->f1 = 1;
        o->id = owner->id;
        o->update = obj_tick_wt_joint_hit_ring;
        o->owner = owner;
        o->f6 = 15;
        o->f5 = 25;
        o->pos.x = owner->pos.x;
        o->pos.y = owner->pos.y;
        o->pos.z = owner->pos.z;
        o->rot.x = owner->rot.x;
        o->rot.y = owner->rot.y;
        o->rot.z = owner->rot.z;
        for (i = 0; i < 2; i++) {
            obj_part_set_model(
                o->part[i], ((char *)g_spr_bank_player_fx) + (signed char)(owner->id * 24), i + 20);
            o->part[i]->active = 1;
            o->part[i]->flags = 31;
            o->part[i]->scale.x = 0.0f;
            o->part[i]->scale.y = 0.0f;
            o->part[i]->scale.z = 0.0f;
        }
    }
}

void obj_tick_wt_joint_hit_ring(Obj *o)
{
    Vec3 v;

    if (game_should_end_effects()) {
        o->phase = 4;
    }
    switch (o->phase) {
    case 0:
        o->phase++;
        break;
    case 1:
        thunk_math_mat_get_translate(&PLAYER(o->owner->id)->mats[PLAYER(o->owner->id)->f71f1][4],
                                     &v);
        o->pos.x = v.x;
        o->pos.y = v.y;
        o->pos.z = v.z;
        o->part[0]->scale.x = 1.0f;
        o->part[0]->scale.y = 1.0f;
        o->part[0]->scale.z = 1.0f;
        o->part[1]->scale.x = 1.0f;
        o->part[1]->scale.y = 1.0f;
        o->part[1]->scale.z = 0.0f;
        o->timer = 18;
        o->phase++;
        break;
    case 2:
        if (--o->timer == 0 || o->owner->ff2 == 1 || o->owner->f71ba != 11) {
            o->phase++;
            return;
        }
        thunk_math_mat_get_translate(&PLAYER(o->owner->id)->mats[PLAYER(o->owner->id)->f71f1][4],
                                     &v);
        o->pos.x = v.x;
        o->pos.z = v.z;
        o->part[1]->scale.z += 0.5f;
        break;
    case 3:
        obj_destroy((GameObject *)o);
        break;
    case 4:
        obj_destroy((GameObject *)o);
        break;
    default:
        break;
    }
}
