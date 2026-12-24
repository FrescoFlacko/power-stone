/* @unit 0c067870-0c067944 */
/* runtime: _quick_odd_mvn */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    int a, b, c;
} S12;
extern S12 g14ee48;
extern void _quick_odd_mvn(void);
extern char pl_is_attack_button_pressed(char *, int);

typedef struct {
    char pad0[10];
    char step;
    char pad1[0x71ba - 11];
    char state_id;
    char pad2[0x7223 - 0x71bb];
    volatile char attack_kind;
} O;
/* Runs once per frame in every state: motion sounds, and the count of Y presses that prolongs the whirl (byte
   offset 236 is timer). */
int pl_falcon_frame_hook(O *fighter)
{
    S12 loc;
    loc = g14ee48;
    pl_falcon_motion_sfx((Fighter *)((char *)fighter));
    if (fighter->state_id == PL_STATE_SPECIAL) {
        if (fighter->attack_kind == POWER_ATTACK_GROUND_Y ||
            fighter->attack_kind == POWER_ATTACK_AIR_Y) {
            if (fighter->step >= 1) {
                if (pl_is_attack_button_pressed((char *)fighter, BTN_Y)) {
                    (*(short *)((char *)fighter + 236))++;
                }
            }
        }
    }
    return 0;
}
/* The twelve starts of his ground and air moves: each one only starts its motion of bank 1. */
void pl_falcon_start_motion_16(char *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 16);
}
void pl_falcon_start_motion_17(char *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 17);
}
void pl_falcon_start_motion_18(char *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 18);
}
void pl_falcon_start_motion_19(char *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 19);
}
void pl_falcon_start_motion_24(char *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 24);
}
void pl_falcon_start_motion_25(char *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 25);
}
void pl_falcon_start_motion_27(char *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 27);
}
void pl_falcon_start_motion_26(char *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 26);
}
void pl_falcon_start_motion_23(char *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 23);
}
void pl_falcon_start_motion_21(char *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 21);
}
void pl_falcon_start_motion_20(char *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 20);
}
void pl_falcon_start_motion_30(char *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 30);
}
