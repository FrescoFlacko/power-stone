/* @unit 0c0be698-0c0be7dc -extra=a=400 */
#define OWN_game_should_end_effects
#define OWN_g_spr_bank_player_fx
#define OWN_obj_part_set_model
#include "game/globals.h"
#include "game/protos.h"

extern void obj_part_set_model(ObjPart *, void *, int);
extern ResModel g_spr_bank_player_fx[2];
extern int game_should_end_effects(void);


void fx_spawn_21(GameObject *src)
{
    GameObject *o;

    if ((o = obj_create(1, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = src->slot;
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        o->update = fx_update_21;
        o->pos = src->pos;
        o->rot = src->rot;
        o->vel.x = o->vel.y = o->vel.z = 0.0f;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->part[0]->active = 1;
        o->part[0]->flags = 0x41F;
        obj_part_set_model(o->part[0], &g_spr_bank_player_fx[src->slot], 0);
        o->part[0]->color.a = 1.0f;
        o->owner = src;
        o->state = 0;
        o->count_a = 8;
    }
}

void fx_update_21(GameObject *o)
{
    if (game_should_end_effects() == 1)
        o->state = -1;
    o->hit_on[0] = o->hit_on[1] = o->hit_on[2] = 2;
    switch (o->state) {
    case 0:
        if (!((o->part[0]->color.a = o->count_a / 8.0f) > 0.0f)) {
            o->part[0]->color.a = 0.0f;
            o->state++;
        }
        o->count_a--;
        break;
    default:
        obj_destroy(o);
        break;
    }
}
