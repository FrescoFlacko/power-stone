/* @unit 0c0b476c-0c0b4a18 -extra=a=400 */
/* Gimmick 33: bursts of light far behind the stage. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    char p0[2];
    signed char model;
} Cfg;

/* Gimmick 33: creates two burst sprites and the flash. */
void stage_gimmick_33_spawn(Cfg *rec)
{
    GameObject *obj;
    register ObjPart *part;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 3, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = SLOT_NONE;
        obj->flags = DRAW_POS;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->update = stage_gimmick_33_update;
        obj->kind = 13;
        obj->pos.y = 1500.0f;
        for (i = 0; i < 3; i++) {
            part = obj->part[i];
            obj_part_set_model(part, g_res_stage_b, rec->model + i);
            part->active = 1;
            part->flags = DRAW_POS | DRAW_SCALE | DRAW_BILLBOARD | DRAW_TINT;
            part->color.r = 1.0f;
            part->color.g = 1.0f;
            part->color.b = 1.0f;
            part->scale.x = 20.0f;
            part->scale.y = 20.0f;
            part->scale.z = 20.0f;
        }
    }
}

/* Gimmick 33: a flash and one of two bursts at a random place, with a sound for the larger one; it dims for two
   seconds, then the next follows after up to a second. */
void stage_gimmick_33_update(GameObject *obj)
{
    ObjPart *part;
    int i;

    if (game_should_end_effects()) {
        obj->visible = 0;
        return;
    }
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 0;
        obj->pos.x = math_rand_float() * 4000.0f + 6000.0f;
        obj->pos.z = math_rand_float() * 5000.0f;
        for (i = 0; i < 3; i++) {
            part = obj->part[i];
            part->color.r = 1.0f;
            part->color.g = 1.0f;
            part->color.b = 1.0f;
        }
        obj->part[2]->active = 1;
        if (math_rand_next() % 3) {
            obj->part[0]->active = 1;
            obj->part[1]->active = 0;
            snd_play_stage_obj_se(g_stage_id, 2, 7);
        } else {
            obj->part[0]->active = 0;
            obj->part[1]->active = 1;
        }
        break;
    case 1:
        obj->state++;
        obj->part[2]->active = 0;
        break;
    case 2:
        part = obj->part[0];
        part->color.r -= part->color.r * 0.0399999991f;
        part->color.g -= part->color.g * 0.0399999991f;
        part->color.b -= part->color.b * 0.02f;
        obj->part[1]->color.r = part->color.r;
        obj->part[1]->color.g = part->color.g;
        obj->part[1]->color.b = part->color.b;
        if (++obj->timer > 120) {
            obj->state++;
            obj->timer = math_rand_next() % 60;
            obj->part[0]->active = 0;
            obj->part[1]->active = 0;
        }
        break;
    case 3:
        if (--obj->timer < 0)
            obj->state = 0;
        break;
    }
}
