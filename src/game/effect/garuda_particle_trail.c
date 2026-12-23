/* @unit 0c0be7dc-0c0bed78 -extra=a=400 */

#define OWN_game_should_end_effects
#define OWN_g_spr_bank_player_fx
#define OWN_obj_part_set_model
#include "game/globals.h"
#include "game/protos.h"

extern void obj_part_set_model(ObjPart *, void *, int);
extern int game_should_end_effects(void);
extern ResModel g_spr_bank_player_fx[2];


void fx_spawn_four_particle_trail(GameObject *owner)
{
    GameObject *o;

    if ((o = obj_create(1, 1, 4, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        o->update = fx_update_four_particle_trail;
        o->pos = owner->pos;
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->vel.x = o->vel.y = o->vel.z = 0.0f;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->owner = owner;
        o->f0f = 0;
        o->state = 0;
        o->sub = 0;
        o->step = 0;
        o->step2 = 0;

        obj_part_set_model(o->part[0], &g_spr_bank_player_fx[owner->slot], 4);
        o->part[0]->active = 1;
        o->part[0]->flags = 1055;
        o->part[0]->color.a = 1.0f;
        o->part[0]->scale.x = 1.0f;
        o->part[0]->scale.y = 0.099999994f;
        o->part[0]->scale.z = 1.0f;
        o->part[0]->rot.x = 0;
        o->part[0]->rot.y = 0;
        o->part[0]->rot.z = 0;
        o->timer = 20;

        obj_part_set_model(o->part[1], &g_spr_bank_player_fx[owner->slot], 5);
        o->part[1]->active = 1;
        o->part[1]->flags = 1055;
        o->part[1]->color.a = 1.0f;
        o->part[1]->scale.x = 0.099999994f;
        o->part[1]->scale.y = 0.099999994f;
        o->part[1]->scale.z = 0.099999994f;
        o->part[1]->rot.x = 0;
        o->part[1]->rot.y = 0;
        o->part[1]->rot.z = 0;
        o->count_a = 18;

        obj_part_set_model(o->part[2], &g_spr_bank_player_fx[owner->slot], 6);
        o->part[2]->active = 1;
        o->part[2]->flags = 31;
        o->part[2]->color.a = 1.0f;
        o->part[2]->scale.x = 0.0f;
        o->part[2]->scale.y = 1.0f;
        o->part[2]->scale.z = 0.0f;
        o->part[2]->rot.x = 0;
        o->part[2]->rot.y = 0;
        o->part[2]->rot.z = 0;
        o->count_b = 1;

        obj_part_set_model(o->part[3], &g_spr_bank_player_fx[owner->slot], 6);
        o->part[3]->active = 1;
        o->part[3]->flags = 31;
        o->part[3]->color.a = 1.0f;
        o->part[3]->scale.x = 0.0f;
        o->part[3]->scale.y = 1.0f;
        o->part[3]->scale.z = 0.0f;
        o->part[3]->rot.x = 0;
        o->part[3]->rot.y = 0;
        o->part[3]->rot.z = 0;
        o->count_c = 10;
    }
}

void fx_update_four_particle_trail(GameObject *o)
{
    if (game_should_end_effects() == 1) {
        o->f0f = -1;
    }
    o->hit_on[0] = o->hit_on[1] = o->hit_on[2] = 2;
    switch (o->f0f) {
    case 0:
        switch (o->state) {
        case 0:
            o->part[0]->scale.x -= 0.049999997f;
            o->part[0]->scale.y += 0.099999994f;
            o->part[0]->scale.z -= 0.049999997f;
            if (--o->timer == 0) {
                o->part[0]->active = 0;
                o->state++;
            }
            break;
        case 1:
            break;
        }

        switch (o->sub) {
        case 0:
            o->part[1]->scale.x += 0.0199999996f;
            o->part[1]->scale.y += 0.0199999996f;
            o->part[1]->scale.z += 0.0199999996f;
            if (o->count_a-- == 0) {
                o->count_a = 2;
                o->sub++;
            }
            break;
        case 1:
            o->part[1]->scale.x += 0.0199999996f;
            o->part[1]->scale.y += 0.0199999996f;
            o->part[1]->scale.z += 0.0199999996f;
            if ((o->part[1]->color.a = (float)o->count_a / 2.0f) <= 0.0f) {
                o->part[1]->color.a = 0.0f;
                o->part[1]->active = 0;
                o->sub++;
            }
            o->count_a--;
            break;
        case 2:
            break;
        }

        switch (o->step) {
        case 0:
            if (--o->count_b == 0) {
                o->count_b = 18;
                o->step++;
            }
            break;
        case 1:
            o->part[2]->scale.x += 0.0399999991f;
            o->part[2]->scale.y += 0.00999999978f;
            o->part[2]->scale.z += 0.0399999991f;
            o->part[2]->rot.y += 0x1000;
            if (o->count_b-- == 0) {
                o->count_b = 2;
                o->step++;
            }
            break;
        case 2:
            o->part[2]->scale.x += 0.0399999991f;
            o->part[2]->scale.y += 0.00999999978f;
            o->part[2]->scale.z += 0.0399999991f;
            o->part[2]->rot.y += 0x1000;
            if ((o->part[2]->color.a = (float)o->count_b / 2.0f) <= 0.0f) {
                o->part[2]->color.a = 0.0f;
                o->part[2]->active = 0;
                o->step++;
            }
            o->count_b--;
            break;
        case 3:
            break;
        }

        switch (o->step2) {
        case 0:
            if (--o->count_c == 0) {
                o->count_c = 18;
                o->step2++;
            }
            break;
        case 1:
            o->part[3]->scale.x += 0.0399999991f;
            o->part[3]->scale.y += 0.00999999978f;
            o->part[3]->scale.z += 0.0399999991f;
            o->part[3]->rot.y += 0x1000;
            if (o->count_c-- == 0) {
                o->count_c = 2;
                o->step2++;
            }
            break;
        case 2:
            o->part[3]->scale.x += 0.0399999991f;
            o->part[3]->scale.y += 0.00999999978f;
            o->part[3]->scale.z += 0.0399999991f;
            o->part[3]->rot.y += 0x1000;
            if ((o->part[3]->color.a = (float)o->count_c / 2.0f) <= 0.0f) {
                o->part[3]->color.a = 0.0f;
                o->part[3]->active = 0;
                o->f0f = 10;
                o->step2++;
            }
            o->count_c--;
            break;
        case 3:
            break;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}
