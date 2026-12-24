/* @unit 0c0c209c-0c0c2a20 -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern ResModel g_spr_bank_player_fx[2];
extern GameObject *obj_create(int, int, int, int);
extern void obj_destroy(GameObject *);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void obj_part_change_model(ObjPart *, void *, int);
extern void obj_set_record_char(GameObject *, int);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern void snd_play_side_se(int, int);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void fx_spawn_rouge_shot_afterglow(GameObject *, int);

void fx_spawn_28(GameObject *owner, signed char kind);
void fx_update_27(GameObject *o);
void fx_update_28(GameObject *o);

/* Effect 26: steps the eight-frame sprite every five frames */
void fx26_step_sprite(GameObject *obj)
{
    if (--obj->count_b < 0) {
        obj->count_b = 4;
        if (++obj->count_c > 7)
            obj->count_c = 0;
        obj_part_change_model(obj->part[0], &g_spr_bank_player_fx[obj->slot],
                              (signed char)obj->count_c + 1);
    }
}

/* Effect 26: steps the eight-frame sprite every four frames */
void fx26_step_sprite_fast(GameObject *obj)
{
    if (--obj->count_b < 0) {
        obj->count_b = 3;
        if (++obj->count_c > 7)
            obj->count_c = 0;
        obj_part_change_model(obj->part[0], &g_spr_bank_player_fx[obj->slot],
                              (signed char)obj->count_c + 1);
    }
}

/* Runs a falling flame: it grows as it drops, and where it lands it sends two smaller flames (shot
   28) to the sides. After 60 frames it stops hitting and shrinks away. */
void fx_update_26(GameObject *obj)
{
    if (!obj->owner) {
        obj_destroy(obj);
        return;
    }
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->sub = 0;
        obj->timer = 60;
        obj->acc.y = -1.0f;
        obj->vel.y = 0.0f;
    case 1:
        fx26_step_sprite(obj);
        switch (obj->sub) {
        case 0:
            if (obj->ground_contact > 0.0f) {
                obj->sub++;
                obj->vel.y = 0.0f;
                obj->acc.y = 0.0f;
                fx_spawn_28(obj, 0);
                fx_spawn_28(obj, 1);
                obj->hit_on[2] = 1;
                snd_play_side_se(obj->slot, 31);
            } else {
                obj->acc.y = -1.0f;
            }
            break;
        case 1:
            break;
        }
        obj->scale.x += 0.099999994f;
        if (obj->scale.x > 2.0f)
            obj->scale.x = 2.0f;
        obj->scale.y = obj->scale.z = obj->scale.x;
        obj->part[0]->scale = obj->scale;
        obj->vel.y += obj->acc.y;
        obj->pos.y += obj->vel.y;
        if (--obj->timer == 0) {
            obj->state++;
            obj->sub = 0;
        }
        break;
    case 2:
        fx26_step_sprite_fast(obj);
        switch (obj->sub) {
        case 0:
            obj->sub++;
            obj->hit_on[0] = 1;
            obj->hit_on[1] = 1;
            obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_BILLBOARD | DRAW_TINT;
            obj->part[0]->color.a = 1.0f;
            obj->part[0]->color.r = 1.0f;
            obj->part[0]->color.g = 1.0f;
            obj->part[0]->color.b = 1.0f;
            obj->timer = 0;
        case 1:
            if (++obj->timer == 5)
                obj->state++;
            obj->scale.x -= 0.199999988f;
            if (obj->scale.x < 0.0f)
                obj->scale.x = 0.0f;
            obj->scale.y = obj->scale.z = obj->scale.x;
            obj->part[0]->scale = obj->scale;
            break;
        default:
            obj->state++;
            obj->sub = 0;
            break;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

void fx_spawn_26(GameObject *owner, int unused)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_update_26;
        obj->pos = owner->pos;
        obj->rot = owner->rot;
        obj->scale.x = obj->scale.y = obj->scale.z = 0.099999994f;
        obj->owner = owner;
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_BILLBOARD;
        obj_part_set_model(obj->part[0], &g_spr_bank_player_fx[owner->slot], 1);
        obj->part[0]->scale = obj->scale;
        obj->hit_a = 2;
        obj->hit_b = 2;
        /* never runs: steers SHC's register and scheduling choices (README.md) */
        if (0U) {
            obj->owner = owner;
            obj->hit_a = 1;
        }
        obj_set_record_char(obj, 120);
    }
}

void fx_spawn_27(Fighter *owner)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_update_27;
        obj->pos = owner->pos;
        obj->rot = owner->rot;
        obj->scale.x = obj->scale.y = obj->scale.z = 0.099999994f;
        thunk_math_mat_get_translate(&PLAYER(owner->slot)->body[PLAYER(owner->slot)->power_form][8],
                                     &obj->pos);
        obj->owner = (GameObject *)owner;
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE;
        obj_part_set_model(obj->part[0], &g_spr_bank_player_fx[owner->slot], 0);
        obj->part[0]->scale.x = obj->part[0]->scale.y = obj->part[0]->scale.z = 1.0f;
        obj->hit_a = 1;
        obj->hit_b = 1;
        obj_set_record_char(obj, 114);
    }
}

