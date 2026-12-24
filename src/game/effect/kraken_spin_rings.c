/* @unit 0c03d254-0c03d60c -macsave=1 -extra=a=400 */

#define OWN_g_players
#define OWN_obj_part_set_model
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    signed char dur;
    signed char part;
    unsigned char cmd;
    signed char next;
} AnimFrame;

typedef struct Obj Obj;

typedef struct {
    Obj *a;
    Obj *b;
    Obj *c;
} Sub72BC;

typedef struct {
    signed char active;
} Work308;
struct Obj {
    unsigned char active, visible, f2;
    signed char id;
    signed char kind;
    unsigned char prio;
    short flags;
    signed char phase, sub, fa, fb;
    char pad0c[4];
    void (*update)(Obj *);
    char pad14[0x1c - 0x14];
    Obj *owner;
    Vec3 pos;
    Rot3 rot;
    Vec3 vel;
    Vec3 acc;
    Vec3 scale;
    float alpha;
    Vec3 rgb;
    char pad6c[0xec - 0x6c];
    short timer, fee, count_b, count_c;
    char padf4[0x2dc - 0xf4];
    signed char nparts;
    char pad2dd[3];
    ObjPart *part[2];
    char pad2e8[0x308 - 0x2e8];
    signed char work;
    char pad309[0x72bc - 0x309];
    Sub72BC f72bc;
};

typedef struct {
    char p0[0x300];
    Joint mats[8][20];
    char pad[0x71F1 - 0x300 - 8 * 20 * 0xB0];
    signed char power_form;
} Pl;

extern char g_players[];
#define PLAYER(n) ((Pl *)(g_players + (unsigned short)((n)*0x72D0)))
extern AnimFrame k_kraken_ring_frames[];
extern void obj_part_set_model(ObjPart *, void *, char);

void fx_tick_kraken_spin_rings(Obj *o);

void fx_spawn_kraken_spin_rings(Obj *owner, char kind)
{
    Obj *obj;
    signed char i;

    if ((obj = (Obj *)obj_create(OBJ_CLASS_FX, 1, 2, 0)) != 0) {
        obj->active = 1;
        obj->id = owner->id;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_kraken_spin_rings;
        obj->owner = owner;
        obj->kind = kind;
        for (i = 0; i < 2; i++) {
            obj->part[i]->active = 0;
            obj->part[i]->flags = DRAW_POS_ROT;
            obj_part_set_model(
                obj->part[i],
                ((char *)g_spr_bank_player_fx) + (signed char)(owner->id * SPR_BANK_SIZE), i);
        }
    }
}

/* Shows the part of one animation frame and hides the others */
void fx_part_anim_set_frame(Obj *obj, AnimFrame *anim, short idx)
{
    int i;

    for (i = 0; i < obj->nparts; i++) {
        obj->part[i]->active = 0;
    }
    obj->count_c = anim[idx].dur;
    obj->part[anim[idx].part]->active = 1;
    obj->count_b = idx;
}

/* Advances a part animation table with loop command */
void fx_part_anim_tick(Obj *obj, AnimFrame *anim)
{
    if (--obj->count_c == 0) {
        if (anim[obj->count_b].cmd == 0xFF) {
            obj->count_b = anim[obj->count_b].next;
        } else {
            obj->count_b++;
        }
        fx_part_anim_set_frame(obj, anim, obj->count_b);
    }
}

/* Plays the ring at one end of Kraken's chain: kind 0 follows his joint 8 and other kinds follow
   the chain's end. The ring opens, settles to its normal size, and when the chain ends or 300
   frames are up it flattens and darkens over four frames. */
void fx_tick_kraken_spin_rings(Obj *obj)
{
    int i;
    Obj *owner;
    Work308 *work;

    switch (obj->phase) {
    case 0:
        obj->phase++;
        obj->timer = 300;
        if (obj->kind == 0) {
            owner = obj->owner;
            obj->rot.x += -ANGLE_90;
            obj->rot.y = owner->rot.y;
            for (i = 0; i < 2; i++) {
                obj->part[i]->pos.y = 10.0f;
            }
        } else {
            owner = obj->owner;
            obj->rot.x += ANGLE_90;
            obj->rot.y = owner->rot.y;
        }
        fx_part_anim_set_frame(obj, k_kraken_ring_frames, 0);
        obj->scale.x = 1.0f;
        obj->scale.y = 0.099999994f;
        obj->scale.z = 1.0f;
    case 1:
        obj->timer--;
        fx_part_anim_tick(obj, k_kraken_ring_frames);
        if (obj->kind == 0) {
            Sub72BC *sub;
            owner = obj->owner;
            thunk_math_mat_get_translate(&PLAYER(owner->id)->mats[PLAYER(owner->id)->power_form][8],
                                         &obj->pos);
            sub = &owner->f72bc;
            owner = sub->c;
        } else {
            owner = obj->owner;
            obj->pos = owner->pos;
        }
        work = (Work308 *)&owner->work;
        if (obj->timer == 0 || work->active == 0) {
            obj->phase++;
            obj->sub = 0;
            break;
        }
        switch (obj->sub) {
        case 0:
            if (obj->timer == 299) {
                obj->sub++;
                obj->scale.x = obj->scale.y = obj->scale.z = 2.0f;
            }
            break;
        case 1:
            obj->scale.x += -0.099999994f;
            obj->scale.y += -0.099999994f;
            obj->scale.z += -0.099999994f;
            if (obj->timer == 289) {
                obj->sub++;
                obj->scale.x = 1.0f;
                obj->scale.y = 1.0f;
                obj->scale.z = 1.0f;
            }
            break;
        }
        break;
    case 2:
        switch (obj->sub) {
        case 0:
            obj->timer = 4;
            fx_part_anim_set_frame(obj, k_kraken_ring_frames, 1);
            obj->scale.x = 2.0f;
            obj->scale.y = 0.099999994f;
            obj->scale.z = 2.0f;
            obj->flags = DRAW_TINT;
            obj->rgb.x = 1.0f;
            obj->rgb.y = 1.0f;
            obj->rgb.z = 1.0f;
            obj->sub++;
        case 1:
            obj->rgb.x += -0.25f;
            obj->rgb.y += -0.25f;
            obj->rgb.z += -0.25f;
            if (--obj->timer == 0) {
                obj->phase++;
                obj->rgb.x = 0.0f;
                obj->rgb.y = 0.0f;
                obj->rgb.z = 0.0f;
            }
            break;
        }
        break;
    default:
        obj_destroy((GameObject *)obj);
        break;
    }
}
