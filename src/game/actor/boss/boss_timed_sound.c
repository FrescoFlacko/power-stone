/* @unit 0c08bf90-0c08c074 @fill 00 -extra=a=400 */

#include "game/globals.h"
#include "game/protos.h"


void pl_boss_win_pose_update(Fighter *p)
{
    switch (p->step) {
    case 0:
        switch (p->step2) {
        case 0:
        case 1:
            pl_start_motion(p, 3, 2);
            p->timer = 40;
            break;
        case 2:
        case 3:
            pl_start_motion(p, 3, 1);
            break;
        }
        if (0U)
            pl_start_motion(p, 3, 1);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->step++;
        break;
    case 1:
        switch (p->step2) {
        case 0:
        case 1:
            if (--p->timer == 0) {
                p->step++;
                snd_play_char_voice(p, 1);
                p->timer = 118;
            }
            break;
        }
        goto step;
    case 2:
        switch (p->step2) {
        case 0:
        case 1:
            if (--p->timer == 0) {
                p->step++;
                snd_play_char_voice(p, 1);
            }
            break;
        }
        goto step;
    case 3:
    step:
        pl_step_motion(p);
        break;
    }
}
