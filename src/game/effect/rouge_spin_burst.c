/* @unit 0c03c1ec-0c03c5c0 -extra=a=400 */

#define OWN_g_res_kyoutsuu
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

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
    char pad5c[0xec - 0x5c];
    short timer, count_a, count_b, count_c;
    char padf4[0x2e0 - 0xf4];
    ObjPart *part[10];
    int rec;
    char pad30c[0x71bd - 0x30c];
    signed char recv_attack_id;
};

extern void *g_res_kyoutsuu;

void fx_tick_rouge_spin_sparks(Obj *o);
void fx_tick_rouge_spin_burst(Obj *o);

void fx_spawn_rouge_spin_sparks(Obj *owner, int unused_a, int unused_b, int kind)
{
    Obj *obj;
    int i;

    if ((obj = (Obj *)obj_create(OBJ_CLASS_FX, 1, 10, 0)) != 0) {
        obj->active = 1;
        obj->id = owner->id;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_rouge_spin_sparks;
        obj->kind = kind;
        obj->rot = owner->rot;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->owner = owner;
        for (i = 0; i < 10; i++) {
            obj_part_set_model(obj->part[i], &g_res_kyoutsuu, 33);
            obj->part[i]->flags = DRAW_ROT_Z | DRAW_SCALE | DRAW_BILLBOARD | DRAW_TINT | DRAW_ALPHA;
            obj->part[i]->active = 1;
            obj->part[i]->scale.x = obj->part[i]->scale.y = obj->part[i]->scale.z = 1.0f;
            obj->part[i]->rot.z = ((unsigned int)(math_rand_float() * RAND_SPAN) % 16) * 0x1000;
        }
    }
}

/* Advances the 8-frame flipbook of this effect */
void fx_anim_flipbook_rouge_spin_sparks(Obj *obj)
{
    Work1 *anim = (Work1 *)&obj->rec;

    if (--anim->cnt < 0) {
        anim->cnt = 2;
        if (++anim->frame > 7) {
            anim->frame = 0;
        }
        obj_part_change_model(
            obj->part[0], ((char *)g_spr_bank_player_fx) + (signed char)(obj->id * SPR_BANK_SIZE),
            anim->frame + 33);
    }
}

void fx_tick_rouge_spin_sparks(Obj *obj)
{
    switch (obj->phase) {
    case 0:
        obj->phase++;
        obj->timer = 10;
    case 1:
        fx_anim_flipbook_rouge_spin_sparks(obj);
        if (--obj->timer < 0) {
            obj->phase++;
        }
        break;
    default:
        obj_destroy((GameObject *)obj);
        break;
    }
}

void fx_spawn_rouge_spin_burst(Obj *owner, int kind)
{
    Obj *obj;

    if ((obj = (Obj *)obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->id = owner->id;
        obj->visible = 0;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHT_STEADY;
        obj->update = fx_tick_rouge_spin_burst;
        obj->kind = kind;
        obj->rot = owner->rot;
        obj->scale.x = obj->scale.y = obj->scale.z = 0.5f;
        obj->pos = owner->pos;
        obj->owner = owner;
        obj_part_set_model(
            obj->part[0], ((char *)g_spr_bank_player_fx) + (signed char)(owner->id * SPR_BANK_SIZE),
            37);
        obj->part[0]->flags = DRAW_SCALE;
        obj->part[0]->active = 1;
        obj->part[0]->scale.x = obj->part[0]->scale.y = obj->part[0]->scale.z = 1.0f;
    }
}

void fx_tick_rouge_spin_burst(Obj *obj)
{
    Obj *owner = obj->owner;
    Work2 *work;

    if (!owner) {
        obj_destroy((GameObject *)obj);
        return;
    }
    obj->visible = owner->visible;
    work = (Work2 *)&obj->rec;
    switch (obj->phase) {
    case 0:
        obj->phase++;
        obj->sub = 0;
        obj->timer = 400;
        obj->count_a = 0;
        obj->count_b = 0;
        obj->count_c = 0;
        obj->rot.y = g_cam_records[0].yaw[1];
        work->rot_y = obj->rot.y;
    case 1:
        if (--obj->timer == 0 || owner->owner->recv_attack_id == 53) {
            obj->phase++;
        }
        switch (obj->sub) {
        case 0:
            obj->sub++;
            obj->count_a = 7;
            snd_play_char_voice((Fighter *)owner, 53);
        case 1:
            if (--obj->count_a == 0) {
                obj->sub++;
                obj->count_b = 0;
                snd_play_char_voice((Fighter *)owner, 53);
            }
            break;
        default:
            obj->rot.y += 0x1111;
            obj->rot.y &= ANGLE_MASK;
            if (++obj->count_b == 15) {
                obj->sub--;
                obj->count_a = 7;
            }
            break;
        }
        break;
    default:
        obj_destroy((GameObject *)obj);
        break;
    }
}
