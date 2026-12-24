/* @unit 0c0b0710-0c0b08a8 -extra=a=400 */
/* Gimmick 15: four animated decorations. */

#define OWN_obj_part_change_model
#define OWN_g_res_stage_b
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern int g_res_stage_b;
extern void obj_part_change_model(ObjPart *p, void *res, signed char id);


/* Gimmick 15: creates the four parts. */
void stage_gimmick_15_spawn(void)
{
    GameObject *obj;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 4, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = SLOT_NONE;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->timer = 0;
        obj->count_a = 0;
        obj->update = stage_gimmick_15_update;
        obj->kind = 13;
        obj->rot = k_gimmick_15_rot_a;
        obj->scale = k_gimmick_15_scale;
        for (i = 0; i < 4; i++) {
            obj_part_set_model(obj->part[i], &g_res_stage_b, 30);
            obj->part[i]->active = 1;
            obj->part[i]->flags = DRAW_POS_ROT;
            obj->part[i]->pos = k_gimmick_15_pos[i];
            obj->part[i]->rot.y = k_gimmick_15_rot_b[i];
        }
    }
}

/* Gimmick 15: next of four models every 6 frames. */
void stage_gimmick_15_update(GameObject *obj)
{
    int i;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 1;
        obj->count_a = 0;
    case 1:
        if (--obj->timer == 0) {
            obj->timer = 6;
            obj->count_a = (obj->count_a + 1) % 4;
            for (i = 0; i < 4; i++) {
                ObjPart *part = obj->part[i];
                obj_part_change_model(part, &g_res_stage_b, obj->count_a + 30);
            }
        }
        break;
    }
}
