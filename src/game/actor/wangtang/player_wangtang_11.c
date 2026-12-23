/* @unit 0c071b2c-0c071c50 */
#include "game/globals.h"
#include "game/protos.h"

void pl_wangtang_special2_phase1(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    pl_step_motion_owner(p->opponent);
    pl_apply_motion_translation(p->opponent);
    if (!(--p->count_a)) {
        if (!p->opponent->power_form) {
            p->opponent->effect_flag_a = 1;
        }
    }
    if (p->timer) {
        p->timer--;
    } else {
        p->step++;
        snd_play_char_voice(p->opponent, 12);
        pl_wangtang_special2_phase2(p);
    }
}
void pl_wangtang_special2_phase2(Fighter *p)
{
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    p->opponent->pos.y = p->pos.y;
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    pl_step_motion_owner(p->opponent);
    pl_apply_motion_translation(p->opponent);
    if (pl_landed(p, 0.0f)) {
        cam_set_shake_ramp(10, 10);
        obj_set_owner_hit_record(p, 50);
        obj_force_owner_state27(p, 50);
        pl_spawn_floor_impact(p);
        pl_start_motion(p, 4, 4);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->timer = 17;
        p->step++;
    }
}
