/* @unit 0c0ccefc-0c0cd028 -extra=a=400 -macsave=1 */
#define OWN_pl_get_part_by_type
#define OWN_dbg_print_at
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"


typedef struct {
    char d[176];
} Slot;

typedef struct {
    char pad0[0x300];
    Slot a[2][20];
    Slot b[2][30];
    Slot c[2][10];
    Slot d[2][10];
    Slot e[2][10];
    char pad[0x71f1 - 0x6340 - 2 * 10 * 176];
    char f71f1;
} Player;

void dbg_print_at(char *s, float x, float y)
{
    dbg_set_cursor_cell((int)x / 8, (int)y / 8);
    dbg_print_string(s);
}

void thunk_math_mat_get_translate(void *a, void *b)
{
    math_mat_get_translate(a, b);
}

Slot *pl_get_part_by_type(Player *p, short kind, short idx)
{
    switch (kind) {
    case 0:
        return &p->a[p->f71f1][idx];
    case 1:
        return &p->b[p->f71f1][idx];
    case 2:
        return &p->c[p->f71f1][idx];
    case 3:
        return &p->d[p->f71f1][idx];
    case 4:
        return &p->e[p->f71f1][idx];
    }
    return 0;
}

void math_clamp_angle16(int dir, int *ang, int lo, int hi)
{
    int v = (unsigned short)*ang;

    if (dir >= 0) {
        if (v > lo && v < 0x8000) {
            v = lo;
        } else if (v < hi && v > 0x8000) {
            v = hi;
        }
    } else {
        if (v < hi && v > 0x8000) {
            v = hi;
        } else if (v > lo && v < 0x8000) {
            v = lo;
        }
    }
    *ang = v;
}
