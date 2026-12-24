/* @unit 0c0416d8-0c041820 -extra=a=400 */

#define OWN_game_should_end_effects
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

extern int game_should_end_effects(GameObject *o);

/* Leaves a copy of the owner's model at the owner's position, turned a quarter turn around X. */
void fx_spawn_boss_spinning_debris(GameObject *owner)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_boss_spinning_debris;
        obj->pos = owner->pos;
        obj->rot = owner->rot;
        obj->vel.x = obj->vel.y = obj->vel.z = 0.0f;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj_part_set_model(
            obj->part[0],
            ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * SPR_BANK_SIZE), 0);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        obj->part[0]->color.a = 1.0f;
        obj->part[0]->rot.x += ANGLE_90;
        obj->owner = owner;
        obj->state = 0;
        obj->count_a = 4;
    }
}

/* Fades the copy out over four frames and destroys it. */
void fx_tick_boss_spinning_debris(GameObject *obj)
{
    if (game_should_end_effects(obj) == 1) {
        obj->state = -1;
    }
    switch (obj->state) {
    case 0:
        if ((obj->part[0]->color.a = (float)obj->count_a / 4.0f) <= 0.0f) {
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
