/* @unit 0c0b1264-0c0b13c8 -macsave=1 -extra=a=400 */
/* Gimmick 20: three birds, creation. */
#define OWN_g_res_stage_b
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    char m[4];
} ModelBank;
extern ModelBank g_res_stage_b;

/* Gimmick 20 (bird): creates three birds of three parts, body and two wings; the wings hang on the matrix of the
   body. */
void stage_gimmick_20_spawn(void)
{
    GameObject *obj;
    ObjPart *part;
    void *matrix;
    void *motion;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 9, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = SLOT_NONE;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->timer = 0;
        obj->count_a = 0;
        obj->update = stage_gimmick_20_update;
        obj->kind = 13;
        obj->pos = k_gimmick_20_pos_zero;
        obj->rot = k_gimmick_20_rot_c;
        obj->scale = k_gimmick_20_scale;
        for (i = 0; i < 3; i++) {
            part = obj->part[i * 3];
            obj_part_set_model(part, &g_res_stage_b, 46);
            part->active = 1;
            part->flags = DRAW_POS_ROT;
            part->pos = k_gimmick_20_pos_a[i];
            part->rot = k_gimmick_20_rot_a[i];
            motion = ((char *)&part->vel);
            memset(motion, 0, sizeof((*(char(*)[40]) & part->vel)));
            matrix = part->mtx;

            part = obj->part[i * 3 + 1];
            obj_part_set_model(part, &g_res_stage_b, 47);
            part->active = 1;
            part->flags = DRAW_POS_ROT;
            part->mtx_ptr = matrix;

            part = obj->part[i * 3 + 2];
            obj_part_set_model(part, &g_res_stage_b, 48);
            part->active = 1;
            part->flags = DRAW_POS_ROT;
            part->mtx_ptr = matrix;
        }
    }
}
