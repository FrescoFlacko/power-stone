/* @unit 0c03bcac-0c03c1ec -extra=a=400 -macsave=1 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern ResModel g_spr_bank_player_fx[];
#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*SPR_BANK_SIZE))
extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern void obj_part_change_model(ObjPart *p, void *res, int id);
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
typedef struct {
    signed char timer;
    signed char frame;
} Anim;
void fx_tick_rouge_flame_burst(GameObject *o);
void fx_tick_rouge_flame_pair(GameObject *o);

void fx_spawn_rouge_flame_burst(GameObject *owner, char k)
{
    GameObject *obj;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 10, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_rouge_flame_burst;
        obj->kind = k;
        obj->rot = owner->rot;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->owner = owner;
        for (i = 0; i < 10; i++) {
            obj->part[i]->active = 0;
            obj->part[i]->flags = DRAW_POS_ROT_SCALE | DRAW_BILLBOARD | DRAW_TINT;
            obj_part_set_model(obj->part[i], SPR(owner->slot), 10);
            obj->part[i]->scale.x = obj->part[i]->scale.y = obj->part[i]->scale.z = 0.0199999996f;
            obj->part[i]->color.r = 1.0f;
            obj->part[i]->color.g = 1.0f;
            obj->part[i]->color.b = 1.0f;
        }
    }
}

/* Advances the 16-frame flipbook of every part of this effect */
void fx_anim_flipbook_rouge_flame_burst(GameObject *obj)
{
    int i;
    Anim *anim = (Anim *)((signed char *)&obj->rec);

    if (++anim->frame >= 16) {
        anim->frame = 0;
    }
    for (i = 0; i < 10; i++) {
        obj_part_change_model(obj->part[i], SPR(obj->slot), anim->frame + 10);
    }
}

void fx_tick_rouge_flame_burst(GameObject *obj)
{
    GameObject *owner;
    Vec3 joint_pos;
    int i;

    owner = obj->owner;
    if (obj->owner == 0) {
        obj_destroy(obj);
        return;
    }
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 0;
    case 1:
        fx_anim_flipbook_rouge_flame_burst(obj);
        if (obj->timer == 20) {
            obj->state++;
        } else if (obj->timer < 10) {
            obj->part[obj->timer]->active = 1;
            obj->part[obj->timer]->scale.x = obj->part[obj->timer]->scale.y =
                obj->part[obj->timer]->scale.z = 0.099999994f;
            thunk_math_mat_get_translate(
                &PLAYER(obj->slot)
                     ->body[PLAYER(obj->slot)->power_form][k_rouge_flame_parts[owner->timer][0]],
                &joint_pos);
            obj->part[obj->timer]->pos = joint_pos;
        }
        obj->timer++;
        for (i = 0; i < 10; i++) {
            if (obj->part[i]->active) {
                obj->part[i]->color.r -= 0.049999997f;
                obj->part[i]->color.g -= 0.049999997f;
                obj->part[i]->color.b -= 0.049999997f;
                if (obj->part[i]->color.r < 0.0f) {
                    obj->part[i]->color.r = 0.0f;
                }
                if (obj->part[i]->color.g < 0.0f) {
                    obj->part[i]->color.g = 0.0f;
                }
                if (obj->part[i]->color.b < 0.0f) {
                    obj->part[i]->color.b = 0.0f;
                }
                obj->part[i]->pos.y += 2.0f;
            }
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

void fx_spawn_rouge_flame_pair(Fighter *owner)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = ((GameObject *)owner)->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_rouge_flame_pair;
        obj->rot = owner->rot;
        obj->scale.x = obj->scale.y = obj->scale.z = 0.39999998f;
        obj->pos.x = 0.0f;
        obj->pos.y = -13.0f;
        obj->pos.z = 0.0f;
        obj->owner = (GameObject *)owner;
        obj->attach_mtx = &owner->body[owner->power_form][8];
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_BILLBOARD;
        obj_part_set_model(obj->part[0], SPR(obj->slot), 1);
        obj->part[0]->scale = obj->scale;
        obj->timer = 96;
        /* never runs: steers SHC's register and scheduling choices (README.md) */
        if (0U)
            obj->active = 1;
    }
}

/* Advances the 8-frame flipbook of this effect */
void fx_anim_flipbook_rouge_flame_pair(GameObject *obj)
{
    Anim *anim = (Anim *)((signed char *)&obj->rec);

    if (--anim->timer < 0) {
        anim->timer = 1;
        if (++anim->frame > 7) {
            anim->frame = 0;
        }
        obj_part_change_model(obj->part[0], SPR(obj->slot), anim->frame + 1);
    }
}

void fx_tick_rouge_flame_pair(GameObject *obj)
{
    if (obj->owner == 0) {
        obj_destroy(obj);
        return;
    }
    switch (obj->state) {
    case 0:
        fx_anim_flipbook_rouge_flame_pair(obj);
        if (obj->timer) {
            obj->timer--;
        }
        if (((Fighter *)obj->owner)->state_id != PL_STATE_ENTRANCE || obj->timer == 0) {
            obj->state++;
            return;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
