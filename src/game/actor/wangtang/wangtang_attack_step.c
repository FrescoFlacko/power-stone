/* @unit 0c070b98-0c070bf4 */

#include "game/globals.h"
#include "game/protos.h"


void pl_wangtang_aimed_shot_start(Fighter *p)
{
    p->vel.y = 0.0f;
    p->vel.z = 0.0f;
    p->vel.x = 0.0f;
    p->acc.y = 0.0f;
    p->acc.z = 0.0f;
    p->acc.x = 0.0f;
    p->ground_mode = 0;
    pl_start_motion(p, 1, 96);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->timer = 0;
    p->count_a = 0;
    p->step2++;
}
