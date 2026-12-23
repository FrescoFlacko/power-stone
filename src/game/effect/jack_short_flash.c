/* @unit 0c038a0c-0c038b98 -macsave=1 -extra=a=400 */

#include "game/globals.h"

extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern int game_should_end_effects(GameObject *o);

void fx_tick_jack_short_flash(GameObject *o);

void fx_spawn_jack_short_flash(Fighter *owner, unsigned char idx)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = owner->slot;
        o->update = fx_tick_jack_short_flash;
        o->owner = (GameObject *)owner;
        o->flags = 31;
        o->prio = 25;
        o->attach_mtx = (void *)(&owner->body[1][k_jack_flash_parts[idx]]);
        o->count_c = idx;
        o->pos.x = 0.0f;
        o->pos.y = 0.0f;
        o->pos.z = 0.0f;
        o->rot.x = 0;
        o->rot.y = 0;
        o->rot.z = 0;
        o->scale.x = 1.0f;
        o->scale.y = 1.0f;
        o->scale.z = 1.0f;
        obj_part_set_model(o->part[0],
                           ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * 24), 7);
        o->part[0]->active = 1;
        o->part[0]->flags = 31;
        o->part[0]->scale.x = 3.0f;
        o->part[0]->scale.y = 1.5f;
        o->part[0]->scale.z = 1.5f;
        o->part[0]->rot.x = 0;
        o->part[0]->rot.y = 0;
        o->part[0]->rot.z = 0;
    }
}

void fx_tick_jack_short_flash(GameObject *o)
{
    if (game_should_end_effects(o)) {
        o->state = 3;
    }
    switch (o->state) {
    case 0:
        o->timer = 3;
        o->state++;
    case 1:
        if (((Fighter *)o->owner)->step2 > 3 || ((Fighter *)o->owner)->state_id != 11) {
            o->state++;
        }
        break;
    case 2:
    case 3:
        obj_destroy(o);
        break;
    }
}
