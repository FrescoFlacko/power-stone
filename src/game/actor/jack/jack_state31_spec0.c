/* @unit 0c0766f0-0c076978 -macsave=1 */
/* Jack: character action (state 33), the throw commands and throw 0. */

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
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern void pl_step_motion_owner(Fighter *);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern void fx_spawn_hit_effect(Vec3 *, Rot3 *, int, int);
extern void snd_play_hit_se(char, int);
extern void obj_set_owner_hit_record(Fighter *, int);
extern void obj_force_owner_state27(Fighter *, int);

extern signed char pl_step_motion(Fighter *);
extern void pl_start_motion(Fighter *, int, int);
extern void pl_start_motion_owner(Fighter *, int, int);
extern void obj_place_linked_ahead(Fighter *, int, float);
extern char pl_detect_special_input(void *, void *);

typedef void (*PlFunc)(Fighter *);

/* Jack character action (state 33): starts motion 7 of bank 3 */
void pl_jack_state31_phase0(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_SCENE, MOT_CHAR_ACTION);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->step2++;
}

/* Waits for its end. */
void pl_jack_state31_phase1(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        fighter->step++;
    }
}

/* Character action (state 33). */
void pl_jack_state31_update(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_jack_state31_phase0(fighter);
        break;
    case 1:
        pl_jack_state31_phase1(fighter);
        break;
    }
}

/* Reads the throw command. The tests go from the most special one down; 99 means no throw. */
int pl_jack_check_special_input(Fighter *fighter)
{
    if (pl_detect_special_input(fighter, k_jack_check_special_input_commands[1])) {
        return 1;
    }
    if (pl_detect_special_input(fighter, k_jack_check_special_input_commands[0])) {
        return 0;
    }
    if (pl_detect_special_input(fighter, k_jack_check_special_input_commands[2])) {
        return 2;
    }
    return 99;
}

/* State 28, the thrower's side: runs the throw of special_index. */
void pl_jack_special_move_dispatch(Fighter *fighter)
{
    g_pl_jack_special_tbl[fighter->special_index](fighter);
}

/* Starts both motions with the opponent 150 units ahead and gives it 10 frames to break free. */
void pl_jack_special0_start(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_POWER, 0);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    pl_start_motion_owner(fighter->opponent, MOT_BANK_POWER, 52);
    fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
    fighter->opponent->effect_flag_b = 1;
    fighter->opponent->effect_flag_c = 1;
    fighter->throw_escape_timer = 10;
    obj_place_linked_ahead(fighter, 0, 150.0f);
    fighter->timer = fighter->opponent->step2 = 0;
    fighter->count_a = 14;
    fighter->step++;
}

/* Plays both sides. When the opponent's motion ends, record 48 throws it off. */
void pl_jack_special0_update(Fighter *fighter)
{
    Vec3 pos;

    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (!fighter->timer) {
        pl_step_motion_owner(fighter->opponent);
        pl_apply_motion_translation(fighter->opponent);
    }
    if (--fighter->count_a == 0) {
        if (!fighter->opponent->power_form) {
            fighter->opponent->effect_flag_a = 1;
        }
    }
    if (fighter->opponent->key_flags && !fighter->timer) {
        thunk_math_mat_get_translate(
            PLAYER(fighter->opponent->slot)->body[PLAYER(fighter->opponent->slot)->power_form],
            &pos);
        fx_spawn_hit_effect(&pos, &fighter->rot, fighter->slot, 1);
        snd_play_hit_se(-fighter->slot + 1, 0);
        fighter->timer = 1;
        obj_set_owner_hit_record(fighter, 48);
        obj_force_owner_state27(fighter, 48);
    }
    if (fighter->key_flags) {
        pl_end_action_choose_state(fighter);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    }
}

/* Throw 0, the thrower's side. */
void pl_jack_special0_dispatch(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_jack_special0_start(fighter);
        break;
    case 1:
        pl_jack_special0_update(fighter);
        break;
    }
}
