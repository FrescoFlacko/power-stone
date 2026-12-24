/* @unit 0c038640-0c0387ec -extra=a=400 */
#define OWN_game_should_end_effects
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*SPR_BANK_SIZE))
extern int game_should_end_effects(GameObject *o);

/* Leaves a marker model at the owner's position, angle and size. */
void fx_spawn_jack_owner_marker(GameObject *owner)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = owner->slot;
        obj->update = fx_tick_jack_owner_marker;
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
        obj_part_set_model(obj->part[0], SPR(owner->slot), 6);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        obj->part[0]->pos.x = 0.0f;
        obj->part[0]->pos.y = 0.0f;
        obj->part[0]->pos.z = 0.0f;
        obj->part[0]->scale.x = 1.0f;
        obj->part[0]->scale.y = 1.0f;
        obj->part[0]->scale.z = 1.0f;
        obj->part[0]->rot.x = 0;
        obj->part[0]->rot.y = 0;
        obj->part[0]->rot.z = 0;
        obj->part[0]->color.a = 1.0f;
    }
}

/* Raises the marker five units a frame, and fades it out after 40 frames. */
void fx_tick_jack_owner_marker(GameObject *obj)
{
    if (game_should_end_effects(obj)) {
        obj->state = 4;
    }
    switch (obj->state) {
    case 0:
        obj->timer = 40;
        obj->state++;
    case 1:
        obj->part[0]->pos.y += 5.0f;
        if (--obj->timer == 0) {
            obj->state++;
        }
        break;
    case 2:
        obj->part[0]->pos.y += 5.0f;
        obj->part[0]->color.a -= 0.049999997f;
        if (obj->part[0]->color.a < 0.0f) {
            obj->state++;
        }
        break;
    case 3:
    case 4:
        obj_destroy(obj);
        break;
    }
}
