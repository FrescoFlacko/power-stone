/* @unit 0c0bf86e-0c0bfecc @fill 00 -extra=a=400 -macsave=1 */

#define OWN_g_players
#include "game/globals.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))

extern int game_should_end_effects(GameObject *o);
extern void obj_destroy(GameObject *o);
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);

void fx_garuda_throw_follow_body(GameObject *o);
void fx_garuda_throw_follow_part4(GameObject *o);

void fx_update_garuda_throw_fx(GameObject *o)
{
    if (game_should_end_effects(o) == 1) {
        o->state = -1;
    }
    o->hit_on[0] = o->hit_on[1] = o->hit_on[2] = 2;
    switch (o->state) {
    case 0:
        switch (o->sub) {
        case 0:
            fx_garuda_throw_follow_body(o);
            o->rot.y += 0x800;
            if (--o->timer == 0) {
                o->timer = 30;
                o->sub++;
            }
            break;
        case 1:
            o->rot.y += 0x800;
            o->part[0]->color.r = o->timer / 30.0f;
            o->part[0]->color.g = o->timer / 30.0f;
            if ((o->part[0]->color.b = o->timer / 30.0f) <= 0.0f) {
                o->state = 10;
            }
            o->timer--;
            break;
        }
        break;
    case 1:
        switch (o->sub) {
        case 0:
            o->rot.y += 0x4000;
            o->scale.x += 0.0199999996f;
            o->scale.z += 0.0199999996f;
            o->part[0]->color.r = o->timer / 20.0f;
            o->part[0]->color.g = o->timer / 20.0f;
            if ((o->part[0]->color.b = o->timer / 20.0f) <= 0.0f) {
                o->state = 10;
            }
            o->timer--;
            break;
        }
        break;
    case 2:
        switch (o->sub) {
        case 0:
            o->count_a = 2;
            o->sub++;
        case 1:
            o->scale.x += 0.5f;
            o->scale.z += 0.5f;
            if (--o->count_a == 0) {
                o->count_a = 2;
                o->sub++;
            }
            break;
        case 2:
            if (--o->count_a == 0) {
                o->count_a = 3;
                o->sub++;
            }
            break;
        case 3:
            o->scale.x -= 0.5f;
            o->scale.z -= 0.5f;
            if (--o->count_a == 0) {
                o->count_a = 2;
                o->sub++;
            }
            break;
        case 4:
            o->scale.x += 0.0199999996f;
            o->scale.z += 0.0199999996f;
            o->part[0]->color.r = o->timer / 60.0f;
            o->part[0]->color.g = o->timer / 60.0f;
            if ((o->part[0]->color.b = o->timer / 60.0f) <= 0.0f) {
                o->state = 10;
            }
            o->timer--;
            break;
        }
        o->rot.y += 0x200;
        break;
    case 3:
        switch (o->sub) {
        case 0:
            o->count_a = 2;
            o->sub++;
        case 1:
            o->scale.x += 0.5f;
            o->scale.z += 0.5f;
            if (--o->count_a == 0) {
                o->count_a = 2;
                o->sub++;
            }
            break;
        case 2:
            if (--o->count_a == 0) {
                o->count_a = 3;
                o->sub++;
            }
            break;
        case 3:
            o->scale.x -= 0.5f;
            o->scale.z -= 0.5f;
            if (--o->count_a == 0) {
                o->count_a = 2;
                o->sub++;
            }
            break;
        case 4:
            o->scale.x += 0.0199999996f;
            o->scale.z += 0.0199999996f;
            o->part[0]->color.r = o->timer / 60.0f;
            o->part[0]->color.g = o->timer / 60.0f;
            if ((o->part[0]->color.b = o->timer / 60.0f) <= 0.0f) {
                o->state = 10;
            }
            o->timer--;
            break;
        }
        o->rot.y += 0x400;
        break;
    case 4:
        switch (o->sub) {
        case 0:
            o->rot.y += 0x200;
            o->scale.x -= 0.00999999978f;
            o->scale.z -= 0.00999999978f;
            if (--o->timer == 0) {
                o->sub++;
                o->timer = 30;
            }
            break;
        case 1:
            o->rot.y += 0x400;
            o->scale.x -= 0.0199999996f;
            o->scale.z -= 0.0199999996f;
            if ((o->part[0]->color.a = o->timer / 30.0f) <= 0.0f) {
                o->state = 10;
            }
            o->timer--;
            break;
        }
        break;
    case 5:
        switch (o->sub) {
        case 0:
            o->rot.y += 0x400;
            o->scale.x += 0.0299999993f;
            o->scale.z += 0.0299999993f;
            o->scale.y -= 0.00999999978f;
            if ((o->part[0]->color.a = o->timer / 60.0f) <= 0.0f) {
                o->state = 10;
            }
            o->timer--;
            break;
        }
        break;
    case 6:
        switch (o->sub) {
        case 0:
            o->scale.x -= 0.00999999978f;
            o->scale.z -= 0.00999999978f;
            o->scale.y = o->scale.y + 0.00999999978f;
            if ((o->part[0]->color.a = o->timer / 60.0f) <= 0.0f) {
                o->state = 10;
            }
            o->timer--;
            break;
        }
        break;
    case 7:
        switch (o->sub) {
        case 0:
            o->vel.x += 0.000999999931f;
            o->vel.y += 0.000999999931f;
            o->vel.z += 0.000999999931f;
            o->scale.x += o->vel.x;
            o->scale.y += o->vel.y;
            o->scale.z += o->vel.z;
            o->part[0]->color.r = o->timer / 60.0f;
            o->part[0]->color.g = o->timer / 60.0f;
            if ((o->part[0]->color.b = o->timer / 60.0f) <= 0.0f) {
                o->state = 10;
            }
            o->timer--;
            break;
        }
        break;
    case 8:
        switch (o->sub) {
        case 0:
            fx_garuda_throw_follow_part4(o);
            o->scale.x -= 0.0399999991f;
            o->scale.y += 0.0199999996f;
            o->scale.z -= 0.0399999991f;
            o->part[0]->color.r = o->timer / 20.0f;
            o->part[0]->color.g = o->timer / 20.0f;
            if ((o->part[0]->color.b = o->timer / 20.0f) <= 0.0f) {
                o->state = 10;
            }
            o->timer--;
            break;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void fx_garuda_throw_follow_body(GameObject *o)
{
    Fighter *p = (Fighter *)o->owner;
    thunk_math_mat_get_translate(&PLAYER(p->slot)->body[PLAYER(p->slot)->power_form][2], &o->pos);
    o->pos.x = p->pos.x;
    o->pos.z = p->pos.z;
}

void fx_garuda_throw_follow_part4(GameObject *o)
{
    Fighter *p = (Fighter *)o->owner;
    thunk_math_mat_get_translate(&PLAYER(p->slot)->body[PLAYER(p->slot)->power_form][4], &o->pos);
}
