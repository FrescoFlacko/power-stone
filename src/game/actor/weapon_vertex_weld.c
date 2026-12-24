/* @unit 0c05a6e8-0c05a80c -extra=a=400 */
/* Closing the gaps between model parts. */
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

/* Joins the vertices of neighbouring model parts */
void pl_weld_model_seams(Fighter *fighter)
{
    Weld *weld = g32e2c0[fighter->chara][fighter->power_form];
    ModelPart *part_a;
    ModelPart *part_b;
    int group = -1;
    int part = -1;
    Mat saved_mtx;
    Vec3 point;
    Vec3 out;

    if (((signed char)fighter->visible) && fighter->state) {
        nlSelectMatrixStack(1);
        for (; weld->group_a != -1; weld++) {
            part_a = (ModelPart *)pl_get_part_by_type(fighter, weld->group_a, weld->part_a);
            part_b = (ModelPart *)pl_get_part_by_type(fighter, weld->group_b, weld->part_b);
            if (part_a->used == 0)
                continue;
            if (part_b->used) {
                if (group != weld->group_a)
                    goto set;
                else if (part != weld->part_a) {
                set:
                    nlLoadMatrix(part_a);
                    nlInvertMatrix(0);
                    nlStoreMatrix(&saved_mtx);
                    group = weld->group_a;
                    part = weld->part_a;
                }
                nlLoadMatrix(part_b);
                point = *(Vec3 *)(part_b->vtx + weld->vtx_b);
                nlCalcPoint(&point, &out);
                nlLoadMatrix(&saved_mtx);
                nlCalcPoint(&out, &point);
                *(Vec3 *)&part_a->vtx[weld->vtx_a] = point;
                part_a->vtx[weld->vtx_a] |= 1;
            }
        }
    }
}
