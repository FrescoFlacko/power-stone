/* @unit 0c0ccefc-0c0cd028 -extra=a=400 -macsave=1 */
/* Debug text at a screen position, and small wrappers shared by the debug screens */
#define OWN_pl_get_part_by_type
#define OWN_dbg_print_at
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"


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
    char power_form;
} Player;

void dbg_print_at(char *text, float x, float y)
{
    dbg_set_cursor_cell((int)x / 8, (int)y / 8);
    dbg_print_string(text);
}

void thunk_math_mat_get_translate(void *mtx, void *out)
{
    math_mat_get_translate(mtx, out);
}

/* Returns a fighter model part by part type and index */
Slot *pl_get_part_by_type(Player *fighter, short kind, short idx)
{
    switch (kind) {
    case PART_SET_BODY:
        return &fighter->a[fighter->power_form][idx];
    case PART_SET_FACE:
        return &fighter->b[fighter->power_form][idx];
    case PART_SET_HAND_R:
        return &fighter->c[fighter->power_form][idx];
    case PART_SET_HAND_L:
        return &fighter->d[fighter->power_form][idx];
    case PART_SET_EXTRA:
        return &fighter->e[fighter->power_form][idx];
    }
    return 0;
}

/* Clamps a 16-bit angle to a range */
void math_clamp_angle16(int dir, int *ang, int low, int high)
{
    int angle = (unsigned short)*ang;

    if (dir >= 0) {
        if (angle > low && angle < ANGLE_180) {
            angle = low;
        } else if (angle < high && angle > ANGLE_180) {
            angle = high;
        }
    } else {
        if (angle < high && angle > ANGLE_180) {
            angle = high;
        } else if (angle > low && angle < ANGLE_180) {
            angle = low;
        }
    }
    *ang = angle;
}
