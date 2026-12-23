/* @unit 0c0b9694-0c0b97c0 -extra=a=400 */
#include "game/globals.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
#define SPR(n) (g_spr_bank_player_fx + (signed char)((n)*24))
extern void obj_set_record_char(GameObject *o, int n);
extern int game_should_end_effects(void);
void fx_update_13(GameObject *o);

void fx_spawn_13(GameObject *owner)
{
    GameObject *o;

    if ((o = obj_create(1, 1, 0, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 0;
        o->flags = 31;
        o->prio = 0;
        o->update = fx_update_13;
        o->pos = owner->pos;
        o->scale.x = o->scale.y = o->scale.z = 0.0f;
        o->hit_a = 7;
        o->hit_b = 1;
        o->hit_on[0] = 0;
        o->hit_on[1] = 0;
        o->hit_on[2] = 0;
        obj_set_record_char(o, 124);
    }
}

void fx_update_13(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 10;
    case 1:
        switch (o->sub) {
        case 0:
            o->scale.y = o->scale.z = o->scale.x += 1.19999993f;
            if (--o->timer <= 0) {
                o->sub++;
                o->timer = 5;
            }
            break;
        default:
            if (--o->timer <= 0) {
                o->state++;
            }
        }
        if (game_should_end_effects()) {
            o->state++;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}
