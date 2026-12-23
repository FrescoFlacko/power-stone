/* @unit 0c0419a8-0c041e14 -extra=a=400 */
#include "game/globals.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
typedef struct {
    char p000[3];
    signed char id; /* 0x0003 */
    char p004[5];
    signed char sub; /* 0x0009 */
    signed char step; /* 0x000A */
    char p00b[0x20 - 0x00B];
    Vec3 pos; /* 0x0020 */
    Rot3 rot; /* 0x002C */
    char p038[0x300 - 0x038];
    Joint mats[8][20]; /* 0x0300 */
    char p7100[0x71A4 - 0x300 - 8 * 20 * 0xB0];
    signed char f71a4; /* 0x71A4 */
    unsigned char f71a5;
    char p71a6[0x71BA - 0x71A6];
    signed char state_id; /* 0x71BA */
    char p71bb[0x71DD - 0x71BB];
    signed char f71dd; /* 0x71DD */
    char p71de[0x71F1 - 0x71DE];
    signed char form; /* 0x71F1 */
    char p71f2[0x72D0 - 0x71F2];
} Pl;
#define PLAYER(n) (&((Pl *)g_players)[n])
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*24))
typedef struct {
    char p0[0xF60];
    char ff60[0x47C0 - 0xF60];
    char f47c0[4];
} ObjX;
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void math_mat_transform_point(Vec3 *v, Joint *m);
extern void fx_tick_state11_accent(GameObject *o);

void fx_spawn_state11_accent(GameObject *owner, signed char kind)
{
    GameObject *o;
    ObjPart *p;

    if ((o = obj_create(5, 1, 1, 0)) == 0) {
        return;
    }
    o->active = 1;
    o->slot = owner->slot;
    o->visible = 1;
    o->prio = 25;
    o->update = fx_tick_state11_accent;
    o->kind = kind;
    o->owner = owner;
    o->pos = k_fx_spawn_state11_accent_pos;
    o->scale = k_fx_spawn_state11_accent_scale;
    o->rot = k_fx_spawn_state11_accent_rot;
    o->alpha = 1.0f;
    o->tint = k_fx_spawn_state11_accent_scale;
    p = o->part[0];
    p->active = 1;
    p->flags = 15;
    obj_part_set_model(p, SPR(o->slot), k_boss_accent_models[kind]);
    switch (kind) {
    case 0:
        o->flags = 0x41F;
        o->attach_mtx = (void *)((int)((ObjX *)owner)->f47c0);
        o->pos.z = 110.0f;
        break;
    case 1:
        o->flags = 0x41F;
        o->attach_mtx = (void *)((int)((ObjX *)owner)->ff60);
        o->rot.x = -10922;
        break;
    case 2:
        o->flags = 0x21F;
        o->attach_mtx = 0;
        o->pos = owner->pos;
        o->pos.x += math_sin_angle16(owner->rot.y) * 300.0f;
        o->pos.z += math_cos_angle16(owner->rot.y) * 300.0f;
        break;
    case 3:
        o->flags = 0x41F;
        o->attach_mtx = 0;
        o->scale.y = 0.0f;
        break;
    }
}

void fx_tick_state11_accent_grow(GameObject *o)
{
    if (((Pl *)o->owner)->state_id != 11) {
        o->state = 3;
    }
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 5;
    case 1:
        o->scale.x += 0.19999999f;
        o->scale.y += 0.19999999f;
        if (--o->timer == 0) {
            o->state++;
        }
        break;
    case 2:
        o->scale.x += 0.19999999f;
        o->scale.y += 0.19999999f;
        if ((o->alpha -= 0.19999999f) <= 0.0f) {
            o->state++;
        }
        break;
    case 3:
        obj_destroy(o);
        break;
    }
}

void fx_tick_state11_accent_hold(GameObject *o)
{
    if (((Pl *)o->owner)->state_id != 11) {
        o->state = 3;
    }
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 20;
        break;
    case 1:
        if (--o->timer == 0) {
            o->state++;
        }
        break;
    case 2:
        if ((o->alpha -= 0.099999994f) <= 0.0f) {
            o->state++;
        }
        break;
    case 3:
        obj_destroy(o);
        break;
    }
}

void fx_tick_state11_accent_stretch(GameObject *o)
{
    if (((Pl *)o->owner)->state_id != 11) {
        o->state = 3;
    }
    switch (o->state) {
    case 0:
        o->state++;
        o->scale.y = 0.0f;
        o->vel.y = 0.39999998f;
        o->vel.x = -(o->vel.y / 15.0f);
        o->timer = 8;
        break;
    case 1:
        o->scale.y += o->vel.y;
        o->vel.y += o->vel.x;
        if (--o->timer == 0) {
            o->state++;
        }
        break;
    case 2:
        o->scale.y += o->vel.y;
        o->tint.x -= 0.125f;
        o->tint.y -= 0.125f;
        if ((o->tint.z -= 0.125f) <= 0.0f) {
            o->state++;
        }
        break;
    case 3:
        obj_destroy(o);
        break;
    }
}

void fx_tick_state11_accent_follow(GameObject *o)
{
    if (((Pl *)o->owner)->state_id != 11) {
        o->state = 3;
    }
    o->rot = o->owner->rot;
    o->pos.x = 0.0f;
    o->pos.y = -30.0f;
    o->pos.z = 50.0f;
    math_mat_transform_point(&o->pos, (Joint *)((char *)o->owner + 0xF60));
    o->scale.y += 0.049999997f;
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 20;
    case 1:
        if (--o->timer == 0) {
            o->state++;
        }
        break;
    case 2:
        if ((o->alpha -= 0.099999994f) <= 0.0f) {
            o->state++;
        }
        break;
    case 3:
        obj_destroy(o);
        break;
    }
}

void fx_tick_state11_accent(GameObject *o)
{
    switch (o->kind) {
    case 0:
        fx_tick_state11_accent_grow(o);
        break;
    case 1:
        fx_tick_state11_accent_hold(o);
        break;
    case 2:
        fx_tick_state11_accent_stretch(o);
        break;
    case 3:
        fx_tick_state11_accent_follow(o);
        break;
    }
}
