/* @unit 0c084168-0c084304 */
/* Kraken: the hook that runs once per frame, and the start of the normal attacks. */
#define OWN_pl_start_motion
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

void pl_kraken_play_motion_sounds(void);
void pl_start_motion(int a, int b, int c);

/* Runs once per frame in every state. */
int pl_kraken_frame_hook(void)
{
    pl_kraken_play_motion_sounds();
    return 0;
}

/* Starts the attack of the current move class: 0 and 2 through the table of the moves, the others share the common
   enter functions. */
void pl_kraken_attack_init(Fighter *fighter)
{
    switch (fighter->move_class) {
    case MOVE_CLASS_GROUND:
    case MOVE_CLASS_RUN:
    default:
        g_kraken_move_init_tab[fighter->move_slot](fighter);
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
        pl_mode10_enter(fighter);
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
/* Moves 0 to 13 differ only in the motion they start (13 is in kraken_moves_3.c). */
void pl_kraken_move00_init(int fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 16);
}
void pl_kraken_move01_init(int fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 19);
}
void pl_kraken_move02_init(int fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 18);
}
void pl_kraken_move03_init(int fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 21);
}
void pl_kraken_move04_init(int fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 13);
}
void pl_kraken_move05_init(int fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 2);
}
void pl_kraken_move06_init(int fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 23);
}
void pl_kraken_move07_init(int fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 24);
}
void pl_kraken_move08_init(int fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 31);
}
void pl_kraken_move09_init(int fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 28);
}
void pl_kraken_move10_init(int fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 30);
}
void pl_kraken_move11_init(int fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 25);
}
void pl_kraken_move12_init(int fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 27);
}
