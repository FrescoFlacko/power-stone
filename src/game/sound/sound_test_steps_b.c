/* @unit 0c0a40e4-0c0a419c -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"


void snd_play_test_stage_se(signed char n)
{
    if ((unsigned char)n > 5 && (unsigned char)n < 16) {
        return;
    }
    if ((unsigned char)n > 20 && (unsigned char)n < 32) {
        return;
    }
    if ((unsigned char)n > 41 && (unsigned char)n < 48) {
        return;
    }
    if ((unsigned char)n > 52 && (unsigned char)n < 64) {
        return;
    }
    if ((unsigned char)n > 71) {
        return;
    }
    snd_play_se(g_t518c0[n]);
}

void snd_play_test_henshin_se(signed char n)
{
    if ((unsigned char)n > 4 && (unsigned char)n < 18) {
        return;
    }
    if ((unsigned char)n > 21) {
        return;
    }
    snd_play_se(g_t51178[n]);
}

void snd_play_test_ending_se(signed char n)
{
    if ((unsigned char)n > 19) {
        return;
    }
    snd_play_se(g_t51ac0[n]);
}
