/* @unit 0c07e8f8-0c07e930 */
/* Ayame: start of moves 13 to 15 (see ayame_move00_to_12_init.c). */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"


void pl_ayame_move13_init(char *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 26);
}

void pl_ayame_move14_init(char *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 20);
    *(unsigned char *)(fighter + 0x710C) = *(char *)(fighter + 0x710B) = 1;
}

void pl_ayame_move15_init(char *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 3);
}
