/* @unit 0c0c209c-0c0c2a20 -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"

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

void fx26_step_sprite(GameObject *o)
{
    if (--o->count_b < 0) {
        o->count_b = 4;
        if (++o->count_c > 7)
            o->count_c = 0;
        obj_part_change_model(o->part[0], &g_spr_bank_player_fx[o->slot], (signed char)o->count_c + 1);
    }
}

void fx26_step_sprite_fast(GameObject *o)
{
    if (--o->count_b < 0) {
        o->count_b = 3;
        if (++o->count_c > 7)
            o->count_c = 0;
        obj_part_change_model(o->part[0], &g_spr_bank_player_fx[o->slot], (signed char)o->count_c + 1);
    }
}

void fx_update_26(GameObject *o)
{
    if (!o->owner) {
        obj_destroy(o);
        return;
    }
    switch (o->state) {
    case 0:
        o->state++;
        o->sub = 0;
        o->timer = 60;
        o->acc.y = -1.0f;
        o->vel.y = 0.0f;
    case 1:
        fx26_step_sprite(o);
        switch (o->sub) {
        case 0:
            if (o->ground_contact > 0.0f) {
                o->sub++;
                o->vel.y = 0.0f;
                o->acc.y = 0.0f;
                fx_spawn_28(o, 0);
                fx_spawn_28(o, 1);
                o->hit_on[2] = 1;
                snd_play_side_se(o->slot, 31);
            } else {
                o->acc.y = -1.0f;
            }
            break;
        case 1:
            break;
        }
        o->scale.x += 0.099999994f;
        if (o->scale.x > 2.0f)
            o->scale.x = 2.0f;
        o->scale.y = o->scale.z = o->scale.x;
        o->part[0]->scale = o->scale;
        o->vel.y += o->acc.y;
        o->pos.y += o->vel.y;
        if (--o->timer == 0) {
            o->state++;
            o->sub = 0;
        }
        break;
    case 2:
        fx26_step_sprite_fast(o);
        switch (o->sub) {
        case 0:
            o->sub++;
            o->hit_on[0] = 1;
            o->hit_on[1] = 1;
            o->part[0]->flags = 0x23F;
            o->part[0]->color.a = 1.0f;
            o->part[0]->color.r = 1.0f;
            o->part[0]->color.g = 1.0f;
            o->part[0]->color.b = 1.0f;
            o->timer = 0;
        case 1:
            if (++o->timer == 5)
                o->state++;
            o->scale.x -= 0.199999988f;
            if (o->scale.x < 0.0f)
                o->scale.x = 0.0f;
            o->scale.y = o->scale.z = o->scale.x;
            o->part[0]->scale = o->scale;
            break;
        default:
            o->state++;
            o->sub = 0;
            break;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void fx_spawn_26(GameObject *owner, int unused)
{
    GameObject *o;

    if ((o = obj_create(1, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        o->update = fx_update_26;
        o->pos = owner->pos;
        o->rot = owner->rot;
        o->scale.x = o->scale.y = o->scale.z = 0.099999994f;
        o->owner = owner;
        o->part[0]->active = 1;
        o->part[0]->flags = 63;
        obj_part_set_model(o->part[0], &g_spr_bank_player_fx[owner->slot], 1);
        o->part[0]->scale = o->scale;
        o->hit_a = 2;
        o->hit_b = 2;
        if (0U) {
            o->owner = owner;
            o->hit_a = 1;
        }
        obj_set_record_char(o, 120);
    }
}

void fx_spawn_27(Fighter *owner)
{
    GameObject *o;

    if ((o = obj_create(1, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        o->update = fx_update_27;
        o->pos = owner->pos;
        o->rot = owner->rot;
        o->scale.x = o->scale.y = o->scale.z = 0.099999994f;
        thunk_math_mat_get_translate(&PLAYER(owner->slot)->body[PLAYER(owner->slot)->power_form][8],
                                     &o->pos);
        o->owner = (GameObject *)owner;
        o->part[0]->active = 1;
        o->part[0]->flags = 31;
        obj_part_set_model(o->part[0], &g_spr_bank_player_fx[owner->slot], 0);
        o->part[0]->scale.x = o->part[0]->scale.y = o->part[0]->scale.z = 1.0f;
        o->hit_a = 1;
        o->hit_b = 1;
        obj_set_record_char(o, 114);
    }
}

void fx_update_27(GameObject *o)
{
    if (!o->owner) {
        obj_destroy(o);
        return;
    }
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 60;
        o->vel.x = math_sin_angle16(o->rot.y) * 20.0f;
        o->vel.z = math_cos_angle16(o->rot.y) * 20.0f;
    case 1:
        o->pos.x += o->vel.x;
        o->pos.y += o->vel.y;
        o->pos.z += o->vel.z;
        if (o->timer % 8 == 0) {
            fx_spawn_26(o, 0);
            fx_spawn_rouge_shot_afterglow(o, 0);
        }
        if (--o->timer == 0 || o->hit_count || o->nwalls) {
            o->timer = 10;
            o->state++;
        }
        break;
    case 2:
        if (--o->timer == 0)
            o->state++;
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void fx28_step_sprite(GameObject *o)
{
    if (--o->count_b < 0) {
        o->count_b = 3;
        if (++o->count_c > 7)
            o->count_c = 0;
        obj_part_change_model(o->part[0], &g_spr_bank_player_fx[o->slot], (signed char)o->count_c + 1);
    }
}

void fx_update_28(GameObject *o)
{
    if (!o->owner) {
        obj_destroy(o);
        return;
    }
    switch (o->state) {
    case 0:
        o->state++;
        o->sub = 0;
        o->timer = 60;
        o->acc.y = -1.0f;
        o->vel.y = 20.0f;
        o->vel.x = math_sin_angle16(o->rot.y + (o->kind ? 0x4000 : -0x4000)) * 5.0f;
        o->vel.z = math_cos_angle16(o->rot.y + (o->kind ? 0x4000 : -0x4000)) * 5.0f;
    case 1:
        fx28_step_sprite(o);
        switch (o->sub) {
        case 0:
            if (o->ground_contact > 0.0f) {
                o->sub++;
                o->vel.x = 0.0f;
                o->vel.z = 0.0f;
                o->vel.y = 0.0f;
                o->acc.y = 0.0f;
                o->hit_on[2] = 1;
            } else {
                o->acc.y = -1.0f;
            }
            break;
        case 1:
            break;
        }
        o->scale.x += 0.099999994f;
        if (o->scale.x > 2.0f)
            o->scale.x = 2.0f;
        o->scale.y = o->scale.z = o->scale.x;
        o->part[0]->scale = o->scale;
        o->vel.y += o->acc.y;
        o->pos.y += o->vel.y;
        o->pos.x += o->vel.x;
        o->pos.z += o->vel.z;
        if (--o->timer == 0)
            o->state++;
        break;
    case 2:
        fx28_step_sprite(o);
        switch (o->sub) {
        case 0:
            o->sub++;
            o->hit_on[0] = 1;
            o->hit_on[1] = 1;
            o->part[0]->flags = 0x23F;
            o->part[0]->color.a = 1.0f;
            o->part[0]->color.r = 1.0f;
            o->part[0]->color.g = 1.0f;
            o->part[0]->color.b = 1.0f;
            o->timer = 0;
        case 1:
            if (++o->timer == 5)
                o->state++;
            o->scale.x -= 0.199999988f;
            if (o->scale.x < 0.0f)
                o->scale.x = 0.0f;
            o->scale.y = o->scale.z = o->scale.x;
            o->part[0]->scale = o->scale;
            break;
        default:
            o->state++;
            o->sub = 0;
            break;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void fx_spawn_28(GameObject *owner, signed char kind)
{
    GameObject *o;

    if ((o = obj_create(1, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        o->update = fx_update_28;
        o->pos = owner->pos;
        o->rot = owner->rot;
        o->scale.x = o->scale.y = o->scale.z = 0.099999994f;
        o->owner = owner;
        o->kind = kind;
        o->part[0]->active = 1;
        o->part[0]->flags = 63;
        obj_part_set_model(o->part[0], &g_spr_bank_player_fx[owner->slot], 1);
        o->part[0]->scale = o->scale;
        o->hit_a = 2;
        o->hit_b = 2;
        if (0U) {
            o->owner = owner;
            o->hit_a = 1;
        }
        obj_set_record_char(o, 120);
    }
}
