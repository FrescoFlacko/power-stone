/* @unit 0c0b5770-0c0b5a5c -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    char p00[2];
    signed char model; /* 0x02 */
} Layout;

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

void stage_gimmick_40_spawn(Layout *layout)
{
    GameObject *o;
    ObjPart *p;
    int i;

    if ((o = obj_create(5, 1, 10, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = 2;
        o->flags = 1;
        o->prio = 25;
        o->state = 0;
        o->timer = 0;
        o->update = stage_gimmick_40_update;
        o->pos = k_gimmick_40_pos;
        o->rot = k_gimmick_40_rot;
        o->scale = k_gimmick_40_scale;
        for (i = 0; i < 10; i++) {
            p = o->part[i];
            obj_part_set_model(p, &(*(int *)g_res_stage_b), layout->model);
            p->active = 1;
            p->flags = 0x411;
            stage_random_spawn_position(&p->pos);
            p->scale.x = (float)(i + 1) * 0.99999994f;
            p->scale.y = 1.0f;
            p->scale.z = (float)(i + 1) * 0.99999994f;
            p->color.a = 1.0f;
        }
    }
}

void stage_gimmick_40_update(GameObject *o)
{
    ObjPart *p;
    int i;

    for (i = 0; i < 10; i++) {
        p = o->part[i];
        p->color.a -= 0.099999994f;
        if (p->color.a <= 0.0f) {
            stage_random_spawn_position(&p->pos);
            p->color.a = 1.0f;
        }
        p->scale.x = -p->color.a + 2.0f;
        p->scale.z = -p->color.a + 2.0f;
    }
}
