/* @unit 0c0af23c-0c0af2f4 -extra=a=400 */
/* Gimmick 5: a part that turns one degree per frame. */
#define OWN_obj_part_set_model
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct V {
    int a, b, c;
} V;
typedef struct T {
    short pad[1];
    short w;
} T;
extern void obj_part_set_model(T *, int, int);
extern V g_vec3_one_33a1bc;
void stage_gimmick_05_spawn(char *rec)
{
    GameObject *obj;
    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0))) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = SLOT_NONE;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->step = 0;
        obj->step2 = 0;
        obj->update = stage_gimmick_05_update;
        obj->kind = 13;
        obj->rec = (StageRec *)rec;
        obj->variant = rec[1];
        stage_obj_load_layout_pos(obj);
        *(V *)((char *)obj + 80) = g_vec3_one_33a1bc;
        obj_part_set_model(((T *)obj->part[0]), (int)&g_res_stage_b, rec[2]);
        *(char *)((T *)obj->part[0]) = 1;
        ((T *)obj->part[0])->w = 1;
    }
}
void stage_gimmick_05_update(int *words)
{
    words[11] += ANGLE_1;
}
