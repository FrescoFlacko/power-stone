/* @unit 0c06588c-0c0658b8 */
#include "game/globals.h"
#include "game/protos.h"

void pl_mode14_update(void *p)
{
    if (pl_step_motion(p))
        pl_end_action_choose_state(p);
}
