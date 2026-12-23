/* @unit 0c0a4030-0c0a40e4 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"


void snd_play_test_common_se(unsigned char n)
{
    if (n > 54 && n < 64) {
        return;
    }
    if (n > 70 && n < 128) {
        return;
    }
    if (n > 173) {
        return;
    }
    snd_play_se(g_151200[n]);
}

void snd_play_test_player_voice(signed char n, signed char k)
{
    if ((unsigned char)n > 31 && (unsigned char)n < 48) {
        return;
    }
    if ((unsigned char)n > 63) {
        return;
    }
    snd_play_se(g_151600[n] + k * 512);
}

void snd_play_test_select_se(signed char n)
{
    if ((unsigned char)n > 24) {
        return;
    }
    snd_play_se(g_151800[n]);
}
