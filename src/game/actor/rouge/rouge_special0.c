/* @unit 0c083194-0c0834c0 -macsave=1 -extra=a=400 */
/* Rouge: throw 0, and the start of throw 1, which the game never uses. */
#define OWN_g_players
#define OWN_pl_start_motion
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern void pl_start_motion(Fighter *, char, char);

extern void fx_spawn_rouge_sparks(Fighter *, Vec3 *, int, int, float);
extern void pl_set_status_effect(Fighter *, int);

/* Rouge throw 0, phase 0: grabs the opponent */
void pl_rouge_special_id0_phase0(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_POWER, 1);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    pl_start_motion_owner(fighter->opponent, MOT_BANK_POWER, 49);
    fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
    fighter->opponent->effect_flag_b = 1;
    fighter->opponent->effect_flag_c = 1;
    fighter->throw_escape_timer = 10;
    obj_place_linked_ahead(fighter, 1, 100.0f);
    fighter->opponent->step2 = 0;
    fighter->timer = 0;
    fighter->count_a = 14;
    fighter->count_b = 0;
    fighter->step++;
}

/* Rouge throw 0, phase 1: burns the opponent, damage and end */
void pl_rouge_special_id0_phase1(Fighter *fighter)
{
    Vec3 pos;

    fighter->timer++;
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    pl_step_motion_owner(fighter->opponent);
    pl_apply_motion_translation(fighter->opponent);
    if (--fighter->count_a == 0 && !fighter->opponent->power_form)
        fighter->opponent->effect_flag_a = 1;
    if (fighter->timer < 40)
        if (fighter->timer % 2 == 0) {
            thunk_math_mat_get_translate(
                &PLAYER(fighter->slot)->body[PLAYER(fighter->slot)->power_form][12], &pos);
            fx_spawn_rouge_sparks(fighter, &pos, 15, 0, 0.049999997f);
        }
    if (fighter->timer == 11) {
        obj_set_owner_hit_record(fighter, 49);
        pl_set_status_effect(fighter->opponent, 64);
        snd_play_hit_se(-fighter->slot + 1, 2);
    }
    if (fighter->timer == 41)
        fx_spawn_rouge_spark_burst_set((GameObject *)fighter, 0);
    if (fighter->opponent->key_flags && !fighter->count_b) {
        fighter->count_b = 1;
        obj_set_owner_hit_record(fighter, 48);
        obj_force_owner_state27(fighter, 48);
        snd_play_hit_se(-fighter->slot + 1, 3);
    }
    if (fighter->key_flags) {
        pl_end_action_choose_state(fighter);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    } else if (fighter->timer == 1) {
        thunk_math_mat_get_translate(
            &PLAYER(fighter->opponent->slot)->body[PLAYER(fighter->opponent->slot)->power_form][4],
            &pos);
        fx_spawn_hit_effect(&pos, &fighter->opponent->rot, fighter->opponent->slot, 1);
        snd_play_hit_se(-fighter->slot + 1, 0);
    }
}

/* Throw 0: phase dispatcher. */
void pl_rouge_special_id0(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_rouge_special_id0_phase0(fighter);
        break;
    case 1:
        pl_rouge_special_id0_phase1(fighter);
        break;
    }
}

/* Unused Rouge throw 1, phase 0: grabs the opponent */
void pl_rouge_special_id1_phase0(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_POWER, 7);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    pl_start_motion_owner(fighter->opponent, MOT_BANK_POWER, 66);
    fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
    fighter->opponent->effect_flag_b = 1;
    fighter->opponent->effect_flag_c = 1;
    obj_place_linked_ahead(fighter, 1, 90.0f);
    fighter->opponent->step2 = 1;
    fighter->opponent->work_pos.x = fighter->opponent->pos.x;
    fighter->opponent->work_pos.z = fighter->opponent->pos.z;
    fighter->timer = 55;
    fighter->count_a = 56;
    fighter->step++;
}
