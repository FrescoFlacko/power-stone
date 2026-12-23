/* @unit 0c0b5420-0c0b5620 -extra=a=400 */
#define OWN_g_res_stage_b
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    char m[4];
} ModelBank;
extern ModelBank g_res_stage_b;

void stage_gimmick_38_random_pos(Vec3 *v)
{
    v->x = math_rand_float() * 830.0f + -100.0f;
    v->y = math_rand_float() * 500.0f + 500.0f;
    v->z = math_rand_float() * 800.0f + -700.0f;
}

void stage_gimmick_38_spawn(StageRec *rec)
{
    GameObject *o;
    ObjPart *part;
    int i;

    if ((o = obj_create(5, 1, 10, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = 2;
        o->flags = 1;
        o->prio = 25;
        o->state = 0;
        o->timer = 0;
        o->update = stage_gimmick_38_update;
        o->pos = k_gimmick_38_pos;
        o->rot = k_gimmick_38_rot;
        o->scale = k_gimmick_38_scale;
        for (i = 0; i < 10; i++) {
            part = o->part[i];
            obj_part_set_model(part, &g_res_stage_b, rec->model);
            part->active = 1;
            part->flags = 49;
            stage_gimmick_38_random_pos(&part->pos);
            part->scale.x = 0.25f;
            part->scale.y = 0.25f;
        }
    }
}

void stage_gimmick_38_update(GameObject *o)
{
    int i;
    ObjPart *part;

    for (i = 0; i < 10; i++) {
        part = o->part[i];
        part->pos.x += 0.5f;
        part->pos.y -= (float)(i % 2) + 1.0f;
        if (part->pos.y < 0.0f) {
            stage_gimmick_38_random_pos(&part->pos);
            part->flags &= 0xFBFF;
            part->color.a = 1.0f;
        }
        if (part->pos.y < 50.0f) {
            part->flags |= 0x400;
            part->color.a = part->pos.y / 50.0f;
        }
    }
}
