/* @unit 0c08376c-0c083ce0 -macsave=1 -extra=a=400 */
/* Rouge: end of throw 2, throw 3, and the victim side of the throws. */
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
#define RAND(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))
extern void fx_spawn_rouge_spin_burst(Fighter *p, int a);

/* Throw 2, last phase: waits for the end of the motion. */
void pl_rouge_special_id8(Fighter *fighter)
{
    pl_apply_motion_translation(fighter);
    if (pl_step_motion(fighter))
        pl_end_action_choose_state(fighter);
}

/* Throw 2: runs the handler of the phase. The handlers are named special_id4 to special_id8. */
void pl_rouge_special_id2(Fighter *fighter)
{
    k_rouge_special_id2_handlers[fighter->step](fighter);
}

/* Rouge throw 3, phase 0: places both fighters and starts the scene */
void pl_rouge_special_id3_phase0(Fighter *fighter)
{
    Vec3 unused;

    fighter->hit_on[1] = -1;
    fighter->opponent->hit_on[1] = -1;
    pl_start_motion(fighter, MOT_BANK_POWER, 9);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    pl_start_motion_owner(fighter->opponent, MOT_BANK_POWER, 57);
    fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
    fighter->opponent->effect_flag_b = 1;
    fighter->opponent->effect_flag_c = 1;
    fighter->visible = 1;
    fighter->opponent->visible = 1;
    ((Fighter *)g_players)->pos = ((Fighter *)(g_players + 0x72D0))->pos =
        k_rouge_special_id3_phase0_pos[g_game_state.stage];
    fighter->throw_escape_timer = 0;
    fighter->opponent->step2 = 0;
    fighter->timer = 22;
    fighter->count_a = 0;
    fighter->count_b = 0;
    fighter->count_c = 0;
    fighter->step++;
    fx_spawn_rouge_spin_burst(fighter, 0);
    if (g_game_state.f172 || g_game_state.f171) {
        cam_request_mode_03(31, fighter->slot);
    } else {
        cam_reset_to_default();
        cam_request_mode_03(7, fighter->slot);
    }
    fighter->rot.y = k_rouge_special_id3_phase0_rot[g_game_state.stage] + ANGLE_90;
    fighter->rot.y &= ANGLE_MASK;
    obj_place_linked_ahead(fighter, 1, 0.0f);
}

/* Rouge throw 3, phase 1: plays the chain of hits */
void pl_rouge_special_id3_phase1(Fighter *fighter)
{
    Vec3 pos;

    fighter->hit_on[1] = -1;
    fighter->opponent->hit_on[1] = -1;
    if (!fighter->timer) {
        fighter->timer = 22;
        fighter->count_a++;
        if (fighter->count_a == 9) {
            fighter->step++;
            pl_start_motion(fighter, 4, (signed char)fighter->count_a + 9);
            fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
            snd_play_char_voice(fighter, 5);
            obj_set_owner_hit_record(fighter, 53);
            obj_force_owner_state27(fighter, 53);
            snd_play_hit_se(1 - fighter->slot, 3);
            fighter->hit_on[1] = 0;
            fighter->opponent->hit_on[1] = 0;
        } else {
            pl_start_motion(fighter, 4, (signed char)fighter->count_a + 9);
            fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
            pl_start_motion_owner(fighter->opponent, 4, (signed char)fighter->count_a + 57);
            fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
            snd_play_char_voice(fighter, RAND(3) + 3);
            snd_play_char_voice(fighter->opponent, RAND(2) + 10);
            obj_set_owner_hit_record(fighter, 52);
            thunk_math_mat_get_translate(&PLAYER(fighter->opponent->slot)
                                              ->body[PLAYER(fighter->opponent->slot)->power_form]
                                                    [k_rouge_special3_hand_parts[fighter->count_a]],
                                         &pos);
            fx_spawn_hit_effect(&pos, &fighter->rot, fighter->slot, 1);
            snd_play_hit_se(1 - fighter->slot, k_rouge_special3_hit_se[RAND(5)]);
            fx_spawn_rouge_growing_flash((GameObject *)fighter, &pos);
        }
    }
    fighter->timer--;
}

/* Rouge throw 3, phase 2: waits for the end of the motion */
void pl_rouge_special_id3_phase2(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags) {
        pl_end_action_choose_state(fighter);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    }
}

/* Throw 3, the scene after power attack 6: phase dispatcher. */
void pl_rouge_special_id3(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_rouge_special_id3_phase0(fighter);
        break;
    case 1:
        pl_rouge_special_id3_phase1(fighter);
        break;
    case 2:
        pl_rouge_special_id3_phase2(fighter);
        break;
    }
}

/* Rouge throw victim, phase 0: waits until the thrower lets go */
void pl_rouge_victim_phase0(Fighter *fighter)
{
    if (fighter->opponent->ctrl != PL_CTRL_THROWING)
        pl_end_action_choose_state(fighter);
}

/* Rouge throw victim, phase 1: waits for the motion, then lies down */
void pl_rouge_victim_phase1(Fighter *fighter)
{
    pl_step_motion_owner(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags)
        pl_change_state(fighter, PL_STATE_DOWN, 0);
}

/* Rouge throw victim, phase 2: falls, lands and takes the damage */
void pl_rouge_victim_phase2(Fighter *fighter)
{
    switch (fighter->step3) {
    case 0:
        pl_step_motion_owner(fighter);
        pl_apply_motion_translation(fighter);
        break;
    case 1:
        pl_step_motion_owner(fighter);
        pl_apply_velocity(fighter);
        pl_apply_acceleration(fighter);
        if (pl_landed(fighter, 0.0f)) {
            pl_start_motion_owner(fighter, MOT_BANK_COMMON, MOT_BOUNCE_BACK);
            fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
            obj_set_owner_hit_record(fighter->opponent, 50);
            obj_force_owner_state27(fighter->opponent, 50);
            pl_spawn_floor_impact(fighter);
            cam_set_shake_ramp(10, 10);
            fighter->step3++;
        }
        break;
    case 2:
        pl_step_motion_owner(fighter);
        pl_apply_motion_translation(fighter);
        if (fighter->key_flags)
            pl_change_state(fighter, PL_STATE_DOWN, 0);
        break;
    }
}

/* Rouge throw victim, phase 3: waits until the thrower lets go */
void pl_rouge_victim_phase3(Fighter *fighter)
{
    if (fighter->opponent->ctrl != PL_CTRL_THROWING)
        pl_end_action_choose_state(fighter);
}

/* Runs the victim side of the throw that step2 names. */
void pl_rouge_victim_dispatch(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_rouge_victim_phase0(fighter);
        break;
    case 1:
        pl_rouge_victim_phase1(fighter);
        break;
    case 2:
        pl_rouge_victim_phase2(fighter);
        break;
    case 3:
        pl_rouge_victim_phase3(fighter);
        break;
    }
}
