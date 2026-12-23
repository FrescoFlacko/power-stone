/* @unit 0c0834c0-0c0835dc -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    short count;
    signed char used;
} Work;

void pl_rouge_special_id1_phase1(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (--p->count_a == 0 && !p->opponent->power_form) {
        p->opponent->effect_flag_a = 1;
    }
    if (--p->timer == 0) {
        obj_set_owner_hit_record(p, 51);
        cam_set_shake_ramp(10, 10);
    }
    if (p->key_flags) {
        pl_end_action_choose_state(p);
        p->motion_dirty_a = p->motion_dirty_b = 1;
    }
}

void pl_rouge_special_id4(Fighter *p)
{
    p->opponent->pos = p->pos;
    p->opponent->rot.y = (p->rot.y + 0x8000) & 0xFFFF;
    pl_start_motion(p, 4, 2);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    pl_start_motion_owner(p->opponent, 4, 55);
    p->opponent->motion_dirty_a = p->opponent->motion_dirty_b = 1;
    p->opponent->effect_flag_b = 1;
    p->opponent->effect_flag_c = 1;
    p->timer = 0;
    p->count_a = 85;
    p->step++;
    p->opponent->step2 = 2;
    p->opponent->f0c = 0;
}
