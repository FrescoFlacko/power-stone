/* @unit 0c03adf8-0c03af38 -macsave=1 -extra=a=400 */
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern ResModel g_spr_bank_player_fx[2];

void fx_tick_ayame_atk_flash(GameObject *o);

void fx_spawn_ayame_atk_flash(Fighter *p)
{
    GameObject *o;
    ObjPart *part;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = p->slot;
        o->flags = 15;
        o->prio = 25;
        o->state = 0;
        o->sub = 0;
        o->timer = 0;
        o->count_a = 0;
        o->pos.x = -2.0f;
        o->pos.y = -12.0f;
        o->pos.z = 22.0f;
        o->rot.x = 0xC17;
        o->rot.y = 0xF99B;
        o->rot.z = 0x1555;
        o->scale = k_ayame_atk_flash_scale;
        o->owner = (GameObject *)p;
        o->attach_mtx = (char *)p->body[p->power_form][8].m;
        o->update = fx_tick_ayame_atk_flash;
        part = o->part[0];
        obj_part_set_model(part, &g_spr_bank_player_fx[p->slot], 9);
        part->active = 1;
        part->flags = 1;
    }
}

void fx_tick_ayame_atk_flash(GameObject *o)
{
    switch (o->state) {
    case 0:
        if (++o->timer >= 108)
            o->state++;
        if (((Fighter *)o->owner)->state_id != 33) {
            o->state++;
            return;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}
