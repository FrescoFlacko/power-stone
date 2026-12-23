/* debug editor callbacks (same module as previous editor rows) (0c0d2a70-0c0d2a8c) */

struct o64_short {
    char p[0x64];
    short v;
};
struct o68_short {
    char p[0x68];
    short v;
};
int hit_debug_draw_part_sets(int, int, int);

int dbgedit_draw_hit_shapes(int a4)
{
    return hit_debug_draw_part_sets((*(int *)((a4 + 0x1C))), ((((struct o64_short *)(a4))->v)),
                        ((((struct o68_short *)(a4))->v)));
}

void dbgedit_draw_noop_stub(void)
{
}
