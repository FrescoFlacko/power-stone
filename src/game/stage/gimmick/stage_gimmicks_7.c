/* @unit 0c0af448-0c0af4ec -extra=a=400 */
/* Gimmick 7: a static sprite that faces the camera. */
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
    char p8[8];
    void (*update)(void);
    char p20[60];
    struct V scale;
    char p92[0x2e0 - 92];
    char *p2e0;
    char p2e4[0x308 - 0x2e4];
    int *rec;
    char p30c[2];
    char f30e;
};
struct B {
    char p[0x2e0];
    short *q;
};
struct A {
    char a0, a1, a2;
};
extern void obj_part_set_model(char *, int, int);
extern struct V g_vec3_one_33a20c;
void stage_gimmick_07_spawn(struct A *rec)
{
    register struct E *obj;
    register int one;
    if ((obj = (struct E *)obj_create(OBJ_CLASS_FX, 1, 1, 0))) {
        one = 1;
        obj->active = 1;
        obj->visible = one;
        obj->slot = SLOT_NONE;
        obj->flags = DRAW_POS | DRAW_BILLBOARD;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = stage_gimmick_07_update;
        obj->kind = 13;
        *(struct A **)&obj->rec = rec;
        obj->f30e = rec->a1;
        stage_obj_load_layout_pos((GameObject *)obj);
        obj->scale = g_vec3_one_33a20c;
        obj_part_set_model(obj->p2e0, (int)&g_res_stage_b, rec->a2);
        *obj->p2e0 = one;
        ((short *)((struct B *)obj)->q)[1] = one;
    }
}
void stage_gimmick_07_update(void)
{
}
