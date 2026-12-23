/* @unit 0c0350e0-0c035444 -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"

extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern char g_spr_bank_player_fx[];
extern GameObject *obj_create(int, int, int, int);
extern void obj_destroy(GameObject *);
extern void obj_part_set_model(ObjPart *, void *, int);
extern int game_should_end_effects(void);
extern float math_sin_angle16(int);
void fx_tick_ryoma_spin_flash(GameObject *o);

void fx_spawn_ryoma_spin_flash(GameObject *owner)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 3, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        o->update = fx_tick_ryoma_spin_flash;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->rot.y = owner->rot.y;
        o->rot.x = -1820;
        o->part[0]->active = 1;
        o->part[0]->flags = 0x41F;
        obj_part_set_model(o->part[0], g_spr_bank_player_fx + (signed char)(o->slot * 24), 19);
        o->part[0]->color.a = 1.0f;
        o->part[1]->active = 1;
        o->part[1]->flags = 0x41F;
        obj_part_set_model(o->part[1], g_spr_bank_player_fx + (signed char)(o->slot * 24), 20);
        o->part[1]->color.a = 1.0f;
        o->part[2]->active = 1;
        o->part[2]->flags = 0x41F;
        obj_part_set_model(o->part[2], g_spr_bank_player_fx + (signed char)(o->slot * 24), 21);
        o->part[2]->color.a = 1.0f;
    }
}

void fx_tick_ryoma_spin_flash(GameObject *o)
{
    if (PLAYER(o->slot)->attack_kind != 4) {
        obj_destroy(o);
        return;
    }
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 0;
    case 1:
        o->pos = PLAYER(o->slot)->pos;
        o->pos.y -= 30.0f;
        o->part[2]->scale.y += 0.099999994f;
        o->part[0]->rot.y += 0x18E3;
        o->part[1]->rot.y += 0x18E3;
        o->part[2]->rot.y -= 0x38E;
        o->timer++;
        switch (o->sub) {
        case 0:
            o->part[0]->scale.y += math_sin_angle16(o->timer << 14) * 0.099999994f;
            o->part[0]->scale.y = o->part[1]->scale.y;
            if (PLAYER(o->slot)->step2 > 1) {
                o->sub++;
                o->count_a = 10;
            }
            if (PLAYER(o->slot)->state_id != 11) {
                o->state++;
            }
            break;
        case 1:
            o->part[0]->color.a -= 0.19999999f;
            if (o->part[0]->color.a < 0.0f) {
                o->part[0]->color.a = 0.0f;
            }
            o->part[1]->color.a = o->part[0]->color.a;
            o->part[2]->color.a -= 0.099999994f;
            if (o->part[2]->color.a < 0.0f) {
                o->part[2]->color.a = 0.0f;
            }
            o->part[2]->color.a = o->part[2]->color.a;
            o->part[2]->scale.z -= 0.099999994f;
            if (o->part[2]->scale.z < 0.0f) {
                o->part[2]->scale.z = 0.0f;
            }
            o->part[2]->scale.x = o->part[2]->scale.z;
            o->part[0]->scale.x += 0.099999994f;
            o->part[1]->scale.z = o->part[1]->scale.x = o->part[0]->scale.z = o->part[0]->scale.x;
            o->count_a--;
            if (o->count_a == 0) {
                o->state++;
            }
            break;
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
