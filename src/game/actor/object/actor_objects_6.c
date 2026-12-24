/* @unit 0c08c648-0c08c864 */
/* Final boss, throw 2: from the dive to the end, and the boss as the victim of a throw. */
#include "game/globals.h"
#include "../include/ps1_constants.h"

extern signed char pl_step_motion(Fighter *);
extern signed char pl_landed(Fighter *, float);
extern void pl_start_motion(Fighter *, int, int), pl_apply_velocity(Fighter *),
    pl_apply_acceleration(Fighter *), pl_apply_motion_translation(Fighter *);
extern float math_cos_angle16(int), math_sin_angle16(int);
extern void cam_set_shake_ramp(int, int), obj_set_owner_hit_record(Fighter *, int),
    obj_force_owner_state27(Fighter *, int), pl_spawn_hit_effect_with_se(Fighter *),
    pl_end_action_reset(Fighter *), pl_end_action_choose_state(Fighter *);
extern char _quick_odd_mvn;
/* Boss throw 2, phase 2: spins down, crashes and deals the damage */
void pl_boss_special_id2_phase2(Fighter *fighter)
{
    pl_step_motion(fighter);
    fighter->opponent->pos = fighter->pos;
    if (fighter->timer-- <= 0) {
        fighter->target_yaw = (unsigned short)((short)fighter->target_yaw + 0x160);
        fighter->rot.y = (unsigned short)(fighter->rot.y + (short)fighter->target_yaw);
        fighter->opponent->rot.y = (unsigned short)(fighter->rot.y + ANGLE_180);
    }
    if (pl_landed(fighter, 0.0f)) {
        pl_start_motion(fighter, MOT_BANK_POWER, 3);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->vel.y = 18.0f;
        fighter->acc.y = -0.9f;
        fighter->vel.x = math_cos_angle16(HEADING_BASE - fighter->rot.y) * 3.3f;
        fighter->vel.z = math_sin_angle16(HEADING_BASE - fighter->rot.y) * 3.3f;
        fighter->rot.y = (unsigned short)(fighter->rot.y + ANGLE_180);
        cam_set_shake_ramp(10, 10);
        obj_set_owner_hit_record(fighter, 50);
        obj_force_owner_state27(fighter, 50);
        fighter->step++;
        return;
    }
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
}
/* Boss throw 2, phase 3: bounces and lands */
void pl_boss_special_id2_phase3(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->vel.y < 0.0f && pl_landed(fighter, 0.0f)) {
        pl_spawn_hit_effect_with_se(fighter);
        pl_start_motion(fighter, MOT_BANK_ATTACK, 146);
        fighter->step++;
        return;
    }
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
}
/* Boss throw 2, phase 4: waits for the end of the motion */
void pl_boss_special_id2_phase4(Fighter *fighter)
{
    if (pl_step_motion(fighter))
        pl_end_action_reset(fighter);
}
/* Boss throw 2: runs the handler of the phase. */
void obj_run_phase_handler(Fighter *fighter)
{
    g_obj_phase_handler_tab[fighter->step](fighter);
}
/* Boss as victim, phase 0: waits until the other leaves the attack state */
void pl_boss_victim_phase0(Fighter *fighter)
{
    if (((Fighter *)fighter->opponent)->state_id != PL_STATE_SPECIAL)
        pl_end_action_choose_state(fighter);
}
/* Boss as victim, phase 1: waits until the other leaves the attack state */
void pl_boss_victim_phase1(Fighter *fighter)
{
    if (((Fighter *)fighter->opponent)->state_id != PL_STATE_SPECIAL)
        pl_end_action_choose_state(fighter);
}
/* Boss as victim: phase dispatcher */
void pl_boss_victim_dispatch(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_boss_victim_phase0(fighter);
        break;
    case 1:
        pl_boss_victim_phase1(fighter);
        break;
    }
}
