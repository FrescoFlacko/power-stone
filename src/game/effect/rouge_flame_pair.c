/* @unit 0c03bcac-0c03c1ec -extra=a=400 -macsave=1 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern ResModel g_spr_bank_player_fx[];
#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*24))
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
    GameObject *o;
    int i;

    if ((o = obj_create(5, 1, 10, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        o->update = fx_tick_rouge_flame_burst;
        o->kind = k;
        o->rot = owner->rot;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->owner = owner;
        for (i = 0; i < 10; i++) {
            o->part[i]->active = 0;
            o->part[i]->flags = 0x23F;
            obj_part_set_model(o->part[i], SPR(owner->slot), 10);
            o->part[i]->scale.x = o->part[i]->scale.y = o->part[i]->scale.z = 0.0199999996f;
            o->part[i]->color.r = 1.0f;
            o->part[i]->color.g = 1.0f;
            o->part[i]->color.b = 1.0f;
        }
    }
}

void fx_anim_flipbook_rouge_flame_burst(GameObject *o)
{
    int i;
    Anim *c = (Anim *)((signed char *)&o->rec);

    if (++c->frame >= 16) {
        c->frame = 0;
    }
    for (i = 0; i < 10; i++) {
        obj_part_change_model(o->part[i], SPR(o->slot), c->frame + 10);
    }
}

void fx_tick_rouge_flame_burst(GameObject *o)
{
    GameObject *owner;
    Vec3 v;
    int i;

    owner = o->owner;
    if (o->owner == 0) {
        obj_destroy(o);
        return;
    }
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 0;
    case 1:
        fx_anim_flipbook_rouge_flame_burst(o);
        if (o->timer == 20) {
            o->state++;
        } else if (o->timer < 10) {
            o->part[o->timer]->active = 1;
            o->part[o->timer]->scale.x = o->part[o->timer]->scale.y = o->part[o->timer]->scale.z =
                0.099999994f;
            thunk_math_mat_get_translate(
                &PLAYER(o->slot)->body[PLAYER(o->slot)->power_form][k_rouge_flame_parts[owner->timer][0]],
                &v);
            o->part[o->timer]->pos = v;
        }
        o->timer++;
        for (i = 0; i < 10; i++) {
            if (o->part[i]->active) {
                o->part[i]->color.r -= 0.049999997f;
                o->part[i]->color.g -= 0.049999997f;
                o->part[i]->color.b -= 0.049999997f;
                if (o->part[i]->color.r < 0.0f) {
                    o->part[i]->color.r = 0.0f;
                }
                if (o->part[i]->color.g < 0.0f) {
                    o->part[i]->color.g = 0.0f;
                }
                if (o->part[i]->color.b < 0.0f) {
                    o->part[i]->color.b = 0.0f;
                }
                o->part[i]->pos.y += 2.0f;
            }
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void fx_spawn_rouge_flame_pair(Fighter *owner)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = ((GameObject *)owner)->slot;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        o->update = fx_tick_rouge_flame_pair;
        o->rot = owner->rot;
        o->scale.x = o->scale.y = o->scale.z = 0.39999998f;
        o->pos.x = 0.0f;
        o->pos.y = -13.0f;
        o->pos.z = 0.0f;
        o->owner = (GameObject *)owner;
        o->attach_mtx = &owner->body[owner->power_form][8];
        o->part[0]->active = 1;
        o->part[0]->flags = 63;
        obj_part_set_model(o->part[0], SPR(o->slot), 1);
        o->part[0]->scale = o->scale;
        o->timer = 96;
        if (0U)
            o->active = 1;
    }
}

void fx_anim_flipbook_rouge_flame_pair(GameObject *o)
{
    Anim *c = (Anim *)((signed char *)&o->rec);

    if (--c->timer < 0) {
        c->timer = 1;
        if (++c->frame > 7) {
            c->frame = 0;
        }
        obj_part_change_model(o->part[0], SPR(o->slot), c->frame + 1);
    }
}

void fx_tick_rouge_flame_pair(GameObject *o)
{
    if (o->owner == 0) {
        obj_destroy(o);
        return;
    }
    switch (o->state) {
    case 0:
        fx_anim_flipbook_rouge_flame_pair(o);
        if (o->timer) {
            o->timer--;
        }
        if (((Fighter *)o->owner)->state_id != 22 || o->timer == 0) {
            o->state++;
            return;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}
