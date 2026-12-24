/* @unit 0c0b5420-0c0b5620 -extra=a=400 */
/* Gimmick 38: ten sprites that sink slowly, like snow or leaves. */
#define OWN_g_res_stage_b
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    char m[4];
} ModelBank;
extern ModelBank g_res_stage_b;

/* Gimmick 38: picks a random start position */
void stage_gimmick_38_random_pos(Vec3 *out)
{
    out->x = math_rand_float() * 830.0f + -100.0f;
    out->y = math_rand_float() * 500.0f + 500.0f;
    out->z = math_rand_float() * 800.0f + -700.0f;
}

/* Gimmick 38: creates the sprites. */
void stage_gimmick_38_spawn(StageRec *rec)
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
        obj->update = stage_gimmick_38_update;
        obj->pos = k_gimmick_38_pos;
        obj->rot = k_gimmick_38_rot;
        obj->scale = k_gimmick_38_scale;
        for (i = 0; i < 10; i++) {
            part = obj->part[i];
            obj_part_set_model(part, &g_res_stage_b, rec->model);
            part->active = 1;
            part->flags = DRAW_POS | DRAW_SCALE | DRAW_BILLBOARD;
            stage_gimmick_38_random_pos(&part->pos);
            part->scale.x = 0.25f;
            part->scale.y = 0.25f;
        }
    }
}

/* Gimmick 38: they sink at two speeds and drift, fade below 50 units and start again above. */
void stage_gimmick_38_update(GameObject *obj)
{
    int i;
    ObjPart *part;

    for (i = 0; i < 10; i++) {
        part = obj->part[i];
        part->pos.x += 0.5f;
        part->pos.y -= (float)(i % 2) + 1.0f;
        if (part->pos.y < 0.0f) {
            stage_gimmick_38_random_pos(&part->pos);
            part->flags &= DRAW_ALPHA_OFF;
            part->color.a = 1.0f;
        }
        if (part->pos.y < 50.0f) {
            part->flags |= DRAW_ALPHA;
            part->color.a = part->pos.y / 50.0f;
        }
    }
}
