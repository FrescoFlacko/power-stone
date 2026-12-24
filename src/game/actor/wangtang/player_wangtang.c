/* @unit 0c06dff0-0c06e18c */
/* Wang Tang: the hook that runs once per frame, and the start of the normal attacks. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern int pl_wangtang_motion_sfx(void);
/* Runs once per frame in every state. */
int pl_wangtang_frame_hook(void)
{
    pl_wangtang_motion_sfx();
    return 0;
}
extern void pl_mode10_alt_enter(Fighter *);
/* Wang Tang attack start: dispatches by move mode */
void pl_wangtang_attack_init(Fighter *fighter)
{
    switch (fighter->move_class) {
    case MOVE_CLASS_GROUND:
    case MOVE_CLASS_RUN:
        fighter->count_b = 0;
        g_pl_wangtang_start_action_tbl[fighter->move_slot](fighter);
        break;
    case MOVE_CLASS_AIR:
    case MOVE_CLASS_AIR_2:
        pl_mode01_03_enter(fighter);
        break;
    case MOVE_CLASS_DIVE:
        pl_mode04_enter(fighter);
        break;
    case MOVE_CLASS_THROW_OBJECT:
        pl_mode05_enter(fighter);
        break;
    case MOVE_CLASS_KICK_OBJECT:
        pl_mode06_enter(fighter);
        break;
    case MOVE_CLASS_POLE_JUMP:
        pl_mode07_enter(fighter);
        break;
    case MOVE_CLASS_EDGE:
        pl_mode08_enter(fighter);
        break;
    case MOVE_CLASS_BAR:
        pl_mode09_enter(fighter);
        break;
    case MOVE_CLASS_POLE:
        if (!fighter->power_form) {
            pl_mode10_enter(fighter);
        } else {
            pl_mode10_alt_enter(fighter);
        }
        break;
    case MOVE_CLASS_WALL_RUN:
        pl_mode11_enter(fighter);
        break;
    case MOVE_CLASS_WALL_AIR:
        pl_mode12_enter(fighter);
        break;
    case MOVE_CLASS_BEHIND:
        pl_mode13_enter(fighter);
        break;
    case MOVE_CLASS_GET_UP:
        pl_mode14_enter(fighter);
        break;
    case MOVE_CLASS_ITEM:
        pl_mode15_enter(fighter);
        break;
    }
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
}

/* The start functions of the normal attacks differ only in the motion. The rest of them is in wangtang_motions.c. */
void pl_wangtang_start_motion_16(void *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 16);
}
void pl_wangtang_start_motion_24(void *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 24);
}
void pl_wangtang_start_motion_17(void *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 17);
}
void pl_wangtang_start_motion_25(void *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 25);
}
void pl_wangtang_start_motion_18(void *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 18);
}
void pl_wangtang_start_motion_29(void *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 29);
}
void pl_wangtang_start_motion_20(void *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 20);
}
void pl_wangtang_start_motion_26(void *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 26);
}
void pl_wangtang_start_motion_19(void *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 19);
}
