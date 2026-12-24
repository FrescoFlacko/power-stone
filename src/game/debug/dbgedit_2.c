/* @unit 0c0d2a70-0c0d2a8c */
/* Draws the hit shapes the debug editor is working on */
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
/* Hit editor: draws the hit shapes of the object */
void dbgedit_draw_hit_shapes(struct O *edit)
{
    hit_debug_draw_part_sets(edit->q, edit->a, edit->b);
}
/* Hit editor: empty drawing hook */
void dbgedit_draw_noop_stub(void)
{
}
