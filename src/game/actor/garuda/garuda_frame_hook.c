/* @unit 0c07ac0c-0c07ac20 */
/* Garuda: the hook that runs once per frame in every state. */
#include "game/globals.h"
#include "game/protos.h"

extern void pl_garuda_play_motion_sounds(void);
int pl_garuda_frame_hook(void)
{
    pl_garuda_play_motion_sounds();
    return 0;
}
