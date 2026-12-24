/* @unit 0c0a4030-0c0a40e4 -extra=a=400 */
/* Sound test rows: common, select and character voice sounds */
#include "game/globals.h"
#include "game/protos.h"


/* Sound test row COMMON: plays a common sound */
void snd_play_test_common_se(unsigned char se_id)
{
    if (se_id > 54 && se_id < 64) {
        return;
    }
    if (se_id > 70 && se_id < 128) {
        return;
    }
    if (se_id > 173) {
        return;
    }
    snd_play_se(g_151200[se_id]);
}

/* Sound test row PLAYER: plays a character voice */
void snd_play_test_player_voice(signed char voice_id, signed char k)
{
    if ((unsigned char)voice_id > 31 && (unsigned char)voice_id < 48) {
        return;
    }
    if ((unsigned char)voice_id > 63) {
        return;
    }
    snd_play_se(g_151600[voice_id] + k * 512);
}

/* Sound test row SELE: plays a select screen sound */
void snd_play_test_select_se(signed char se_id)
{
    if ((unsigned char)se_id > 24) {
        return;
    }
    snd_play_se(g_151800[se_id]);
}
