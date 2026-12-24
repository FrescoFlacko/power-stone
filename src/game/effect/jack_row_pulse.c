/* @unit 0c0387ec-0c038a0c -extra=a=400 */
#define OWN_game_should_end_effects
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

extern int game_should_end_effects(GameObject *o);

/* Spawns the pulse model that belongs to Jack's model row, at zero size. */
void fx_spawn_jack_row_pulse(GameObject *owner)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = owner->slot;
        obj->update = fx_tick_jack_row_pulse;
        obj->owner = owner;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->pos.x = owner->pos.x;
        obj->pos.y = owner->pos.y;
        obj->pos.z = owner->pos.z;
        obj->rot.x = owner->rot.x;
        obj->rot.y = owner->rot.y;
        obj->rot.z = owner->rot.z;
        obj->scale.x = owner->scale.x;
        obj->scale.y = owner->scale.y;
        obj->scale.z = owner->scale.z;
        obj_part_set_model(
            obj->part[0],
            ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * SPR_BANK_SIZE), 10);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE;
        obj->part[0]->pos.x = 0.0f;
        obj->part[0]->pos.y = 0.0f;
        obj->part[0]->pos.z = 0.0f;
        obj->part[0]->scale.x = 0.0f;
        obj->part[0]->scale.y = 0.0f;
        obj->part[0]->scale.z = 0.0f;
        obj->part[0]->rot.x = 0;
        obj->part[0]->rot.y = 0;
        obj->part[0]->rot.z = 0;
    }
}

/* Raises the pulse as a thin column, flattens it outwards, then turns it slowly until the model
   row starts to fade and lowers it into the ground. */
void fx_tick_jack_row_pulse(GameObject *obj)
{
    if (game_should_end_effects(obj)) {
        obj->state = 6;
    }
    switch (obj->state) {
    case 0:
        obj->part[0]->scale.x += 0.01f;
        obj->part[0]->scale.z += 0.01f;
        obj->timer = 20;
        obj->state++;
        break;
    case 1:
        obj->part[0]->scale.y += 0.099999994f;
        if (--obj->timer == 0) {
            obj->timer = 10;
            obj->state++;
        }
        break;
    case 2:
        obj->part[0]->scale.x += 0.099999994f;
        obj->part[0]->scale.y -= 0.14999999f;
        obj->part[0]->scale.z += 0.099999994f;
        obj->part[0]->rot.y += 182;
        if (--obj->timer == 0) {
            obj->state++;
        }
        break;
    case 3:
        obj->part[0]->rot.y += 182;
        if (obj->owner->state > 3) {
            obj->timer = 10;
            obj->state++;
        }
        break;
    case 4:
        obj->part[0]->rot.y += 182;
        obj->part[0]->scale.y -= 0.049999997f;
        if (--obj->timer == 0) {
            obj->state++;
        }
        break;
    case 5:
    case 6:
        obj_destroy(obj);
        break;
    }
}
