/* @unit 0c06e18c-0c06e2c0 -extra=a=400 */
/* Wang Tang: more start functions of the normal attacks. Each starts one motion; two also add effects. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    short count;
    signed char used;
} Work;
extern void pl_set_velocity_forward(Fighter *p, int frames, float speed);

void pl_wangtang_start_motion_28(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 28);
}

void pl_wangtang_start_motion_0(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 0);
}

void pl_wangtang_start_motion_1(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 1);
}

void pl_wangtang_start_motion_21(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 21);
}

void pl_wangtang_start_motion_3(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 3);
}

void pl_wangtang_start_motion_19_b(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 19);
}

/* Motion 27 with a trail on one foot. */
void pl_wangtang_start_motion_27_fx(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 27);
    fx_spawn_on_player_part(fighter->slot, 0, 14, 0, 24, 67, &k_wangtang_start_motion_27_fx_from,
                            &k_wangtang_start_motion_27_fx_to);
}

void pl_wangtang_start_motion_2(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 2);
}

/* Motion 30 with trails on both feet and a push forward. */
void pl_wangtang_start_motion_fx_17(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 30);
    fx_spawn_on_player_part(fighter->slot, 0, 14, 0, 48, 67, &k_wangtang_start_motion_27_fx_from,
                            &k_wangtang_start_motion_27_fx_to);
    fx_spawn_on_player_part(fighter->slot, 0, 17, 0, 48, 67, &k_wangtang_start_motion_27_fx_from,
                            &k_wangtang_start_motion_27_fx_to);
    pl_set_velocity_forward(fighter, 40, 10.0f);
}

void pl_wangtang_start_motion_0_b(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 0);
}

void pl_wangtang_start_motion_28_b(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 28);
}

void pl_wangtang_start_motion_0_c(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 0);
}

void pl_wangtang_start_motion_1_b(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 1);
}

void pl_wangtang_start_motion_2_b(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 2);
}

void pl_wangtang_start_motion_3_b(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 3);
}

void pl_wangtang_start_motion_5(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 5);
}

void pl_wangtang_start_motion_14(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 14);
}

void pl_wangtang_start_motion_48(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 48);
}

void pl_wangtang_start_motion_49(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 49);
}
