/* @unit 0c033670-0c033990 -extra=a=400 -macsave=1 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern char g_spr_bank_player_fx[];
#define SPR(n) (g_spr_bank_player_fx + (signed char)((n)*24))
void fx_tick_ryoma_mode21(GameObject *o);

void fx_spawn_ryoma_mode21(GameObject *owner)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 3, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->flags = 33;
        o->prio = 25;
        o->update = fx_tick_ryoma_mode21;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->part[0]->active = 1;
        o->part[0]->flags = 31;
        obj_part_set_model(o->part[0], SPR(o->slot), 11);
        o->part[0]->scale.x = o->part[0]->scale.y = o->part[0]->scale.z = 0.0f;
        o->part[0]->pos.z = 100.0f;
        o->part[1]->active = 1;
        o->part[1]->flags = 31;
        obj_part_set_model(o->part[1], SPR(o->slot), 12);
        o->part[1]->scale.x = o->part[1]->scale.y = o->part[1]->scale.z = 0.0f;
        o->part[1]->pos.z = 105.0f;
        o->part[2]->active = 1;
        o->part[2]->flags = 31;
        obj_part_set_model(o->part[2], SPR(o->slot), 23);
        o->part[2]->scale.x = o->part[2]->scale.y = o->part[2]->scale.z = 0.0f;
        o->part[2]->pos.z = 102.0f;
    }
}

void fx_tick_ryoma_mode21(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 4;
        thunk_math_mat_get_translate(&PLAYER(o->slot)->body[PLAYER(o->slot)->power_form][12],
                                     &o->pos);
    case 1:
        o->part[0]->rot.z += 546;
        o->part[2]->rot.z = o->part[0]->rot.z;
        switch (o->sub) {
        case 0:
            o->part[0]->scale.z += 0.099999994f;
            o->part[1]->scale.x = o->part[1]->scale.y = o->part[1]->scale.z = o->part[2]->scale.x =
                o->part[2]->scale.y = o->part[2]->scale.z = o->part[0]->scale.x =
                    o->part[0]->scale.y = o->part[0]->scale.z;
            if (o->part[0]->scale.z >= 0.39999998f)
                o->sub++;
            break;
        case 1:
            o->part[1]->scale.z -= 0.099999994f;
            if (o->part[1]->scale.z < 0.0f)
                o->part[1]->scale.z = 0.0f;
            o->part[1]->scale.x = o->part[1]->scale.y = o->part[1]->scale.z;
            o->part[0]->scale.z -= 0.02f;
            if (o->part[0]->scale.z < 0.0f)
                o->part[0]->scale.z = 0.0f;
            o->part[0]->scale.x = o->part[0]->scale.y = o->part[0]->scale.z;
            o->part[2]->scale.z -= 0.01f;
            if (o->part[2]->scale.z < 0.0f) {
                o->part[2]->scale.z = 0.0f;
                o->state++;
            }
            o->part[2]->scale.x = o->part[2]->scale.y = o->part[2]->scale.z;
            break;
        }
        break;
    case 2:
        obj_destroy(o);
        break;
    }
}
