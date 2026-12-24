/* @unit 0c036180-0c036598 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*SPR_BANK_SIZE))

/* Spawns one of the pieces placed at 120-degree steps around a fighter */
void fx_spawn_player_fan_piece(GameObject *owner, unsigned char index)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = owner->slot;
        obj->update = fx_tick_wangtang_spin_shot;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->owner = owner;
        obj->count_c = index;
        obj->vel.x = 0.0f;
        obj->vel.y = 0.0f;
        obj->vel.z = 0.0f;
        obj->pos.x = owner->pos.x;
        obj->pos.y = owner->pos.y;
        obj->pos.z = owner->pos.z;
        obj->rot.x = owner->rot.x + (int)((float)index * 0.0f / 360.0f);
        obj->rot.y = owner->rot.y + (int)((float)index * 7864320.0f / DEGREES_TURN);
        obj->rot.z = owner->rot.z + (int)((float)index * 0.0f / 360.0f);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE;
        obj_part_set_model(obj->part[0], SPR(owner->slot), 6);
        /* never runs: steers SHC's register and scheduling choices (README.md) */
        if (0U) {
        }
    }
}

#define FOLLOW(o)                                                         \
    (o)->pos.x = (o)->owner->pos.x;                                       \
    (o)->pos.y = (o)->owner->pos.y;                                       \
    (o)->pos.z = (o)->owner->pos.z;                                       \
    (o)->rot.x += (int)((float)(o)->count_c * 6553.59961f / 360.0f);      \
    (o)->rot.y += (int)((float)(o)->count_c * ANGLE_TURN / DEGREES_TURN); \
    (o)->rot.z += (int)((float)(o)->count_c * 32768.0f / 360.0f)
#define PLACE(o)                                                                             \
    (o)->part[0]->pos.x =                                                                    \
        -((o)->owner->scale.x * math_sin_angle16(-(o)->part[0]->rot.x + HEADING_BASE) *      \
          math_cos_angle16(-(o)->part[0]->rot.y + HEADING_BASE) * 50.0f);                    \
    (o)->part[0]->pos.y =                                                                    \
        (o)->owner->scale.y * math_cos_angle16(-(o)->part[0]->rot.x + HEADING_BASE) * 50.0f; \
    (o)->part[0]->pos.z =                                                                    \
        -((o)->owner->scale.z * math_sin_angle16(-(o)->part[0]->rot.x + HEADING_BASE) *      \
          math_sin_angle16(-(o)->part[0]->rot.y + HEADING_BASE) * 50.0f)

void fx_tick_wangtang_spin_shot(GameObject *obj)
{
    if (game_should_end_effects()) {
        obj->state = 4;
    }
    switch (obj->state) {
    case 0:
        obj->part[0]->scale.x = 0.099999994f;
        obj->part[0]->scale.y = 0.099999994f;
        obj->part[0]->scale.z = 2.0f;
        obj->hit_on[2] = 1;
        obj->timer = 240;
        obj->state++;
    case 1:
        FOLLOW(obj);
        obj->part[0]->scale.x += 0.005f;
        obj->part[0]->scale.y += 0.005f;
        obj->part[0]->scale.z += (float)obj->count_c / 100.0f + 0.099999994f;
        PLACE(obj);
        if (!(((Fighter *)obj->owner->owner->owner)->held & BTN_X)) {
            obj->state++;
        }
        break;
    case 2:
        FOLLOW(obj);
        PLACE(obj);
        if (obj->nwalls) {
            obj->timer = 10;
            obj->state++;
        }
        if (--obj->timer == 0) {
            obj->timer = 10;
            obj->state++;
        }
        break;
    case 3:
    case 4:
        obj_destroy(obj);
        break;
    }
}
