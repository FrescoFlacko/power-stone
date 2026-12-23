/* @unit 0c04b054-0c04b1f0 -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_g_res_kyoutsuu
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern ResModel g_spr_bank_player_fx[];
#define SPR(n) (g_spr_bank_player_fx + (signed char)((n)*24))
extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern char g_res_kyoutsuu[];
void fx_tick_hitreact_flash(GameObject *o);

void fx_spawn_hitreact_flash(char id)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = id;
        o->visible = 1;
        o->state = 0;
        o->timer = 0;
        o->kind = 0;
        o->flags = 0x41F;
        o->prio = 25;
        o->update = fx_tick_hitreact_flash;
        o->owner = (GameObject *)PLAYER(id);
        o->alpha = 1.0f;
        o->rot.x = 0x4000;
        o->scale = k_hitreact_flash_scale;
        obj_part_set_model(o->part[0], g_res_kyoutsuu, 49);
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
        o->attach_mtx = PLAYER(o->slot)->body[PLAYER(o->slot)->power_form];
        o->pos.y = 50.0f;
    }
}

void fx_tick_hitreact_flash(GameObject *o)
{
    switch (o->state) {
    case 0:
        if (++o->timer >= 15) {
            o->state++;
            o->timer = 0;
        }
        o->scale.x = 0.5f + 0.25f * (float)(o->timer % 4);
        o->scale.y = 0.5f + 0.25f * (float)(o->timer % 4);
        break;
    case 1:
        if (++o->timer >= 15) {
            o->state++;
        }
        o->alpha -= 0.0714285672f;
        o->scale.x = 0.5f + 0.25f * (float)(o->timer % 4);
        o->scale.y = 0.5f + 0.25f * (float)(o->timer % 4);
        break;
    default:
        obj_destroy(o);
        break;
    }
}
