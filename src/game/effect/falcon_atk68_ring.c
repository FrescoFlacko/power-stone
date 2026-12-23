/* @unit 0c032fd4-0c033114 -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#define OWN_obj_part_set_model
#include "game/globals.h"
#include "game/protos.h"

extern void obj_part_set_model(ObjPart *part, void *res, char id);
extern ResModel g_spr_bank_player_fx[2];
extern Fighter g_players[2];


void fx_spawn_falcon_atk68_ring(Fighter *p, char kind)
{
    GameObject *o;
    int i;

    switch (kind) {
    case 0:
        if ((o = obj_create(5, 1, 3, 0)) != 0) {
            o->active = 1;
            o->slot = p->slot;
            o->visible = 1;
            o->flags = 15;
            o->prio = 25;
            o->update = fx_tick_falcon_atk68_ring;
            o->pos = k_falcon_atk68_ring_pos;
            o->scale = k_falcon_atk68_ring_scale;
            o->rot.x = 0x4000;
            o->rot.y = 0;
            o->rot.z = 0;
            for (i = 0; i < 3; i++) {
                o->part[i]->active = 1;
                o->part[i]->flags = 31;
                obj_part_set_model(o->part[i], &g_spr_bank_player_fx[p->slot], i + 11);
                o->part[i]->pos = k_falcon_atk68_ring_pos;
                o->part[i]->scale = k_falcon_atk68_ring_scale;
            }
            o->attach_mtx = &(*(Joint *)g_players[o->slot].mtx);
            o->state = kind;
            o->owner = (GameObject *)p;
            o->timer = 600;
            o->count_a = 0;
        }
        break;
    }
}
