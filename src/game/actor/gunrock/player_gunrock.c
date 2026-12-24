/* @unit 0c077428-0c07746c */
/* Gunrock: the hook that runs once per frame in every state. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

void pl_gunrock_play_motion_sounds(int);
int pl_gunrock_frame_hook(int fighter)
{
    pl_gunrock_play_motion_sounds(fighter);
    pl_gunrock_stop_attack_voice((Fighter *)fighter);
    return 0;
}
/* Plays voice 49 once when Gunrock leaves the power attack state */
void pl_gunrock_stop_attack_voice(Fighter *fighter)
{
    GameObject *work;
    work = (GameObject *)((char *)fighter + 0x72bc);
    if (work->work_b) {
        if (fighter->state_id != PL_STATE_SPECIAL) {
            work->work_b = 0;
            snd_play_char_voice(fighter, 49);
        }
    }
}
