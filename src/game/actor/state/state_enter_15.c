/* @unit 0c0a0dd0-0c0a0eec -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    short count;
    signed char used;
} Work;
#define RAND(n) ((unsigned int)(math_rand_float() * 255.0f) % (n))

void pl_enter_state_15(Fighter *p, char mode)
{
    p->state_id = 15;
    p->ground_mode = 3;
    p->vel.x = p->vel.z = p->vel.y = p->acc.x = p->acc.z = 0.0f;
    p->acc.y = p->gravity;
    p->hit_on[1] = 1;
    pl_reset_pose(p);
    p->effect_flag_a = 0;
    p->effect_flag_b = 0;
    p->effect_flag_c = 0;
    switch (mode) {
    case 0:
    default:
        p->f7205 = 0;
        pl_start_motion(p, 2, 144);
        break;
    case 1:
        p->f7205 = 1;
        pl_start_motion(p, 2, 145);
        break;
    case 2:
        p->f7205 = 0;
        pl_start_motion(p, 2, 144);
        p->rot.y = (p->rot.y + 0x8000) & 0xFFFF;
        break;
    case 3:
        p->f7205 = 1;
        pl_start_motion(p, 2, 145);
        p->rot.y = (p->rot.y + 0x8000) & 0xFFFF;
        break;
    }
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->f7225 = 0;
    p->timer = g_state15_wait_tbl[RAND(32)];
}
