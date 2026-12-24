/* @unit 0c06588c-0c0658b8 */
/* Attack while getting up. */
#include "game/globals.h"
#include "game/protos.h"

/* Mode 14: ends with the motion. */
void pl_mode14_update(void *fighter)
{
    if (pl_step_motion(fighter))
        pl_end_action_choose_state(fighter);
}
