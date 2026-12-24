/* @unit 0c0bf86e-0c0bfecc @fill 00 -extra=a=400 -macsave=1 */

#define OWN_g_players
#include "game/globals.h"
#include "../include/ps1_constants.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))

extern int game_should_end_effects(GameObject *o);
extern void obj_destroy(GameObject *o);
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);

void fx_garuda_throw_follow_body(GameObject *o);
void fx_garuda_throw_follow_part4(GameObject *o);

/* Animates Garuda's throw effects by kind */
void fx_update_garuda_throw_fx(GameObject *obj)
{
    if (game_should_end_effects(obj) == 1) {
        obj->state = -1;
    }
    obj->hit_on[0] = obj->hit_on[1] = obj->hit_on[2] = 2;
    switch (obj->state) {
    case 0:
        switch (obj->sub) {
        case 0:
            fx_garuda_throw_follow_body(obj);
            obj->rot.y += 0x800;
            if (--obj->timer == 0) {
                obj->timer = 30;
                obj->sub++;
            }
            break;
        case 1:
            obj->rot.y += 0x800;
            obj->part[0]->color.r = obj->timer / 30.0f;
            obj->part[0]->color.g = obj->timer / 30.0f;
            if ((obj->part[0]->color.b = obj->timer / 30.0f) <= 0.0f) {
                obj->state = 10;
            }
            obj->timer--;
            break;
        }
        break;
    case 1:
        switch (obj->sub) {
        case 0:
            obj->rot.y += ANGLE_90;
            obj->scale.x += 0.0199999996f;
            obj->scale.z += 0.0199999996f;
            obj->part[0]->color.r = obj->timer / 20.0f;
            obj->part[0]->color.g = obj->timer / 20.0f;
            if ((obj->part[0]->color.b = obj->timer / 20.0f) <= 0.0f) {
                obj->state = 10;
            }
            obj->timer--;
            break;
        }
        break;
    case 2:
        switch (obj->sub) {
        case 0:
            obj->count_a = 2;
            obj->sub++;
        case 1:
            obj->scale.x += 0.5f;
            obj->scale.z += 0.5f;
            if (--obj->count_a == 0) {
                obj->count_a = 2;
                obj->sub++;
            }
            break;
        case 2:
            if (--obj->count_a == 0) {
                obj->count_a = 3;
                obj->sub++;
            }
            break;
        case 3:
            obj->scale.x -= 0.5f;
            obj->scale.z -= 0.5f;
            if (--obj->count_a == 0) {
                obj->count_a = 2;
                obj->sub++;
            }
            break;
        case 4:
            obj->scale.x += 0.0199999996f;
            obj->scale.z += 0.0199999996f;
            obj->part[0]->color.r = obj->timer / 60.0f;
            obj->part[0]->color.g = obj->timer / 60.0f;
            if ((obj->part[0]->color.b = obj->timer / 60.0f) <= 0.0f) {
                obj->state = 10;
            }
            obj->timer--;
            break;
        }
        obj->rot.y += 0x200;
        break;
    case 3:
        switch (obj->sub) {
        case 0:
            obj->count_a = 2;
            obj->sub++;
        case 1:
            obj->scale.x += 0.5f;
            obj->scale.z += 0.5f;
            if (--obj->count_a == 0) {
                obj->count_a = 2;
                obj->sub++;
            }
            break;
        case 2:
            if (--obj->count_a == 0) {
                obj->count_a = 3;
                obj->sub++;
            }
            break;
        case 3:
            obj->scale.x -= 0.5f;
            obj->scale.z -= 0.5f;
            if (--obj->count_a == 0) {
                obj->count_a = 2;
                obj->sub++;
            }
            break;
        case 4:
            obj->scale.x += 0.0199999996f;
            obj->scale.z += 0.0199999996f;
            obj->part[0]->color.r = obj->timer / 60.0f;
            obj->part[0]->color.g = obj->timer / 60.0f;
            if ((obj->part[0]->color.b = obj->timer / 60.0f) <= 0.0f) {
                obj->state = 10;
            }
            obj->timer--;
            break;
        }
        obj->rot.y += 0x400;
        break;
    case 4:
        switch (obj->sub) {
        case 0:
            obj->rot.y += 0x200;
            obj->scale.x -= 0.00999999978f;
            obj->scale.z -= 0.00999999978f;
            if (--obj->timer == 0) {
                obj->sub++;
                obj->timer = 30;
            }
            break;
        case 1:
            obj->rot.y += 0x400;
            obj->scale.x -= 0.0199999996f;
            obj->scale.z -= 0.0199999996f;
            if ((obj->part[0]->color.a = obj->timer / 30.0f) <= 0.0f) {
                obj->state = 10;
            }
            obj->timer--;
            break;
        }
        break;
    case 5:
        switch (obj->sub) {
        case 0:
            obj->rot.y += 0x400;
            obj->scale.x += 0.0299999993f;
            obj->scale.z += 0.0299999993f;
            obj->scale.y -= 0.00999999978f;
            if ((obj->part[0]->color.a = obj->timer / 60.0f) <= 0.0f) {
                obj->state = 10;
            }
            obj->timer--;
            break;
        }
        break;
    case 6:
        switch (obj->sub) {
        case 0:
            obj->scale.x -= 0.00999999978f;
            obj->scale.z -= 0.00999999978f;
            obj->scale.y = obj->scale.y + 0.00999999978f;
            if ((obj->part[0]->color.a = obj->timer / 60.0f) <= 0.0f) {
                obj->state = 10;
            }
            obj->timer--;
            break;
        }
        break;
    case 7:
        switch (obj->sub) {
        case 0:
            obj->vel.x += 0.000999999931f;
            obj->vel.y += 0.000999999931f;
            obj->vel.z += 0.000999999931f;
            obj->scale.x += obj->vel.x;
            obj->scale.y += obj->vel.y;
            obj->scale.z += obj->vel.z;
            obj->part[0]->color.r = obj->timer / 60.0f;
            obj->part[0]->color.g = obj->timer / 60.0f;
            if ((obj->part[0]->color.b = obj->timer / 60.0f) <= 0.0f) {
                obj->state = 10;
            }
            obj->timer--;
            break;
        }
        break;
    case 8:
        switch (obj->sub) {
        case 0:
            fx_garuda_throw_follow_part4(obj);
            obj->scale.x -= 0.0399999991f;
            obj->scale.y += 0.0199999996f;
            obj->scale.z -= 0.0399999991f;
            obj->part[0]->color.r = obj->timer / 20.0f;
            obj->part[0]->color.g = obj->timer / 20.0f;
            if ((obj->part[0]->color.b = obj->timer / 20.0f) <= 0.0f) {
                obj->state = 10;
            }
            obj->timer--;
            break;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

/* Garuda's throw effect: follows part 2 of the fighter */
void fx_garuda_throw_follow_body(GameObject *obj)
{
    Fighter *fighter = (Fighter *)obj->owner;
    thunk_math_mat_get_translate(&PLAYER(fighter->slot)->body[PLAYER(fighter->slot)->power_form][2],
                                 &obj->pos);
    obj->pos.x = fighter->pos.x;
    obj->pos.z = fighter->pos.z;
}

/* Garuda's throw effect: follows part 4 of the fighter */
void fx_garuda_throw_follow_part4(GameObject *obj)
{
    Fighter *fighter = (Fighter *)obj->owner;
    thunk_math_mat_get_translate(&PLAYER(fighter->slot)->body[PLAYER(fighter->slot)->power_form][4],
                                 &obj->pos);
}
