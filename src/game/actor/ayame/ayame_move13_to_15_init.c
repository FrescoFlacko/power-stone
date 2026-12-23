/* @unit 0c07e8f8-0c07e930 */
#include "game/globals.h"
#include "game/protos.h"


void pl_ayame_move13_init(char *pl)
{
    pl_start_motion((Fighter *)pl, 1, 26);
}

void pl_ayame_move14_init(char *pl)
{
    pl_start_motion((Fighter *)pl, 1, 20);
    *(unsigned char *)(pl + 0x710C) = *(char *)(pl + 0x710B) = 1;
}

void pl_ayame_move15_init(char *pl)
{
    pl_start_motion((Fighter *)pl, 1, 3);
}