void fx_update_27(GameObject *obj)
{
    if (!obj->owner) {
        obj_destroy(obj);
        return;
    }
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 60;
        obj->vel.x = math_sin_angle16(obj->rot.y) * 20.0f;
        obj->vel.z = math_cos_angle16(obj->rot.y) * 20.0f;
    case 1:
        obj->pos.x += obj->vel.x;
        obj->pos.y += obj->vel.y;
        obj->pos.z += obj->vel.z;
        if (obj->timer % 8 == 0) {
            fx_spawn_26(obj, 0);
            fx_spawn_rouge_shot_afterglow(obj, 0);
        }
        if (--obj->timer == 0 || obj->hit_count || obj->nwalls) {
            obj->timer = 10;
            obj->state++;
        }
        break;
    case 2:
        if (--obj->timer == 0)
            obj->state++;
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

/* Effect 28: steps the eight-frame sprite */
void fx28_step_sprite(GameObject *obj)
{
    if (--obj->count_b < 0) {
        obj->count_b = 3;
        if (++obj->count_c > 7)
            obj->count_c = 0;
        obj_part_change_model(obj->part[0], &g_spr_bank_player_fx[obj->slot],
                              (signed char)obj->count_c + 1);
    }
}

/* Runs one of the two side flames: it hops out to one side (kind picks which), lands and burns.
   After 60 frames it stops hitting and shrinks away. */
void fx_update_28(GameObject *obj)
{
    if (!obj->owner) {
        obj_destroy(obj);
        return;
    }
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->sub = 0;
        obj->timer = 60;
        obj->acc.y = -1.0f;
        obj->vel.y = 20.0f;
        obj->vel.x = math_sin_angle16(obj->rot.y + (obj->kind ? ANGLE_90 : -ANGLE_90)) * 5.0f;
        obj->vel.z = math_cos_angle16(obj->rot.y + (obj->kind ? ANGLE_90 : -ANGLE_90)) * 5.0f;
    case 1:
        fx28_step_sprite(obj);
        switch (obj->sub) {
        case 0:
            if (obj->ground_contact > 0.0f) {
                obj->sub++;
                obj->vel.x = 0.0f;
                obj->vel.z = 0.0f;
                obj->vel.y = 0.0f;
                obj->acc.y = 0.0f;
                obj->hit_on[2] = 1;
            } else {
                obj->acc.y = -1.0f;
            }
            break;
        case 1:
            break;
        }
        obj->scale.x += 0.099999994f;
        if (obj->scale.x > 2.0f)
            obj->scale.x = 2.0f;
        obj->scale.y = obj->scale.z = obj->scale.x;
        obj->part[0]->scale = obj->scale;
        obj->vel.y += obj->acc.y;
        obj->pos.y += obj->vel.y;
        obj->pos.x += obj->vel.x;
        obj->pos.z += obj->vel.z;
        if (--obj->timer == 0)
            obj->state++;
        break;
    case 2:
        fx28_step_sprite(obj);
        switch (obj->sub) {
        case 0:
            obj->sub++;
            obj->hit_on[0] = 1;
            obj->hit_on[1] = 1;
            obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_BILLBOARD | DRAW_TINT;
            obj->part[0]->color.a = 1.0f;
            obj->part[0]->color.r = 1.0f;
            obj->part[0]->color.g = 1.0f;
            obj->part[0]->color.b = 1.0f;
            obj->timer = 0;
        case 1:
            if (++obj->timer == 5)
                obj->state++;
            obj->scale.x -= 0.199999988f;
            if (obj->scale.x < 0.0f)
                obj->scale.x = 0.0f;
            obj->scale.y = obj->scale.z = obj->scale.x;
            obj->part[0]->scale = obj->scale;
            break;
        default:
            obj->state++;
            obj->sub = 0;
            break;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

void fx_spawn_28(GameObject *owner, signed char kind)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_update_28;
        obj->pos = owner->pos;
        obj->rot = owner->rot;
        obj->scale.x = obj->scale.y = obj->scale.z = 0.099999994f;
        obj->owner = owner;
        obj->kind = kind;
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_BILLBOARD;
        obj_part_set_model(obj->part[0], &g_spr_bank_player_fx[owner->slot], 1);
        obj->part[0]->scale = obj->scale;
        obj->hit_a = 2;
        obj->hit_b = 2;
        /* never runs: steers SHC's register and scheduling choices (README.md) */
        if (0U) {
            obj->owner = owner;
            obj->hit_a = 1;
        }
        obj_set_record_char(obj, 120);
    }
}
