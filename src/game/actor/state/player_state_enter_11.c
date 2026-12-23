/* @unit 0c0a0ccc-0c0a0dd0 */
#include "game/globals.h"
#include "game/protos.h"

extern void pl_vib_start_preset(void *p, int a);
extern void fx_spawn_item_model_flash(Fighter *p);
void pl_enter_state_09(Fighter *p)
{
    p->state_id = 9;
    if (p->ground_mode != 2) {
        pl_start_motion(p, 2, 109);
    } else {
        pl_start_motion(p, 2, 113);
        p->vel.y /= 2.0f;
    }
    p->motion_dirty_a = p->motion_dirty_b = 1;
    if (p->state_prev != 9)
        p->rot.y = pl_angle_to_opponent(p);
    p->vel.x = math_cos_angle16(0x1c000 - p->rot.y) * 10.0f;
    p->vel.z = math_sin_angle16(0x1c000 - p->rot.y) * 10.0f;
    p->acc.x = -p->vel.x / 15.0f;
    p->acc.z = -p->vel.z / 15.0f;
    p->vel.y = p->acc.y = 0;
    *(short *)((char *)p + 236) = 15;
    snd_play_side_se(p->slot, 51);
    pl_vib_start_preset(p, 10);
    pl_vib_start_preset((void *)((int)p->opponent), 6);
    fx_spawn_item_model_flash(p);
}
