/* @unit 0c07e774-0c07e8f8 */
/* Ayame: the frame hook and the start of her ground and air moves 0 to 12. Each one starts a motion of bank 1;
   0x710B and 0x710C are effect_flag_b and effect_flag_c, which pick the part models (hands) shown during the move. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"


/* Runs once per frame in every state. */
int pl_ayame_frame_hook(char *fighter)
{
    pl_ayame_play_motion_sounds((Fighter *)fighter);
    return 0;
}

void pl_ayame_move00_init(char *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 16);
    fighter[0x710C] = 1;
}

void pl_ayame_move01_init(char *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 17);
    *(unsigned char *)(fighter + 0x710C) = *(char *)(fighter + 0x710B) = 1;
}

void pl_ayame_move02_init(char *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 21);
    *(unsigned char *)(fighter + 0x710C) = *(char *)(fighter + 0x710B) = 1;
}

void pl_ayame_move03_init(char *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 22);
    *(unsigned char *)(fighter + 0x710C) = *(char *)(fighter + 0x710B) = 1;
}

void pl_ayame_move04_init(char *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 27);
    *(unsigned char *)(fighter + 0x710C) = *(char *)(fighter + 0x710B) = 1;
}

void pl_ayame_move05_init(char *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 1);
    fighter[0x710B] = 1;
}

void pl_ayame_move06_init(char *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 25);
    fighter[0x710C] = 1;
}

void pl_ayame_move07_init(char *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 29);
    *(unsigned char *)(fighter + 0x710C) = *(char *)(fighter + 0x710B) = 1;
}

void pl_ayame_move08_init(char *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 18);
}

void pl_ayame_move09_init(char *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 28);
    *(unsigned char *)(fighter + 0x710C) = *(char *)(fighter + 0x710B) = 1;
}

void pl_ayame_move10_init(char *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 0);
    fighter[0x710C] = 1;
}

void pl_ayame_move11_init(char *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 24);
    *(unsigned char *)(fighter + 0x710C) = *(char *)(fighter + 0x710B) = 1;
}

void pl_ayame_move12_init(char *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 14);
}
