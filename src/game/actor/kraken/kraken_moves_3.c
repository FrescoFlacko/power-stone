/* @unit 0c084304-0c084310 */
/* Kraken: start of move 13. See kraken_moves_1.c for the others. */
#define OWN_pl_start_motion
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

void pl_start_motion(int a, int b, int c);
void pl_kraken_move13_init(int fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 29);
}
