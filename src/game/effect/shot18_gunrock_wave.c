/* @unit 0c0bcc64-0c0bce68 -extra=a=400 */
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"

extern GameObject *obj_create(int, int, int, int);
extern void obj_destroy(GameObject *);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void obj_set_record(GameObject *, int);
extern ResModel g_spr_bank_player_fx[2];
extern int game_should_end_effects(void);
void fx_update_18(GameObject *o);

void fx_spawn_18(GameObject *owner, char kind)
{
    GameObject *o;

    if ((o = obj_create(1, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->flags = 0x43F;
        o->prio = 25;
        o->update = fx_update_18;
        o->pos = owner->pos;
        o->vel.x = o->vel.y = o->vel.z = 0.0f;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->state = kind;
        o->sub = 0;
        switch (kind) {
        case 0:
            obj_part_set_model(o->part[0], &g_spr_bank_player_fx[owner->slot], 1);
            o->part[0]->active = 0;
            o->part[0]->flags = 0x41F;
            o->part[0]->color.a = 1.0f;
            o->part[0]->scale.x = 0.0f;
            o->part[0]->scale.y = 0.0f;
            o->part[0]->scale.z = 0.0f;
            o->part[0]->pos.y += 150.0f;
            o->part[0]->pos.z += 200.0f;
            o->owner = owner;
            o->timer = 4;
            break;
        }
    }
}

void fx_update_18(GameObject *o)
{
    if (game_should_end_effects() == 1)
        o->state = -1;
    o->hit_on[0] = o->hit_on[1] = o->hit_on[2] = 2;
    switch (o->state) {
    case 0:
        switch (o->sub) {
        case 0:
            if (--o->timer == 0) {
                o->part[0]->active = 1;
                o->timer = 30;
                o->sub++;
            }
            break;
        case 1:
            o->part[0]->scale.x += 0.06999999f;
            o->part[0]->scale.y += 0.06999999f;
            o->part[0]->scale.z += 0.06999999f;
            if (--o->timer == 0) {
                o->timer = 10;
                o->sub++;
            }
            break;
        case 2:
            if ((o->part[0]->color.a = (float)o->timer / 10.0f) <= 0.0f)
                o->state = 10;
            o->timer--;
            break;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}
