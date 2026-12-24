/* @unit 0c0375d4-0c037848 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"


#define RAND_ANGLE()                                                                   \
    ((int)((float)((unsigned int)(math_rand_float() * RAND_SPAN) % 360) * ANGLE_TURN / \
           DEGREES_TURN))

/* Leaves a puff with a random angle behind Wang-Tang's shot, at zero size. */
void fx_spawn_wangtang_trail_puff(GameObject *owner)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) == 0)
        return;
    obj->active = 1;
    obj->visible = 1;
    obj->slot = owner->slot;
    obj->update = fx_tick_wangtang_trail_puff;
    obj->flags = DRAW_POS_ROT;
    obj->prio = LIGHTS_DEFAULT;
    obj->owner = owner;
    obj->pos.x = owner->pos.x;
    obj->pos.y = owner->pos.y;
    obj->pos.z = owner->pos.z;
    obj->rot.x = owner->rot.x;
    obj->rot.y = owner->rot.y;
    obj->rot.z = owner->rot.z;
    obj->vel.x = 0.0f;
    obj->vel.y = 0.0f;
    obj->vel.z = 0.0f;
    obj_part_set_model(obj->part[0],
                       ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * SPR_BANK_SIZE),
                       18);
    obj->part[0]->active = 1;
    obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
    obj->part[0]->scale.x = 0.0f;
    obj->part[0]->scale.y = 0.0f;
    obj->part[0]->scale.z = 0.0f;
    obj->part[0]->rot.x = RAND_ANGLE();
    obj->part[0]->rot.y = RAND_ANGLE();
    obj->part[0]->rot.z = RAND_ANGLE();
    obj->part[0]->color.a = 1.0f;
}

/* Grows the puff for 16 frames and destroys it. */
void fx_tick_wangtang_trail_puff(GameObject *obj)
{
    if (game_should_end_effects()) {
        obj->state = 3;
    }
    switch (obj->state) {
    case 0:
        obj->timer = 16;
        obj->state++;
    case 1:
        obj->part[0]->scale.x += 0.049999997f;
        obj->part[0]->scale.y += 0.049999997f;
        obj->part[0]->scale.z += 0.049999997f;
        if (--obj->timer == 0) {
            obj->state++;
        }
        break;
    case 2:
    case 3:
        obj_destroy(obj);
        break;
    }
}
