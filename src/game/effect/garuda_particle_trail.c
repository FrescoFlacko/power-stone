/* @unit 0c0be7dc-0c0bed78 -extra=a=400 */

#define OWN_game_should_end_effects
#define OWN_g_spr_bank_player_fx
#define OWN_obj_part_set_model
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

extern void obj_part_set_model(ObjPart *, void *, int);
extern int game_should_end_effects(void);
extern ResModel g_spr_bank_player_fx[2];


/* Spawns Garuda's four-part ground effect: two transparent models and two columns that start at
   zero width. The object's timer and count_a to count_c are the four parts' own timers. */
void fx_spawn_four_particle_trail(GameObject *owner)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 4, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_update_four_particle_trail;
        obj->pos = owner->pos;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->vel.x = obj->vel.y = obj->vel.z = 0.0f;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->owner = owner;
        obj->work_d = 0;
        obj->state = 0;
        obj->sub = 0;
        obj->step = 0;
        obj->step2 = 0;

        obj_part_set_model(obj->part[0], &g_spr_bank_player_fx[owner->slot], 4);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        obj->part[0]->color.a = 1.0f;
        obj->part[0]->scale.x = 1.0f;
        obj->part[0]->scale.y = 0.099999994f;
        obj->part[0]->scale.z = 1.0f;
        obj->part[0]->rot.x = 0;
        obj->part[0]->rot.y = 0;
        obj->part[0]->rot.z = 0;
        obj->timer = 20;

        obj_part_set_model(obj->part[1], &g_spr_bank_player_fx[owner->slot], 5);
        obj->part[1]->active = 1;
        obj->part[1]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        obj->part[1]->color.a = 1.0f;
        obj->part[1]->scale.x = 0.099999994f;
        obj->part[1]->scale.y = 0.099999994f;
        obj->part[1]->scale.z = 0.099999994f;
        obj->part[1]->rot.x = 0;
        obj->part[1]->rot.y = 0;
        obj->part[1]->rot.z = 0;
        obj->count_a = 18;

        obj_part_set_model(obj->part[2], &g_spr_bank_player_fx[owner->slot], 6);
        obj->part[2]->active = 1;
        obj->part[2]->flags = DRAW_POS_ROT_SCALE;
        obj->part[2]->color.a = 1.0f;
        obj->part[2]->scale.x = 0.0f;
        obj->part[2]->scale.y = 1.0f;
        obj->part[2]->scale.z = 0.0f;
        obj->part[2]->rot.x = 0;
        obj->part[2]->rot.y = 0;
        obj->part[2]->rot.z = 0;
        obj->count_b = 1;

        obj_part_set_model(obj->part[3], &g_spr_bank_player_fx[owner->slot], 6);
        obj->part[3]->active = 1;
        obj->part[3]->flags = DRAW_POS_ROT_SCALE;
        obj->part[3]->color.a = 1.0f;
        obj->part[3]->scale.x = 0.0f;
        obj->part[3]->scale.y = 1.0f;
        obj->part[3]->scale.z = 0.0f;
        obj->part[3]->rot.x = 0;
        obj->part[3]->rot.y = 0;
        obj->part[3]->rot.z = 0;
        obj->count_c = 10;
    }
}

/* Animates the four-part trail effect */
void fx_update_four_particle_trail(GameObject *obj)
{
    if (game_should_end_effects() == 1) {
        obj->work_d = -1;
    }
    obj->hit_on[0] = obj->hit_on[1] = obj->hit_on[2] = 2;
    switch (obj->work_d) {
    case 0:
        switch (obj->state) {
        case 0:
            obj->part[0]->scale.x -= 0.049999997f;
            obj->part[0]->scale.y += 0.099999994f;
            obj->part[0]->scale.z -= 0.049999997f;
            if (--obj->timer == 0) {
                obj->part[0]->active = 0;
                obj->state++;
            }
            break;
        case 1:
            break;
        }

        switch (obj->sub) {
        case 0:
            obj->part[1]->scale.x += 0.0199999996f;
            obj->part[1]->scale.y += 0.0199999996f;
            obj->part[1]->scale.z += 0.0199999996f;
            if (obj->count_a-- == 0) {
                obj->count_a = 2;
                obj->sub++;
            }
            break;
        case 1:
            obj->part[1]->scale.x += 0.0199999996f;
            obj->part[1]->scale.y += 0.0199999996f;
            obj->part[1]->scale.z += 0.0199999996f;
            if ((obj->part[1]->color.a = (float)obj->count_a / 2.0f) <= 0.0f) {
                obj->part[1]->color.a = 0.0f;
                obj->part[1]->active = 0;
                obj->sub++;
            }
            obj->count_a--;
            break;
        case 2:
            break;
        }

        switch (obj->step) {
        case 0:
            if (--obj->count_b == 0) {
                obj->count_b = 18;
                obj->step++;
            }
            break;
        case 1:
            obj->part[2]->scale.x += 0.0399999991f;
            obj->part[2]->scale.y += 0.00999999978f;
            obj->part[2]->scale.z += 0.0399999991f;
            obj->part[2]->rot.y += 0x1000;
            if (obj->count_b-- == 0) {
                obj->count_b = 2;
                obj->step++;
            }
            break;
        case 2:
            obj->part[2]->scale.x += 0.0399999991f;
            obj->part[2]->scale.y += 0.00999999978f;
            obj->part[2]->scale.z += 0.0399999991f;
            obj->part[2]->rot.y += 0x1000;
            if ((obj->part[2]->color.a = (float)obj->count_b / 2.0f) <= 0.0f) {
                obj->part[2]->color.a = 0.0f;
                obj->part[2]->active = 0;
                obj->step++;
            }
            obj->count_b--;
            break;
        case 3:
            break;
        }

        switch (obj->step2) {
        case 0:
            if (--obj->count_c == 0) {
                obj->count_c = 18;
                obj->step2++;
            }
            break;
        case 1:
            obj->part[3]->scale.x += 0.0399999991f;
            obj->part[3]->scale.y += 0.00999999978f;
            obj->part[3]->scale.z += 0.0399999991f;
            obj->part[3]->rot.y += 0x1000;
            if (obj->count_c-- == 0) {
                obj->count_c = 2;
                obj->step2++;
            }
            break;
        case 2:
            obj->part[3]->scale.x += 0.0399999991f;
            obj->part[3]->scale.y += 0.00999999978f;
            obj->part[3]->scale.z += 0.0399999991f;
            obj->part[3]->rot.y += 0x1000;
            if ((obj->part[3]->color.a = (float)obj->count_c / 2.0f) <= 0.0f) {
                obj->part[3]->color.a = 0.0f;
                obj->part[3]->active = 0;
                obj->work_d = 10;
                obj->step2++;
            }
            obj->count_c--;
            break;
        case 3:
            break;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
