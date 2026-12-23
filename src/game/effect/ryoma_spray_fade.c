/* @unit 0c034bfc-0c034dd0 -extra=a=400 */
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"

extern GameObject *obj_create(int, int, int, int);
extern void obj_destroy(GameObject *);
extern void obj_part_set_model(ObjPart *, void *, int);
extern char g_spr_bank_player_fx[];
void fx_tick_ryoma_spray_fade(GameObject *o);

void fx_spawn_ryoma_spray_fade(GameObject *owner)
{
    GameObject *o;
    ObjPart *p;

    if ((o = obj_create(5, 1, 2, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->flags = 0x435;
        o->prio = 25;
        o->update = fx_tick_ryoma_spray_fade;
        o->scale.x = o->scale.y = o->scale.z = 0.19999999f;
        o->alpha = 1.0f;
        o->count_c = 0;
        o->pos = owner->pos;
        o->rot.y = 0x8000;
        p = o->part[0];
        p->active = 1;
        p->flags = 15;
        obj_part_set_model(p, g_spr_bank_player_fx + (signed char)(o->slot * 24), 17);
        p = o->part[1];
        p->active = 1;
        p->flags = 15;
        obj_part_set_model(p, g_spr_bank_player_fx + (signed char)(o->slot * 24), 18);
    }
}

void fx_tick_ryoma_spray_fade(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
    case 1:
        o->scale.z += 0.099999994f;
        switch (o->sub) {
        case 0:
            o->sub++;
            o->timer = 6;
        case 1:
            o->scale.x += 0.099999994f;
            o->timer--;
            if (o->timer == 0) {
                o->sub++;
                o->timer = 6;
            }
            break;
        case 2:
            o->scale.x -= 0.099999994f;
            o->scale.y += 0.099999994f;
            o->timer--;
            if (o->timer == 0)
                o->sub++;
            break;
        case 3:
            o->alpha -= 0.049999997f;
            if (o->alpha < 0.0f)
                o->alpha = 0.0f;
            o->scale.x -= 0.099999994f;
            if (o->scale.x < 0.19999999f)
                o->scale.x = 0.19999999f;
            o->scale.y -= 0.099999994f;
            if (o->scale.y < 0.19999999f) {
                o->scale.y = 0.19999999f;
                o->state++;
            }
            break;
        }
        break;
    case 2:
        obj_destroy(o);
        break;
    }
}
