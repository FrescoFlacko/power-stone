/* @unit 0c0367e4-0c036a6c -extra=a=400 */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern int game_should_end_effects(void);
extern float math_sin_angle16(int a);
extern float math_cos_angle16(int a);
void obj_tick_wangtang_shot_impact(GameObject *o);

/* Spawns a flat ring at the shot's position and angle; a nonzero k makes it larger. */
void obj_spawn_wangtang_shot_impact(GameObject *owner, char k)
{
    GameObject *obj;
    float scale;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = owner->slot;
        obj->update = obj_tick_wangtang_shot_impact;
        obj->owner = owner;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->pos.x = owner->pos.x;
        obj->pos.y = owner->pos.y;
        obj->pos.z = owner->pos.z;
        obj->rot.x = owner->rot.x;
        obj->rot.y = owner->rot.y;
        obj->rot.z = owner->rot.z;
        scale = k == 0 ? 1.5f : 2.25f;
        obj_part_set_model(
            obj->part[0],
            ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * SPR_BANK_SIZE), 6);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE;
        obj->part[0]->scale.x = scale;
        obj->part[0]->scale.y = scale;
        obj->part[0]->scale.z = 0.0f;
    }
}

/* Flies the ring forwards at 50 units a frame while it stretches. At a wall or after 60 frames it
   stops and shrinks away. */
void obj_tick_wangtang_shot_impact(GameObject *obj)
{
    ObjPart **part_slot;

    if (game_should_end_effects())
        obj->state = 4;
    switch (obj->state) {
    case 0:
        obj->vel.x = math_sin_angle16(HEADING_BASE - obj->rot.x) *
                     math_cos_angle16(HEADING_BASE - obj->rot.y) * 50.0f;
        obj->vel.y = math_cos_angle16(HEADING_BASE - obj->rot.x) * 50.0f;
        obj->vel.z = math_sin_angle16(HEADING_BASE - obj->rot.x) *
                     math_sin_angle16(HEADING_BASE - obj->rot.y) * 50.0f;
        obj->special_flag = 2;
        obj->timer = 60;
        obj->state++;
    case 1:
        if (obj->nwalls || --obj->timer == 0) {
            obj->pos.x -= obj->vel.x;
            obj->pos.y += obj->vel.y;
            obj->pos.z -= obj->vel.z;
            part_slot = obj->part;
            (*part_slot)->scale.z -= 0.024999999f;
            obj->timer = 60;
            obj->state++;
        } else {
            obj->pos.x += obj->vel.x;
            obj->pos.y -= obj->vel.y;
            obj->pos.z += obj->vel.z;
            part_slot = obj->part;
            (*part_slot)->scale.z += 0.024999999f;
        }
        break;
    case 2:
        part_slot = obj->part;
        (*part_slot)->scale.z -= 0.024999999f;
        if (obj->part[0]->scale.z < 0.0f || --obj->timer == 0)
            obj->state++;
        break;
    case 3:
    case 4:
        obj_destroy(obj);
        break;
    }
}
