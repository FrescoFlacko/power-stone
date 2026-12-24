/* @unit 0c03d60c-0c03d8b0 -macsave=1 -extra=a=400 */
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

typedef struct Obj Obj;
struct Obj {
    unsigned char active, visible, f2;
    signed char id;
    signed char kind;
    unsigned char prio;
    short flags;
    signed char phase, sub, step, step2, fc;
    char p0d[0x10 - 0x0D];
    void (*update)(Obj *);
    char p14[0x1C - 0x14];
    Obj *owner;
    Vec3 pos;
    Rot3 rot;
    Vec3 vel;
    Vec3 acc;
    Vec3 scale;
    float alpha;
    char p60[0x6C - 0x60];
    char f6c[0xEC - 0x6C];
    short timer, fee, ff0, ff2;
    char pf4[0x101 - 0xF4];
    signed char f101, f102, f103, f104, f105, f106, f107, f108;
    char p109[0x118 - 0x109];
    int f118;
    char p11c[0x2D4 - 0x11C];
    float ground;
    signed char f2d8;
    signed char f2d9, f2da;
    char p2db;
    signed char nparts;
    char p2dd[0x2E0 - 0x2DD];
    ObjPart *part[10];
};
typedef struct {
    Obj o;
    int work;
    float f30c;
} Rope;
extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
void fx_tick_kraken_spinners(Obj *o);

/* Spawns two spinning models on Kraken's chain; k is how many tenths along the chain they sit. */
void fx_spawn_kraken_spinners(Obj *owner, char k)
{
    Obj *obj;
    signed char i;

    if ((obj = (Obj *)obj_create(OBJ_CLASS_FX, 1, 2, 0)) != 0) {
        obj->active = 1;
        obj->id = owner->id;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_kraken_spinners;
        obj->owner = owner;
        obj->kind = k;
        thunk_math_mat_get_translate(&PLAYER(owner->id)->body[PLAYER(owner->id)->power_form][8],
                                     &obj->pos);
        obj->rot.x += -ANGLE_90;
        obj->rot.y = owner->rot.y;
        for (i = 0; i < 2; i++) {
            obj->part[i]->active = 1;
            obj->part[i]->flags = DRAW_POS_ROT;
            obj_part_set_model(
                obj->part[i],
                ((char *)g_spr_bank_player_fx) + (signed char)(owner->id * SPR_BANK_SIZE), i + 2);
        }
    }
}

/* Spins the two models against each other, keeps them at their place between Kraken's joint 8 and
   the chain's end, and stretches them with the chain's speed. They end with the chain or after 600
   frames. */
void fx_tick_kraken_spinners(Obj *obj)
{
    Obj *owner = obj->owner;
    Vec3 *chain_vel = (Vec3 *)&((Rope *)owner)->work;
    Obj *fighter = owner->owner;
    Vec3 joint_pos, to_joint;

    obj->part[0]->rot.y += -30037;
    obj->part[1]->rot.y += 30947;
    if (owner->phase == 2) {
        obj->visible = 0;
        obj->phase = 2;
        obj->sub = obj->step = obj->step2 = 0;
    }
    switch (obj->phase) {
    case 0:
        obj->phase++;
        obj->timer = 600;
        obj->scale.x = 1.0f;
        obj->scale.z = 1.0f;
    case 1:
        obj->scale.y = _builtin_fabsf(chain_vel->y) / 10.0f / 100.0f;
        thunk_math_mat_get_translate(&PLAYER(fighter->id)->body[PLAYER(fighter->id)->power_form][8],
                                     &joint_pos);
        to_joint.x = owner->pos.x - joint_pos.x;
        to_joint.y = owner->pos.y - joint_pos.y;
        to_joint.z = owner->pos.z - joint_pos.z;
        obj->pos.x = joint_pos.x + to_joint.x / 10.0f * (float)obj->kind;
        obj->pos.y = joint_pos.y + to_joint.y / 10.0f * (float)obj->kind;
        obj->pos.z = joint_pos.z + to_joint.z / 10.0f * (float)obj->kind;
        if (--obj->timer == 0) {
            obj->phase++;
            obj->visible = 0;
        }
        break;
    case 2:
        obj->phase++;
    default:
        obj_destroy((GameObject *)obj);
        break;
    }
}
