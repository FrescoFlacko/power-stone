/* @unit 0c03a024-0c03a12c @fill 00 -extra=a=400 */

#include "game/globals.h"

extern GameObject *obj_create(int, int, int, int);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void obj_destroy(GameObject *);
void fx_tick_ayame_state22_glint(Fighter *fx);

void fx_spawn_ayame_state22_glint(Fighter *owner)
{
    Fighter *fx;
    ObjPart *part;

    if ((fx = (Fighter *)obj_create(5, 1, 1, 0)) != 0) {
        fx->active = 1;
        fx->visible = 1;
        fx->slot = owner->slot;
        fx->flags = 1;
        fx->prio = 25;
        fx->state = 0;
        fx->ctrl = 0;
        fx->timer = 0;
        fx->count_a = 0;
        fx->pos = g_321560;
        (*(Vec3 *)&fx->rot) = g_321578;
        fx->scale = g_32156c;
        fx->opponent = owner;
        fx->attach_mtx = (char *)owner + 0x880;
        fx->update = fx_tick_ayame_state22_glint;
        part = (ObjPart *)fx->held_prev;
        obj_part_set_model(part, ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * 24),
                           10);
        part->active = 1;
        part->flags = 1;
    }
}

void fx_tick_ayame_state22_glint(Fighter *fx)
{
    switch (fx->state) {
    case 0:
        if (++fx->timer >= 75 || fx->opponent->state_id != 22) {
            fx->state++;
            return;
        }
        break;
    default:
        obj_destroy((GameObject *)fx);
    }
}
