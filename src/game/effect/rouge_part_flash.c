/* @unit 0c03d0d4-0c03d254 -extra=a=400 */

#include "game/globals.h"
#include "game/protos.h"

#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*24))

void fx_spawn_rouge_part_flash(GameObject *owner, Vec3 *pos, int timer, int kind)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        o->update = fx_tick_rouge_part_flash;
        o->kind = kind;
        o->rot = owner->rot;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->pos = *pos;
        o->owner = owner;
        o->part[0]->active = 1;
        o->part[0]->flags = 31;
        obj_part_set_model(o->part[0], SPR(owner->slot), 0);
        o->part[0]->scale.x = o->scale.x;
        o->part[0]->scale.y = o->scale.y;
        o->part[0]->scale.z = o->scale.z;
        o->timer = timer;
    }
}

void fx_anim_flipbook_rouge_part_flash(GameObject *o)
{
    if (--o->count_b < 0) {
        o->count_b = 4;
        if (++o->count_c > 7) {
            o->count_c = 0;
        }
        obj_part_change_model(o->part[0], SPR(o->slot), o->count_c);
    }
}

void fx_tick_rouge_part_flash(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
    case 1:
        fx_anim_flipbook_rouge_part_flash(o);
        if (--o->timer < 0) {
            o->state++;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}
