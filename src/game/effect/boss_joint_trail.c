/* @unit 0c0419a8-0c041e14 -extra=a=400 */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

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
#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*SPR_BANK_SIZE))
typedef struct {
    char p0[0xF60];
    char body18_mtx[0x47C0 - 0xF60];
    char hand_r_mtx[4];
} ObjX;
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void math_mat_transform_point(Vec3 *v, Joint *m);
extern void fx_tick_state11_accent(GameObject *o);

/* Spawns one of four short accent effects of attack state 11 */
void fx_spawn_state11_accent(GameObject *owner, signed char kind)
{
    GameObject *obj;
    ObjPart *part;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) == 0) {
        return;
    }
    obj->active = 1;
    obj->slot = owner->slot;
    obj->visible = 1;
    obj->prio = LIGHTS_DEFAULT;
    obj->update = fx_tick_state11_accent;
    obj->kind = kind;
    obj->owner = owner;
    obj->pos = k_fx_spawn_state11_accent_pos;
    obj->scale = k_fx_spawn_state11_accent_scale;
    obj->rot = k_fx_spawn_state11_accent_rot;
    obj->alpha = 1.0f;
    obj->tint = k_fx_spawn_state11_accent_scale;
    part = obj->part[0];
    part->active = 1;
    part->flags = DRAW_POS_ROT;
    obj_part_set_model(part, SPR(obj->slot), k_boss_accent_models[kind]);
    switch (kind) {
    case 0:
        obj->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        obj->attach_mtx = (void *)((int)((ObjX *)owner)->hand_r_mtx);
        obj->pos.z = 110.0f;
        break;
    case 1:
        obj->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        obj->attach_mtx = (void *)((int)((ObjX *)owner)->body18_mtx);
        obj->rot.x = -10922;
        break;
    case 2:
        obj->flags = DRAW_POS_ROT_SCALE | DRAW_TINT;
        obj->attach_mtx = 0;
        obj->pos = owner->pos;
        obj->pos.x += math_sin_angle16(owner->rot.y) * 300.0f;
        obj->pos.z += math_cos_angle16(owner->rot.y) * 300.0f;
        break;
    case 3:
        obj->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        obj->attach_mtx = 0;
        obj->scale.y = 0.0f;
        break;
    }
}

/* Accent kind 0: grows and fades */
void fx_tick_state11_accent_grow(GameObject *obj)
{
    if (((Pl *)obj->owner)->state_id != PL_STATE_SPECIAL) {
        obj->state = 3;
    }
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 5;
    case 1:
        obj->scale.x += 0.19999999f;
        obj->scale.y += 0.19999999f;
        if (--obj->timer == 0) {
            obj->state++;
        }
        break;
    case 2:
        obj->scale.x += 0.19999999f;
        obj->scale.y += 0.19999999f;
        if ((obj->alpha -= 0.19999999f) <= 0.0f) {
            obj->state++;
        }
        break;
    case 3:
        obj_destroy(obj);
        break;
    }
}

/* Accent kind 1: holds and fades */
void fx_tick_state11_accent_hold(GameObject *obj)
{
    if (((Pl *)obj->owner)->state_id != PL_STATE_SPECIAL) {
        obj->state = 3;
    }
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 20;
        break;
    case 1:
        if (--obj->timer == 0) {
            obj->state++;
        }
        break;
    case 2:
        if ((obj->alpha -= 0.099999994f) <= 0.0f) {
            obj->state++;
        }
        break;
    case 3:
        obj_destroy(obj);
        break;
    }
}

/* Accent kind 2: stretches upward and darkens */
void fx_tick_state11_accent_stretch(GameObject *obj)
{
    if (((Pl *)obj->owner)->state_id != PL_STATE_SPECIAL) {
        obj->state = 3;
    }
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->scale.y = 0.0f;
        obj->vel.y = 0.39999998f;
        obj->vel.x = -(obj->vel.y / 15.0f);
        obj->timer = 8;
        break;
    case 1:
        obj->scale.y += obj->vel.y;
        obj->vel.y += obj->vel.x;
        if (--obj->timer == 0) {
            obj->state++;
        }
        break;
    case 2:
        obj->scale.y += obj->vel.y;
        obj->tint.x -= 0.125f;
        obj->tint.y -= 0.125f;
        if ((obj->tint.z -= 0.125f) <= 0.0f) {
            obj->state++;
        }
        break;
    case 3:
        obj_destroy(obj);
        break;
    }
}

/* Accent kind 3: follows a fighter part and stretches */
void fx_tick_state11_accent_follow(GameObject *obj)
{
    if (((Pl *)obj->owner)->state_id != PL_STATE_SPECIAL) {
        obj->state = 3;
    }
    obj->rot = obj->owner->rot;
    obj->pos.x = 0.0f;
    obj->pos.y = -30.0f;
    obj->pos.z = 50.0f;
    math_mat_transform_point(&obj->pos, (Joint *)((char *)obj->owner + 0xF60));
    obj->scale.y += 0.049999997f;
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 20;
    case 1:
        if (--obj->timer == 0) {
            obj->state++;
        }
        break;
    case 2:
        if ((obj->alpha -= 0.099999994f) <= 0.0f) {
            obj->state++;
        }
        break;
    case 3:
        obj_destroy(obj);
        break;
    }
}

/* Runs the accent effect by its kind */
void fx_tick_state11_accent(GameObject *obj)
{
    switch (obj->kind) {
    case 0:
        fx_tick_state11_accent_grow(obj);
        break;
    case 1:
        fx_tick_state11_accent_hold(obj);
        break;
    case 2:
        fx_tick_state11_accent_stretch(obj);
        break;
    case 3:
        fx_tick_state11_accent_follow(obj);
        break;
    }
}
