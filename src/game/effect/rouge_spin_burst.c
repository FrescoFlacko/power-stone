/* @unit 0c03c1ec-0c03c5c0 -extra=a=400 */

#define OWN_g_res_kyoutsuu
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    signed char cnt;
    signed char frame;
} Work1;

typedef struct {
    int rot_y;
} Work2;

typedef struct Obj Obj;
struct Obj {
    unsigned char active, visible, f2;
    signed char id;
    signed char kind;
    unsigned char prio;
    unsigned short flags;
    signed char phase, f9, fa, fb;
    char pad0c[4];
    void (*update)(Obj *);
    char pad14[0x1c - 0x14];
    Obj *owner;
    Vec3 pos;
    Rot3 rot;
    Vec3 vel;
    Vec3 acc;
    Vec3 scale;
    char pad5c[0xec - 0x5c];
    short fec, fee, ff0, ff2;
    char padf4[0x2e0 - 0xf4];
    ObjPart *part[10];
    int f308;
    char pad30c[0x71bd - 0x30c];
    signed char f71bd;
};

extern void *g_res_kyoutsuu;

void fx_tick_rouge_spin_sparks(Obj *o);
void fx_tick_rouge_spin_burst(Obj *o);

void fx_spawn_rouge_spin_sparks(Obj *owner, int a5, int a6, int kind)
{
    Obj *o;
    int i;

    if ((o = (Obj *)obj_create(5, 1, 10, 0)) != 0) {
        o->active = 1;
        o->id = owner->id;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        o->update = fx_tick_rouge_spin_sparks;
        o->kind = kind;
        o->rot = owner->rot;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->owner = owner;
        for (i = 0; i < 10; i++) {
            obj_part_set_model(o->part[i], &g_res_kyoutsuu, 33);
            o->part[i]->flags = 0x638;
            o->part[i]->active = 1;
            o->part[i]->scale.x = o->part[i]->scale.y = o->part[i]->scale.z = 1.0f;
            o->part[i]->rot.z = ((unsigned int)(math_rand_float() * 255.0f) % 16) * 0x1000;
        }
    }
}

void fx_anim_flipbook_rouge_spin_sparks(Obj *o)
{
    Work1 *w = (Work1 *)&o->f308;

    if (--w->cnt < 0) {
        w->cnt = 2;
        if (++w->frame > 7) {
            w->frame = 0;
        }
        obj_part_change_model(o->part[0], ((char *)g_spr_bank_player_fx) + (signed char)(o->id * 24),
                     w->frame + 33);
    }
}

void fx_tick_rouge_spin_sparks(Obj *o)
{
    switch (o->phase) {
    case 0:
        o->phase++;
        o->fec = 10;
    case 1:
        fx_anim_flipbook_rouge_spin_sparks(o);
        if (--o->fec < 0) {
            o->phase++;
        }
        break;
    default:
        obj_destroy((GameObject *)o);
        break;
    }
}

void fx_spawn_rouge_spin_burst(Obj *owner, int kind)
{
    Obj *o;

    if ((o = (Obj *)obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->id = owner->id;
        o->visible = 0;
        o->flags = 31;
        o->prio = 32;
        o->update = fx_tick_rouge_spin_burst;
        o->kind = kind;
        o->rot = owner->rot;
        o->scale.x = o->scale.y = o->scale.z = 0.5f;
        o->pos = owner->pos;
        o->owner = owner;
        obj_part_set_model(o->part[0],
                           ((char *)g_spr_bank_player_fx) + (signed char)(owner->id * 24), 37);
        o->part[0]->flags = 16;
        o->part[0]->active = 1;
        o->part[0]->scale.x = o->part[0]->scale.y = o->part[0]->scale.z = 1.0f;
    }
}

void fx_tick_rouge_spin_burst(Obj *o)
{
    Obj *owner = o->owner;
    Work2 *w;

    if (!owner) {
        obj_destroy((GameObject *)o);
        return;
    }
    o->visible = owner->visible;
    w = (Work2 *)&o->f308;
    switch (o->phase) {
    case 0:
        o->phase++;
        o->f9 = 0;
        o->fec = 400;
        o->fee = 0;
        o->ff0 = 0;
        o->ff2 = 0;
        o->rot.y = g_cam_records[0].yaw[1];
        w->rot_y = o->rot.y;
    case 1:
        if (--o->fec == 0 || owner->owner->f71bd == 53) {
            o->phase++;
        }
        switch (o->f9) {
        case 0:
            o->f9++;
            o->fee = 7;
            snd_play_char_voice((Fighter *)owner, 53);
        case 1:
            if (--o->fee == 0) {
                o->f9++;
                o->ff0 = 0;
                snd_play_char_voice((Fighter *)owner, 53);
            }
            break;
        default:
            o->rot.y += 0x1111;
            o->rot.y &= 0xFFFF;
            if (++o->ff0 == 15) {
                o->f9--;
                o->fee = 7;
            }
            break;
        }
        break;
    default:
        obj_destroy((GameObject *)o);
        break;
    }
}
