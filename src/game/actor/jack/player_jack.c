/* @unit 0c072818-0c07282c */
/* Jack: the hook that runs once per frame in every state. */
#include "game/globals.h"
#include "game/protos.h"

extern void pl_jack_motion_sfx(void);
int pl_jack_frame_hook(void)
{
    pl_jack_motion_sfx();
    return 0;
}
