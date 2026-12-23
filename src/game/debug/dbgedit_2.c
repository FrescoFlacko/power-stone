/* @unit 0c0d2a70-0c0d2a8c */
#include "game/globals.h"
#include "game/protos.h"

struct O {
    char p0[28];
    void *q;
    char p1[68];
    short a;
    char p2[2];
    short b;
};
void dbgedit_draw_hit_shapes(struct O *p)
{
    hit_debug_draw_part_sets(p->q, p->a, p->b);
}
void dbgedit_draw_noop_stub(void)
{
}
