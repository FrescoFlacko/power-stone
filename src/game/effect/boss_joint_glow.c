/* @unit 0c041574-0c0416d8 -macsave=1 -extra=a=400 */
#define OWN_g_players
#include "game/globals.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_part_set_model(ObjPart *part, void *res, int id);
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern float math_sin_angle16(int a);
void fx_tick_player_part_glow(GameObject *o);

void fx_spawn_player_part_glow(GameObject *owner)
{
    GameObject *o;
    ObjPart *p;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->flags = 33;
        o->prio = 25;
        o->update = fx_tick_player_part_glow;
        o->pos = k_fx_spawn_player_part_glow_pos;
        o->scale = k_fx_spawn_player_part_glow_scale;
        o->rot = k_fx_spawn_player_part_glow_rot;
        o->attach_mtx = 0;
        o->owner = owner;
        o->timer = 0;
        p = o->part[0];
        p->active = 1;
        obj_part_set_model(p, ((char *)g_spr_bank_player_fx) + (signed char)(o->slot * 24), 24);
        p->flags = 31;
        p->pos.z = 150.0f;
    }
}

void fx_tick_player_part_glow(GameObject *o)
{
    ObjPart *p;

    thunk_math_mat_get_translate(&PLAYER(o->slot)->body[PLAYER(o->slot)->power_form][4], &o->pos);
    p = o->part[0];
    p->scale.x = p->scale.y = math_sin_angle16(o->timer) / 2.0f + 0.5f;
    o->timer = (o->timer + 0x400) & 0x7FFF;
}
