/* @unit 0c034884-0c034bfc -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"

extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern char g_spr_bank_player_fx[];
extern GameObject *obj_create(int, int, int, int);
extern void obj_destroy(GameObject *);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
void fx_tick_ryoma_atk2_flash(GameObject *o);

void fx_spawn_ryoma_atk2_flash(GameObject *owner)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 3, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->flags = 33;
        o->prio = 25;
        o->update = fx_tick_ryoma_atk2_flash;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->part[0]->active = 1;
        o->part[0]->flags = 31;
        obj_part_set_model(o->part[0], g_spr_bank_player_fx + (signed char)(o->slot * 24), 11);
        o->part[0]->scale.x = o->part[0]->scale.y = o->part[0]->scale.z = 0.0f;
        o->part[0]->pos.z = 100.0f;
        o->part[1]->active = 1;
        o->part[1]->flags = 31;
        obj_part_set_model(o->part[1], g_spr_bank_player_fx + (signed char)(o->slot * 24), 12);
        o->part[1]->scale.x = o->part[1]->scale.y = o->part[1]->scale.z = 0.0f;
        o->part[1]->pos.z = 105.0f;
        o->part[2]->active = 1;
        o->part[2]->flags = 31;
        obj_part_set_model(o->part[2], g_spr_bank_player_fx + (signed char)(o->slot * 24), 23);
        o->part[2]->scale.x = o->part[2]->scale.y = o->part[2]->scale.z = 0.0f;
        o->part[2]->pos.z = 102.0f;
    }
}

void fx_tick_ryoma_atk2_flash(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 4;
        thunk_math_mat_get_translate(PLAYER(o->slot)->body[PLAYER(o->slot)->power_form], &o->pos);
    case 1:
        switch (o->sub) {
        case 0:
            o->part[0]->rot.z += 0x222;
            o->part[2]->rot.z = o->part[0]->rot.z;
            o->part[0]->scale.z += 1.0f;
            o->part[1]->scale.x = o->part[1]->scale.y = o->part[1]->scale.z = o->part[2]->scale.x =
                o->part[2]->scale.y = o->part[2]->scale.z = o->part[0]->scale.x =
                    o->part[0]->scale.y = o->part[0]->scale.z;
            if (o->part[0]->scale.z >= 2.0f) {
                o->sub++;
            }
            break;
        case 1:
            o->part[0]->rot.z += 0x222;
            o->part[2]->rot.z = o->part[0]->rot.z;
            o->part[1]->scale.z -= 0.5f;
            if (o->part[1]->scale.z < 0.0f) {
                o->part[1]->scale.z = 0.0f;
            }
            o->part[1]->scale.x = o->part[1]->scale.y = o->part[1]->scale.z;
            o->part[2]->scale.z -= 0.049999997f;
            if (o->part[2]->scale.z < 0.0f) {
                o->part[2]->scale.z = 0.0f;
            }
            o->part[2]->scale.x = o->part[2]->scale.y = o->part[2]->scale.z;
            o->part[0]->scale.z -= 0.099999994f;
            if (o->part[0]->scale.z < 0.0f) {
                o->part[0]->scale.z = 0.0f;
                o->sub++;
            }
            o->part[0]->scale.x = o->part[0]->scale.y = o->part[0]->scale.z;
            break;
        case 2:
            o->part[0]->rot.z += 0x888;
            o->part[2]->scale.z -= 0.099999994f;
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
