/* @unit 0c035444-0c0355cc -macsave=1 -extra=a=400 */

#define OWN_g_players
#include "game/globals.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);

void fx_tick_ryoma_joint_flash(GameObject *o);

void fx_spawn_ryoma_joint_flash(GameObject *owner)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->flags = 0x21f;
        o->prio = 25;
        o->update = fx_tick_ryoma_joint_flash;
        o->rot = owner->rot;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->tint.x = o->tint.y = o->tint.z = 1.0f;
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
        obj_part_set_model(o->part[0], ((char *)g_spr_bank_player_fx) + (signed char)(o->slot * 24),
                           22);
    }
}

void fx_tick_ryoma_joint_flash(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 10;
        thunk_math_mat_get_translate(&PLAYER(o->slot)->body[PLAYER(o->slot)->power_form][1],
                                     &o->pos);
    case 1:
        o->scale.x += 0.049999997f;
        o->scale.z += 0.049999997f;
        o->timer--;
        if (o->timer == 0) {
            o->state++;
        }
        if (o->timer < 6) {
            o->tint.x = o->tint.y = o->tint.z -= 0.14999999f;
        }
        break;
    case 2:
        obj_destroy(o);
        break;
    }
}
