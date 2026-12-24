/* @unit 0c041574-0c0416d8 -macsave=1 -extra=a=400 */
#define OWN_g_players
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_part_set_model(ObjPart *part, void *res, int id);
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern float math_sin_angle16(int a);
void fx_tick_player_part_glow(GameObject *o);

/* Spawns the pulsing glow attached to part 4 of a fighter */
void fx_spawn_player_part_glow(GameObject *owner)
{
    GameObject *obj;
    ObjPart *part;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS | DRAW_BILLBOARD;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_player_part_glow;
        obj->pos = k_fx_spawn_player_part_glow_pos;
        obj->scale = k_fx_spawn_player_part_glow_scale;
        obj->rot = k_fx_spawn_player_part_glow_rot;
        obj->attach_mtx = 0;
        obj->owner = owner;
        obj->timer = 0;
        part = obj->part[0];
        part->active = 1;
        obj_part_set_model(
            part, ((char *)g_spr_bank_player_fx) + (signed char)(obj->slot * SPR_BANK_SIZE), 24);
        part->flags = DRAW_POS_ROT_SCALE;
        part->pos.z = 150.0f;
    }
}

/* Follows a fighter part and pulses the glow size */
void fx_tick_player_part_glow(GameObject *obj)
{
    ObjPart *part;

    thunk_math_mat_get_translate(&PLAYER(obj->slot)->body[PLAYER(obj->slot)->power_form][4],
                                 &obj->pos);
    part = obj->part[0];
    part->scale.x = part->scale.y = math_sin_angle16(obj->timer) / 2.0f + 0.5f;
    obj->timer = (obj->timer + 0x400) & 0x7FFF;
}
