/* @unit 0c0af23c-0c0af2f4 -extra=a=400 */
/* _quick_odd_mvn */
#define OWN_obj_part_set_model
#include "game/globals.h"
#include "game/protos.h"

typedef struct V {
    int a, b, c;
} V;
typedef struct T {
    short pad[1];
    short w;
} T;
extern void obj_part_set_model(T *, int, int);
extern V g_vec3_one_33a1bc;
void stage_gimmick_05_spawn(char *q)
{
    GameObject *s;
    if ((s = obj_create(5, 1, 1, 0))) {
        s->active = 1;
        s->visible = 1;
        s->slot = 2;
        s->flags = 15;
        s->prio = 25;
        s->state = 0;
        s->sub = 0;
        s->step = 0;
        s->step2 = 0;
        s->update = stage_gimmick_05_update;
        s->kind = 13;
        s->rec = (StageRec *)q;
        s->f30e = q[1];
        stage_obj_load_layout_pos(s);
        *(V *)((char *)s + 80) = g_vec3_one_33a1bc;
        obj_part_set_model(((T *)s->part[0]), (int)&g_res_stage_b, q[2]);
        *(char *)((T *)s->part[0]) = 1;
        ((T *)s->part[0])->w = 1;
    }
}
void stage_gimmick_05_update(int *o)
{
    o[11] += 182;
}
