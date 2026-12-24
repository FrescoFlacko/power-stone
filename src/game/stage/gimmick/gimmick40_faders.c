/* @unit 0c0b5770-0c0b5a5c -extra=a=400 */
/* Gimmick 40: rings on the ground, as from rain. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    char p00[2];
    signed char model; /* 0x02 */
} Layout;

/* Random point on one of the floors of the stage, larger ones more often. */
void stage_random_spawn_position(Vec3 *out)
{
    switch (math_rand_next() % 10) {
    case 0:
    case 1:
    case 2:
    case 3:
        out->x = math_rand_float() * 900.0f - 450.0f;
        out->y = 2.0f;
        out->z = math_rand_float() * 872.0f - 750.0f;
        break;
    case 4:
    case 5:
        out->x = math_rand_float() * 307.0f - 700.0f;
        out->y = 102.0f;
        out->z = math_rand_float() * 850.0f - 750.0f;
        break;
    case 6:
        out->x = math_rand_float() * 496.0f - 700.0f;
        out->y = 102.0f;
        out->z = math_rand_float() * 200.0f + 100.0f;
        break;
    case 7:
        out->x = math_rand_float() * 497.0f - 248.0f;
        out->y = 222.0f;
        out->z = math_rand_float() * 171.0f + 137.0f;
        break;
    case 8:
    case 9:
        out->x = math_rand_float() * 1400.0f - 700.0f;
        out->y = 222.0f;
        out->z = math_rand_float() * 392.0f + 308.0f;
        break;
    }
}

/* Gimmick 40: creates ten rings. */
void stage_gimmick_40_spawn(Layout *layout)
{
    GameObject *obj;
    ObjPart *part;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 10, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = SLOT_NONE;
        obj->flags = DRAW_POS;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->timer = 0;
        obj->update = stage_gimmick_40_update;
        obj->pos = k_gimmick_40_pos;
        obj->rot = k_gimmick_40_rot;
        obj->scale = k_gimmick_40_scale;
        for (i = 0; i < 10; i++) {
            part = obj->part[i];
            obj_part_set_model(part, &(*(int *)g_res_stage_b), layout->model);
            part->active = 1;
            part->flags = DRAW_POS | DRAW_SCALE | DRAW_ALPHA;
            stage_random_spawn_position(&part->pos);
            part->scale.x = (float)(i + 1) * 0.99999994f;
            part->scale.y = 1.0f;
            part->scale.z = (float)(i + 1) * 0.99999994f;
            part->color.a = 1.0f;
        }
    }
}

/* Gimmick 40: each ring spreads and fades in 10 frames, then starts somewhere else. */
void stage_gimmick_40_update(GameObject *obj)
{
    ObjPart *part;
    int i;

    for (i = 0; i < 10; i++) {
        part = obj->part[i];
        part->color.a -= 0.099999994f;
        if (part->color.a <= 0.0f) {
            stage_random_spawn_position(&part->pos);
            part->color.a = 1.0f;
        }
        part->scale.x = -part->color.a + 2.0f;
        part->scale.z = -part->color.a + 2.0f;
    }
}
