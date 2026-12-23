/* @unit 0c0b0710-0c0b08a8 -extra=a=400 */

#define OWN_obj_part_change_model
#define OWN_g_res_stage_b
#include "game/globals.h"
#include "game/protos.h"

extern int g_res_stage_b;
extern void obj_part_change_model(ObjPart *p, void *res, signed char id);


void stage_gimmick_15_spawn(void)
{
    GameObject *o;
    int i;

    if ((o = obj_create(5, 1, 4, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = 2;
        o->flags = 15;
        o->prio = 25;
        o->state = 0;
        o->timer = 0;
        o->count_a = 0;
        o->update = stage_gimmick_15_update;
        o->kind = 13;
        o->rot = k_gimmick_15_rot_a;
        o->scale = k_gimmick_15_scale;
        for (i = 0; i < 4; i++) {
            obj_part_set_model(o->part[i], &g_res_stage_b, 30);
            o->part[i]->active = 1;
            o->part[i]->flags = 15;
            o->part[i]->pos = k_gimmick_15_pos[i];
            o->part[i]->rot.y = k_gimmick_15_rot_b[i];
        }
    }
}

void stage_gimmick_15_update(GameObject *o)
{
    int i;

    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 1;
        o->count_a = 0;
    case 1:
        if (--o->timer == 0) {
            o->timer = 6;
            o->count_a = (o->count_a + 1) % 4;
            for (i = 0; i < 4; i++) {
                ObjPart *p = o->part[i];
                obj_part_change_model(p, &g_res_stage_b, o->count_a + 30);
            }
        }
        break;
    }
}
