/* @unit 0c084304-0c084310 */
#define OWN_pl_start_motion
#include "game/globals.h"
#include "game/protos.h"

void pl_start_motion(int a, int b, int c);
void pl_kraken_move13_init(int a)
{
    pl_start_motion(a, 1, 29);
}
