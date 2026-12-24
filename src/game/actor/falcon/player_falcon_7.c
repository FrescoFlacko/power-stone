/* @unit 0c0691c4-0c06924c */
/* Falcon: throw 2, the take-off. */
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    char pad0[10];
    char step;
    char pad1[28 - 11];
    Fighter *opponent;
    char pad2[56 - 32];
    float vel_x, vel_y, vel_z, acc_x, acc_y, acc_z; /* 0x38 */
    char pad3[236 - 80];
    short timer;
    short count_a;
} O;
/* Waits 12 frames, then jumps straight up with the opponent; at frame 35 an opponent in the normal form shows its
   other part model (effect_flag_a). */
void pl_falcon_special2_phase1(O *fighter)
{
    pl_step_motion((Fighter *)fighter);
    if (--fighter->timer == 0) {
        fighter->vel_z = 0;
        fighter->vel_x = 0;
        fighter->acc_z = 0;
        fighter->acc_x = 0;
        fighter->vel_y = 16.8f;
        fighter->acc_y = -1.1999999f;
        fighter->timer = 8;
        *(int *)((char *)fighter + 29256) = 0;
        fighter->step++;
    }
    if (--fighter->count_a == 0) {
        if (!(fighter->opponent->power_form))
            fighter->opponent->effect_flag_a = 1;
    }
}
