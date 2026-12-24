/* @unit 0c036598-0c0367e4 -extra=a=400 */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern int game_should_end_effects(void);
extern float math_rand_float(void);
extern void fx_tick_wangtang_atk24_burst(GameObject *o);

/* Spawns a spinning burst model on Wang-Tang; kind picks the model. */
void fx_spawn_wangtang_atk24_burst(GameObject *owner, signed char kind)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = owner->slot;
        obj->update = fx_tick_wangtang_atk24_burst;
        obj->owner = owner;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->pos.x = owner->pos.x;
        obj->pos.y = owner->pos.y;
        obj->pos.z = owner->pos.z;
        obj->rot.x = 0;
        obj->rot.y = 0;
        obj->rot.z = 0;
        obj->count_c = (unsigned char)kind;
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE;
        obj_part_set_model(
            obj->part[0],
            ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * SPR_BANK_SIZE), kind + 1);
        /* never runs: steers SHC's register and scheduling choices (README.md) */
        if (0U)
            obj->visible = 1;
    }
}

/* Follows Wang-Tang while the burst spins. It widens over ten frames, holds until the special move
   is past step 2 or over, then narrows over ten more. Kind 3 flickers in width while it holds. */
void fx_tick_wangtang_atk24_burst(GameObject *obj)
{
    if (game_should_end_effects()) {
        obj->state = 5;
    }
    switch (obj->state) {
    case 0:
        obj->part[0]->scale.x = 0.0f;
        obj->part[0]->scale.y = 1.0f;
        obj->part[0]->scale.z = 0.0f;
        obj->timer = 10;
        obj->state++;
    case 1:
        obj->part[0]->scale.x = obj->part[0]->scale.z += 0.099999994f;
        obj->pos.x = obj->owner->pos.x;
        obj->pos.y = obj->owner->pos.y;
        obj->pos.z = obj->owner->pos.z;
        obj->rot.y += 0x182D;
        if (--obj->timer == 0) {
            obj->state++;
        }
        break;
    case 2:
        if (obj->count_c == 3) {
            obj->part[0]->scale.x = obj->part[0]->scale.z =
                (float)((unsigned int)(math_rand_float() * RAND_SPAN) % 60) / 100.0f + 0.7f;
        }
        obj->pos.x = obj->owner->pos.x;
        obj->pos.y = obj->owner->pos.y;
        obj->pos.z = obj->owner->pos.z;
        obj->rot.y += 0x182D;
        if (obj->owner->step2 > 2 || ((signed char *)obj->owner)[0x71BA] != 11) {
            obj->timer = 10;
            obj->state++;
        }
        break;
    case 3:
        obj->part[0]->scale.x = obj->part[0]->scale.z -= 0.099999994f;
        obj->pos.x = obj->owner->pos.x;
        obj->pos.y = obj->owner->pos.y;
        obj->pos.z = obj->owner->pos.z;
        obj->rot.y += 0x182D;
        if (--obj->timer == 0) {
            obj->state++;
        }
        break;
    case 4:
    case 5:
        obj_destroy(obj);
        break;
    }
}
