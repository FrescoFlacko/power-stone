/* @unit 0c05a6e8-0c05a80c -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    float m[16];
} Mat;
typedef struct {
    float m[16]; /* 0x00 */
    signed char used; /* 0x40 */
    char p41[0x90 - 0x41];
    int *vtx; /* 0x90 */
} ModelPart;
typedef struct {
    int group_a, part_a, vtx_a;
    int group_b, part_b, vtx_b;
} Weld;
extern Weld *g32e2c0[][2];

void pl_weld_model_seams(Fighter *p)
{
    Weld *w = g32e2c0[p->chara][p->power_form];
    ModelPart *a;
    ModelPart *b;
    int group = -1;
    int part = -1;
    Mat mtx;
    Vec3 pt;
    Vec3 out;

    if (((signed char)p->visible) && p->state) {
        nlSelectMatrixStack(1);
        for (; w->group_a != -1; w++) {
            a = (ModelPart *)pl_get_part_by_type(p, w->group_a, w->part_a);
            b = (ModelPart *)pl_get_part_by_type(p, w->group_b, w->part_b);
            if (a->used == 0)
                continue;
            if (b->used) {
                if (group != w->group_a)
                    goto set;
                else if (part != w->part_a) {
                set:
                    nlLoadMatrix(a);
                    nlInvertMatrix(0);
                    nlStoreMatrix(&mtx);
                    group = w->group_a;
                    part = w->part_a;
                }
                nlLoadMatrix(b);
                pt = *(Vec3 *)(b->vtx + w->vtx_b);
                nlCalcPoint(&pt, &out);
                nlLoadMatrix(&mtx);
                nlCalcPoint(&out, &pt);
                *(Vec3 *)&a->vtx[w->vtx_a] = pt;
                a->vtx[w->vtx_a] |= 1;
            }
        }
    }
}
