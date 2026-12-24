/* @unit 0c0bd4fc-0c0bd640 -extra=a=400 */
#define OWN_game_should_end_effects
#define OWN_g_spr_bank_player_fx
#define OWN_obj_part_set_model
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

extern void obj_part_set_model(ObjPart *, void *, int);
extern ResModel g_spr_bank_player_fx[2];
extern int game_should_end_effects(void);


/* Spawns shot 20, an afterimage left behind by Gunrock's shot. */
void fx_spawn_20(GameObject *source)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = source->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_update_20;
        obj->pos = source->pos;
        obj->rot = source->rot;
        obj->vel.x = obj->vel.y = obj->vel.z = 0.0f;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->owner = source;
        obj_part_set_model(obj->part[0], &g_spr_bank_player_fx[source->slot], 0);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        obj->part[0]->color.a = 1.0f;
        obj->count_a = 10;
    }
}

/* Fades the afterimage out over ten frames. It never hits anything. */
void fx_update_20(GameObject *obj)
{
    if (game_should_end_effects() == 1)
        obj->state = -1;
    obj->hit_on[0] = obj->hit_on[1] = obj->hit_on[2] = 2;
    switch (obj->state) {
    case 0:
        if (!((obj->part[0]->color.a = obj->count_a / 10.0f) > 0.0f)) {
            obj->part[0]->color.a = 0.0f;
            obj->state++;
        }
        obj->count_a--;
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
