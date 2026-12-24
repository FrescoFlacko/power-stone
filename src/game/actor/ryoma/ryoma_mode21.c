/* @unit 0c06cab4-0c06cf4c -macsave=1 -extra=a=400 */
/* Ryoma: throw 0, a chain of slashes, and the start of throw 2. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

#define PLAYER(n) ((Fighter *)(((char *)g_players) + (unsigned short)((n)*0x72D0)))

typedef struct {
    int time;
    int kind;
} HitCue;
extern HitCue k_ryoma_action21_hit_cues[];

/* Throw 0, phase 0: grabs the opponent, who can still escape for 10 frames. */
void pl_ryoma_action21_phase0(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_POWER, 0);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    pl_start_motion_owner(fighter->opponent, MOT_BANK_POWER, 48);
    fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
    if (!fighter->opponent->power_form)
        fighter->opponent->effect_flag_a = 1;
    fighter->opponent->effect_flag_b = 1;
    fighter->opponent->effect_flag_c = 1;
    fighter->effect_flag_c = 1;
    fighter->throw_escape_timer = 10;
    obj_place_linked_ahead(fighter, 0, 120.0f);
    fighter->timer = 0;
    fighter->count_a = 0;
    fighter->opponent->step2 = 0;
    fighter->opponent->step3 = 0;
    fighter->step++;
}

/* Throw 0, phase 1: a table gives frame and body part of each blow (hit record 52); the last one in frame 138 does
   the final damage (53). */
void pl_ryoma_action21_phase1(Fighter *fighter)
{
    Fighter *target;
    Vec3 pos;

    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    fighter->timer++;
    if (fighter->timer == k_ryoma_action21_hit_cues[fighter->count_a].time) {
        switch (k_ryoma_action21_hit_cues[fighter->count_a].kind) {
        case 0:
            thunk_math_mat_get_translate(
                &(target = PLAYER(fighter->opponent->slot))->body[target->power_form][4], &pos);
            snd_play_hit_se(-fighter->slot + 1, 7);
            snd_play_side_se(fighter->slot, 7);
            snd_play_char_voice(fighter, 3);
            break;
        case 1:
            thunk_math_mat_get_translate(
                &(target = PLAYER(fighter->opponent->slot))->body[target->power_form][0], &pos);
            snd_play_hit_se(-fighter->slot + 1, 7);
            snd_play_side_se(fighter->slot, 7);
            snd_play_char_voice(fighter, 3);
            break;
        case 2:
            thunk_math_mat_get_translate(
                &(target = PLAYER(fighter->opponent->slot))->body[target->power_form][2], &pos);
            snd_play_hit_se(-fighter->slot + 1, 7);
            snd_play_side_se(fighter->slot, 7);
            snd_play_char_voice(fighter, 3);
            break;
        }
        fx_spawn_hit_effect(&pos, &fighter->rot, fighter->slot, 5);
        obj_set_owner_hit_record(fighter, 52);
        fighter->count_a++;
    }
    if (fighter->timer == 41)
        snd_play_char_voice(fighter->opponent, 10);
    else if (fighter->timer == 69)
        snd_play_char_voice(fighter->opponent, 11);
    else if (fighter->timer == 96)
        snd_play_char_voice(fighter->opponent, 10);
    if (fighter->timer == 138) {
        obj_set_owner_hit_record(fighter, 53);
        obj_force_owner_state27(fighter, 53);
        thunk_math_mat_get_translate(
            &(target = PLAYER(fighter->opponent->slot))->body[target->power_form][2], &pos);
        fx_spawn_hit_effect(&pos, &fighter->rot, fighter->slot, 5);
        if (!fighter->opponent->power_form)
            fighter->opponent->effect_flag_a = 1;
        snd_play_hit_se(-fighter->slot + 1, 10);
    }
    if (fighter->timer == 1) {
        thunk_math_mat_get_translate(
            &(target = PLAYER(fighter->slot))->body[target->power_form][12], &pos);
        fx_spawn_hit_effect(&pos, &fighter->rot, fighter->slot, 1);
        snd_play_hit_se(-fighter->slot + 1, 0);
    }
    if (fighter->timer == 36) {
        if (!fighter->power_form)
            fx_spawn_on_player_part(fighter->slot, 1, 5, 1, 124, 66,
                                    (Vec3 *)(&(*(int *)&k_ryoma_part5_trail_from)),
                                    (Vec3 *)(&(*(int *)&k_ryoma_part5_trail_to)));
        else
            fx_spawn_on_player_part(fighter->slot, 1, 5, 1, 124, 66,
                                    (Vec3 *)(&(*(int *)&k_ryoma_power_part5_trail_from)),
                                    (Vec3 *)(&(*(int *)&k_ryoma_power_part5_trail_to)));
    }
    if (fighter->timer == 10)
        fx_spawn_ryoma_mode21((GameObject *)fighter);
    if (fighter->key_flags) {
        pl_end_action_choose_state(fighter);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    }
}

/* Throw 0: phase dispatcher. */
void pl_ryoma_update_action_21(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_ryoma_action21_phase0(fighter);
        break;
    case 1:
        pl_ryoma_action21_phase1(fighter);
        break;
    }
}

/* Throw 2: both fighters go up together. */
void pl_ryoma_special2_phase0(Fighter *fighter)
{
    obj_place_linked_ahead(fighter, 0, 140.0f);
    pl_start_motion(fighter, MOT_BANK_POWER, 3);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    pl_start_motion_owner(fighter->opponent, MOT_BANK_POWER, 52);
    fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
    fighter->vel.x = fighter->vel.z = 0.0f;
    fighter->acc.x = fighter->acc.z = 0.0f;
    fighter->vel.y = 14.0f;
    fighter->acc.y = -1.0f;
    fighter->effect_flag_c = 1;
    if (!fighter->opponent->power_form)
        fighter->opponent->effect_flag_a = 1;
    fighter->opponent->effect_flag_b = 1;
    fighter->opponent->effect_flag_c = 1;
    fighter->timer = 12;
    fighter->step++;
    fighter->opponent->step2 = 2;
    fighter->opponent->step3 = 0;
    fighter->count_b = 0;
}
