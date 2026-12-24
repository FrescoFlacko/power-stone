/* @unit 0c0aca24-0c0acaf8 -extra=a=400 */
/* Stage objects of type 3: fronts that can be climbed (OBJ_KIND_CLIMB_FRONT). */
#define OWN_obj_part_set_model
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

struct V {
    int a, b, c;
};
struct E {
    char active, visible, cls, slot, kind, prio;
    short flags;
    char state, sub;
    char p10[6];
    void (*update)(void);
    char p20[60];
    struct V scale;
    char p92[0x102 - 92];
    char hit_b;
    char p103[2];
    char c105, c106;
    char p107[0x2d9 - 0x107];
    char special_flag, f2da;
    char p2db[5];
    char *p2e0;
    char p2e4[0x308 - 0x2e4];
    int *rec;
    char item_kind, mode;
};
struct B {
    char p[0x2e0];
    short *q;
};
struct A {
    char type, a1, model, a3, hit_a, hit_b, rec_index, gimmick, a8, a9;
};
extern void obj_part_set_model(char *, int, int);
extern struct V g_vec3_one_339cec;
void stage_spawn_type03(struct A *rec)
{
    register struct E *obj;
    register int one;
    register int zero;
    if ((obj = (struct E *)obj_create(OBJ_CLASS_STAGE, 1, 1, 0))) {
        one = 1;
        zero = 0;
        obj->active = 1;
        obj->visible = one;
        obj->slot = SLOT_NONE;
        obj->flags = DRAW_POS | DRAW_ROT_Y;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = zero;
        obj->sub = zero;
        obj->mode = zero;
        obj->update = stage_type03_update_nop;
        obj->kind = 3;
        *(struct A **)&obj->rec = rec;
        obj->special_flag = rec->a8;
        obj->f2da = rec->a9;
        obj->hit_b = rec->hit_b;
        obj->c105 = one;
        obj->c106 = one;
        stage_obj_load_layout_pos((GameObject *)obj);
        obj->scale = g_vec3_one_339cec;
        obj_part_set_model(obj->p2e0, (int)&g_res_stage_b, rec->model);
        *obj->p2e0 = one;
        ((short *)((struct B *)obj)->q)[1] = one;
    }
}
/* Stage object type 3: nothing to do. */
void stage_type03_update_nop(void)
{
}
