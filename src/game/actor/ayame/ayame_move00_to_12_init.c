/* @unit 0c07e774-0c07e8f8 */
#include "game/globals.h"
#include "game/protos.h"


int pl_ayame_frame_hook(char *pl)
{
    pl_ayame_play_motion_sounds((Fighter *)pl);
    return 0;
}

void pl_ayame_move00_init(char *pl)
{
    pl_start_motion((Fighter *)pl, 1, 16);
    pl[0x710C] = 1;
}

void pl_ayame_move01_init(char *pl)
{
    pl_start_motion((Fighter *)pl, 1, 17);
    *(unsigned char *)(pl + 0x710C) = *(char *)(pl + 0x710B) = 1;
}

void pl_ayame_move02_init(char *pl)
{
    pl_start_motion((Fighter *)pl, 1, 21);
    *(unsigned char *)(pl + 0x710C) = *(char *)(pl + 0x710B) = 1;
}

void pl_ayame_move03_init(char *pl)
{
    pl_start_motion((Fighter *)pl, 1, 22);
    *(unsigned char *)(pl + 0x710C) = *(char *)(pl + 0x710B) = 1;
}

void pl_ayame_move04_init(char *pl)
{
    pl_start_motion((Fighter *)pl, 1, 27);
    *(unsigned char *)(pl + 0x710C) = *(char *)(pl + 0x710B) = 1;
}

void pl_ayame_move05_init(char *pl)
{
    pl_start_motion((Fighter *)pl, 1, 1);
    pl[0x710B] = 1;
}

void pl_ayame_move06_init(char *pl)
{
    pl_start_motion((Fighter *)pl, 1, 25);
    pl[0x710C] = 1;
}

void pl_ayame_move07_init(char *pl)
{
    pl_start_motion((Fighter *)pl, 1, 29);
    *(unsigned char *)(pl + 0x710C) = *(char *)(pl + 0x710B) = 1;
}

void pl_ayame_move08_init(char *pl)
{
    pl_start_motion((Fighter *)pl, 1, 18);
}

void pl_ayame_move09_init(char *pl)
{
    pl_start_motion((Fighter *)pl, 1, 28);
    *(unsigned char *)(pl + 0x710C) = *(char *)(pl + 0x710B) = 1;
}

void pl_ayame_move10_init(char *pl)
{
    pl_start_motion((Fighter *)pl, 1, 0);
    pl[0x710C] = 1;
}

void pl_ayame_move11_init(char *pl)
{
    pl_start_motion((Fighter *)pl, 1, 24);
    *(unsigned char *)(pl + 0x710C) = *(char *)(pl + 0x710B) = 1;
}

void pl_ayame_move12_init(char *pl)
{
    pl_start_motion((Fighter *)pl, 1, 14);
}
