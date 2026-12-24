/* @unit 0c0a40e4-0c0a419c -extra=a=400 */
/* Sound test rows: ending, transformation and stage sounds */
#include "game/globals.h"
#include "game/protos.h"


/* Sound test row STAGE SE: plays a stage sound */
void snd_play_test_stage_se(signed char se_id)
{
    if ((unsigned char)se_id > 5 && (unsigned char)se_id < 16) {
        return;
    }
    if ((unsigned char)se_id > 20 && (unsigned char)se_id < 32) {
        return;
    }
    if ((unsigned char)se_id > 41 && (unsigned char)se_id < 48) {
        return;
    }
    if ((unsigned char)se_id > 52 && (unsigned char)se_id < 64) {
        return;
    }
    if ((unsigned char)se_id > 71) {
        return;
    }
    snd_play_se(g_t518c0[se_id]);
}

/* Sound test row HENSHIN: plays a transformation sound */
void snd_play_test_henshin_se(signed char se_id)
{
    if ((unsigned char)se_id > 4 && (unsigned char)se_id < 18) {
        return;
    }
    if ((unsigned char)se_id > 21) {
        return;
    }
    snd_play_se(g_t51178[se_id]);
}

/* Sound test row ENDING: plays an ending sound */
void snd_play_test_ending_se(signed char se_id)
{
    if ((unsigned char)se_id > 19) {
        return;
    }
    snd_play_se(g_t51ac0[se_id]);
}
