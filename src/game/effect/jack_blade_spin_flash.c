/* @unit 0c0380d4-0c0382a8 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*SPR_BANK_SIZE))

/* Leaves a flash model where the blade glint is now, with the same angle and size. */
void fx_spawn_jack_blade_spin_flash(GameObject *owner)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = owner->slot;
        obj->update = fx_tick_jack_blade_spin_flash;
        obj->owner = owner;
        obj->flags = DRAW_POS_ROT_SCALE;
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
        obj_part_set_model(obj->part[0], SPR(owner->slot), 1);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE;
        obj->part[0]->scale.x = 2.0f;
        obj->part[0]->scale.y = 1.7999999f;
        obj->part[0]->scale.z = 1.7999999f;
        obj->part[0]->rot.x = 0;
        obj->part[0]->rot.y = 0;
        obj->part[0]->rot.z = 0;
    }
}

/* Spins the flash for 20 frames while it drifts after the glint, faster and faster. */
void fx_tick_jack_blade_spin_flash(GameObject *obj)
{
    if (game_should_end_effects())
        obj->state = 3;
    switch (obj->state) {
    case 0:
        obj->timer = 20;
        obj->state++;
    case 1:
        obj->pos.x += (obj->owner->pos.x - obj->pos.x) / (30.0f - obj->timer);
        obj->pos.y += (obj->owner->pos.y - obj->pos.y) / (30.0f - obj->timer);
        obj->pos.z += (obj->owner->pos.z - obj->pos.z) / (30.0f - obj->timer);
        obj->rot.x += 9102;
        if (!--obj->timer)
            obj->state++;
        break;
    case 2:
    case 3:
        obj_destroy(obj);
        break;
    }
}
