/* @unit 0c0b1264-0c0b13c8 -macsave=1 -extra=a=400 */
#define OWN_g_res_stage_b
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    char m[4];
} ModelBank;
extern ModelBank g_res_stage_b;

void stage_gimmick_20_spawn(void)
{
    GameObject *o;
    ObjPart *p;
    void *mtx;
    void *b;
    int i;

    if ((o = obj_create(5, 1, 9, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = 2;
        o->flags = 15;
        o->prio = 25;
        o->state = 0;
        o->timer = 0;
        o->count_a = 0;
        o->update = stage_gimmick_20_update;
        o->kind = 13;
        o->pos = k_gimmick_20_pos_zero;
        o->rot = k_gimmick_20_rot_c;
        o->scale = k_gimmick_20_scale;
        for (i = 0; i < 3; i++) {
            p = o->part[i * 3];
            obj_part_set_model(p, &g_res_stage_b, 46);
            p->active = 1;
            p->flags = 15;
            p->pos = k_gimmick_20_pos_a[i];
            p->rot = k_gimmick_20_rot_a[i];
            b = ((char *)&p->vel);
            memset(b, 0, sizeof((*(char(*)[40]) & p->vel)));
            mtx = p->mtx;

            p = o->part[i * 3 + 1];
            obj_part_set_model(p, &g_res_stage_b, 47);
            p->active = 1;
            p->flags = 15;
            p->mtx_ptr = mtx;

            p = o->part[i * 3 + 2];
            obj_part_set_model(p, &g_res_stage_b, 48);
            p->active = 1;
            p->flags = 15;
            p->mtx_ptr = mtx;
        }
    }
}
