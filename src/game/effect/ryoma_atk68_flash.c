/* @unit 0c034530-0c034884 -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *part, void *res, int id);
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern char g_spr_bank_player_fx[];
extern Fighter g_players[2];
void fx_tick_ryoma_atk68_flash(GameObject *o);

void fx_spawn_ryoma_atk68_flash(GameObject *owner)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 3, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        o->update = fx_tick_ryoma_atk68_flash;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->alpha = 1.0f;
        o->count_c = 0;

        o->part[0]->active = 1;
        o->part[0]->flags = 0x41F;
        obj_part_set_model(o->part[0], g_spr_bank_player_fx + (signed char)(o->slot * 24), 9);
        o->part[0]->color.a = 1.0f;
        o->part[0]->scale.y = 0.0f;

        o->part[1]->active = 1;
        o->part[1]->flags = 0x41F;
        obj_part_set_model(o->part[1], g_spr_bank_player_fx + (signed char)(o->slot * 24), 10);
        o->part[1]->scale.x = o->part[1]->scale.z = 0.0f;
        o->part[1]->scale.y = 0.0f;
        o->part[1]->color.a = 1.0f;

        o->part[2]->active = 1;
        o->part[2]->flags = 0x41F;
        obj_part_set_model(o->part[2], g_spr_bank_player_fx + (signed char)(o->slot * 24), 24);
        o->part[2]->color.a = 1.0f;
        o->part[2]->scale.y = 0.0f;
    }
}

void fx_tick_ryoma_atk68_flash(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 4;
        thunk_math_mat_get_translate(g_players[o->slot].body[g_players[o->slot].power_form],
                                     &o->pos);
        o->pos.y = g_players[o->slot].ground_height;
    case 1:
        o->part[1]->rot.y += 0x1555;
        o->part[1]->scale.x += 0.099999994f;
        o->part[1]->scale.z += 0.099999994f;
        o->part[0]->rot.y -= 0xE38;
        o->part[0]->scale.x += 0.049999997f;
        o->part[0]->scale.z += 0.049999997f;
        o->part[2]->rot.y += 0x71C;
        o->part[2]->scale.x += 0.0599999987f;
        o->part[2]->scale.z += 0.0599999987f;
        switch (o->sub) {
        case 0:
            o->part[0]->scale.y += 1.0f;
            if (o->part[0]->scale.y > 3.0f)
                o->sub++;
            o->part[2]->scale.y = o->part[0]->scale.y;
            o->part[1]->scale.y += 0.299999982f;
            if (o->part[1]->scale.y > 1.0f)
                o->part[1]->scale.y = 1.0f;
            break;
        case 1:
            o->part[0]->scale.y -= 0.199999988f;
            if (o->part[0]->scale.y <= 0.0f) {
                o->part[0]->scale.y = 0.0f;
                o->state++;
            }
            o->part[2]->scale.y = o->part[0]->scale.y;
            if (o->part[0]->scale.y < 1.0f) {
                o->part[0]->color.a -= 0.099999994f;
                o->part[1]->color.a -= 0.099999994f;
                o->part[2]->color.a -= 0.099999994f;
            }
            break;
        }
        break;
    case 2:
        obj_destroy(o);
        break;
    }
}
