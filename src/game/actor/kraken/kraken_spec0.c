/* @unit 0c08669c-0c086a04 -macsave=1 -extra=a=400 */
/* Kraken: choice of the throw, and throw 0. */
#define OWN_snd_play_hit_se
#define OWN_fx_spawn_hit_effect
#define OWN_g_players
#define OWN_obj_force_owner_state27
#define OWN_obj_place_linked_ahead
#define OWN_obj_set_owner_hit_record
#define OWN_pl_detect_special_input
#define OWN_pl_start_motion
#define OWN_pl_start_motion_owner
#define OWN_pl_step_motion
#define OWN_pl_step_motion_owner
#define OWN_snd_play_char_voice
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern void pl_start_motion(Fighter *, int, int);
extern signed char pl_step_motion(Fighter *);
extern void pl_start_motion_owner(Fighter *, int, int);
extern void obj_place_linked_ahead(Fighter *, int, float);
extern char pl_detect_special_input(void *, void *);

extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern void pl_step_motion_owner(Fighter *);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern void fx_spawn_hit_effect(Vec3 *, Rot3 *, int, int);
extern void snd_play_hit_se(char, int);
extern void obj_set_owner_hit_record(Fighter *, int);
extern void obj_force_owner_state27(Fighter *, int);
extern void snd_play_char_voice(Fighter *, int);

typedef void (*PlFunc)(Fighter *);

/* Reads the throw command. The tests go from the most special one down; 99 means no throw. */
int pl_kraken_get_state28_action(Fighter *fighter)
{
    if (pl_detect_special_input(fighter, k_kraken_get_state28_action_commands[1])) {
        return 1;
    }
    if (pl_detect_special_input(fighter, k_kraken_get_state28_action_commands[0])) {
        return 0;
    }
    if (pl_detect_special_input(fighter, k_kraken_get_state28_action_commands[2])) {
        return 2;
    }
    return 99;
}

/* State 28, the thrower's side: runs the throw of special_index. */
void pl_kraken_special_move_dispatch(Fighter *fighter)
{
    k_kraken_special_move_dispatch_handlers[fighter->special_index](fighter);
}

/* Kraken throw 0, phase 0: grabs the opponent */
void pl_kraken_special_id0_phase0(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_POWER, 0);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    pl_start_motion_owner(fighter->opponent, MOT_BANK_POWER, 48);
    fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
    fighter->opponent->effect_flag_b = 1;
    fighter->opponent->effect_flag_c = 1;
    if (!fighter->opponent->power_form) {
        fighter->opponent->effect_flag_a = 1;
    }
    obj_place_linked_ahead(fighter, 0, 180.0f);
    fighter->opponent->step = 1;
    fighter->timer = 0;
    fighter->step++;
}

/* Kraken throw 0, phase 1: hits at fixed frames, damage and end */
void pl_kraken_special_id0_phase1(Fighter *fighter)
{
    Vec3 pos;

    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (!fighter->timer) {
        pl_step_motion_owner(fighter->opponent);
        pl_apply_motion_translation(fighter->opponent);
    }
    if (fighter->opponent->key_flags && !fighter->timer) {
        fighter->timer = 1;
        obj_set_owner_hit_record(fighter, 48);
        obj_force_owner_state27(fighter, 48);
    }
    switch (fighter->motion_frame) {
    case 1:
        thunk_math_mat_get_translate(
            &PLAYER(fighter->slot)->body[PLAYER(fighter->slot)->power_form][8], &pos);
        fx_spawn_hit_effect(&pos, &fighter->rot, fighter->slot, 1);
        snd_play_hit_se(-fighter->slot + 1, 0);
        break;
    case 24:
    case 52:
        snd_play_char_voice(fighter->opponent, 10);
    case 35:
    case 42:
    case 72:
    case 82:
        obj_set_owner_hit_record(fighter, 55);
        thunk_math_mat_get_translate(
            &PLAYER(fighter->opponent->slot)->body[PLAYER(fighter->opponent->slot)->power_form][4],
            &pos);
        fx_spawn_hit_effect(&pos, &fighter->rot, fighter->slot, 1);
        snd_play_hit_se(-fighter->slot + 1, 0);
        break;
    case 62:
        snd_play_char_voice(fighter->opponent, 11);
        obj_set_owner_hit_record(fighter, 55);
        thunk_math_mat_get_translate(
            &PLAYER(fighter->opponent->slot)->body[PLAYER(fighter->opponent->slot)->power_form][4],
            &pos);
        fx_spawn_hit_effect(&pos, &fighter->rot, fighter->slot, 1);
        snd_play_hit_se(-fighter->slot + 1, 0);
        break;
    case 93:
        snd_play_char_voice(fighter->opponent, 10);
        obj_set_owner_hit_record(fighter, 55);
        thunk_math_mat_get_translate(
            &PLAYER(fighter->opponent->slot)->body[PLAYER(fighter->opponent->slot)->power_form][4],
            &pos);
        fx_spawn_hit_effect(&pos, &fighter->rot, fighter->slot, 1);
        snd_play_hit_se(-fighter->slot + 1, 0);
        break;
    case 113:
        thunk_math_mat_get_translate(
            &PLAYER(fighter->slot)->body[PLAYER(fighter->slot)->power_form][15], &pos);
        fx_spawn_hit_effect(&pos, &fighter->rot, fighter->slot, 1);
        snd_play_hit_se(-fighter->slot + 1, 3);
        break;
    }
    if (fighter->key_flags) {
        pl_end_action_choose_state(fighter);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    }
}

/* Throw 0: phase dispatcher. */
void pl_kraken_special_id0(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_kraken_special_id0_phase0(fighter);
        break;
    case 1:
        pl_kraken_special_id0_phase1(fighter);
        break;
    }
}
