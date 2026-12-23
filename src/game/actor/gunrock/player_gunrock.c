/* @unit 0c077428-0c07746c */
#include "game/globals.h"
#include "game/protos.h"

void pl_gunrock_play_motion_sounds(int);
int pl_gunrock_frame_hook(int a)
{
    pl_gunrock_play_motion_sounds(a);
    pl_gunrock_stop_attack_voice((Fighter *)a);
    return 0;
}
void pl_gunrock_stop_attack_voice(Fighter *s)
{
    GameObject *t;
    t = (GameObject *)((char *)s + 0x72bc);
    if (t->f0d) {
        if (s->state_id != 11) {
            t->f0d = 0;
            snd_play_char_voice(s, 49);
        }
    }
}
