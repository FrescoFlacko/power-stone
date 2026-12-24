/* @unit 0c0818c4-0c081bd8 */
/* Rouge: power attacks 1 and 3, the row of shots on the ground and in the air. */
#include "game/globals.h"
#include "../include/ps1_constants.h"

typedef struct {
    Joint m[20];
} Pose;
extern signed char pl_step_motion(Fighter *);
extern void pl_step_motion_owner(Fighter *);
extern void pl_start_motion(Fighter *, int, int);
extern void pl_start_motion_owner(Fighter *, int, int);
extern void pl_apply_velocity(Fighter *);
extern void pl_apply_acceleration(Fighter *);
extern void pl_apply_motion_translation(Fighter *);
extern void pl_end_action_choose_state(Fighter *);
extern signed char pl_landed(Fighter *, float);
extern int pl_angle_to_opponent(Fighter *);
extern void pl_turn_to_opponent(Fighter *, int);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void snd_play_char_voice(Fighter *, int);
extern GameObject *fx_spawn_25(GameObject *, char);
extern signed char pl_try_cancel_into_special(Fighter *, int);

/* Rouge power attack 1, phase 0: spends gauge and starts */
void pl_rouge_attack_kind1_phase0(Fighter *fighter)
{
    fighter->step++;
    if ((fighter->power_gauge -= 240.0f) < 0)
        fighter->power_gauge = 0;
    fighter->rot.y = pl_angle_to_opponent(fighter);
    fighter->vel.z = 0.0f;
    fighter->vel.x = 0.0f;
    fighter->acc.z = 0.0f;
    fighter->acc.x = 0.0f;
    fighter->vel.y = 0.0f;
    fighter->ground_mode = GROUND_STAND;
    pl_start_motion(fighter, MOT_BANK_ATTACK, 96);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    snd_play_char_voice(fighter, 24);
    fighter->count_b = fighter->count_a = 0;
}

/* Rouge power attack 1, phase 1: short wait */
void pl_rouge_attack_kind1_phase1(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->count_a < 120)
        fighter->count_a++;
    if (fighter->count_a > 9) {
        fighter->step++;
        pl_start_motion(fighter, MOT_BANK_ATTACK, 97);
        fighter->count_a = 0;
    }
}

/* Rouge power attack 1, phase 2: fires shots at the opponent every five frames */
void pl_rouge_attack_kind1_phase2(Fighter *fighter)
{
    pl_step_motion(fighter);
    fighter->count_a++;
    if (fighter->count_a == 10)
        snd_play_char_voice(fighter, 50);
    if (fighter->count_a >= 10) {
        if (fighter->count_a % 5 == 0) {
            fighter->count_b++;
            fighter->rot.y = pl_angle_to_opponent(fighter);
            fx_spawn_25((GameObject *)fighter, fighter->count_b);
        }
    }
    if (fighter->count_a == 40) {
        fighter->step++;
        pl_start_motion(fighter, MOT_BANK_ATTACK, 98);
    }
}

/* Rouge power attack 1, phase 3: ends the action */
void pl_rouge_attack_kind1_phase3(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        fighter->attack_kind = 0;
        pl_end_action_choose_state(fighter);
    }
}

/* Rouge power attack 1: phase dispatcher */
void pl_rouge_attack_kind1(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_rouge_attack_kind1_phase0(fighter);
        break;
    case 1:
        pl_rouge_attack_kind1_phase1(fighter);
        break;
    case 2:
        pl_rouge_attack_kind1_phase2(fighter);
        break;
    case 3:
        pl_rouge_attack_kind1_phase3(fighter);
        break;
    }
}

/* Rouge power attack 3, phase 0: spends gauge and starts in the air */
void pl_rouge_attack_kind3_phase0(Fighter *fighter)
{
    fighter->step++;
    if ((fighter->power_gauge -= 240.0f) < 0)
        fighter->power_gauge = 0;
    fighter->ground_mode = GROUND_AIR;
    pl_start_motion(fighter, MOT_BANK_ATTACK, 99);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    snd_play_char_voice(fighter, 26);
    snd_play_char_voice(fighter, 48);
    fighter->timer = 0;
}

/* Rouge power attack 3, phase 1: waits for the end of the shot motion */
void pl_rouge_attack_kind3_phase1(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        fighter->step++;
        pl_start_motion(fighter, MOT_BANK_BASIC, MOT_FALL_AFTER_MOVE);
    }
}

/* Rouge power attack 3, phase 2: falls and lands, can chain another power attack */
void pl_rouge_attack_kind3_phase2(Fighter *fighter)
{
    if (!pl_try_cancel_into_special(fighter, 3)) {
        pl_apply_acceleration(fighter);
        pl_apply_velocity(fighter);
        pl_step_motion(fighter);
        if (fighter->vel.y < 0.0f && pl_landed(fighter, 0.0f)) {
            fighter->step++;
            pl_start_motion(fighter, MOT_BANK_BASIC, MOT_LAND);
        }
    }
}

/* Rouge power attack 3, last phase: ends the action */
void pl_rouge_attack_kind3_phase3(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        fighter->attack_kind = 0;
        pl_end_action_choose_state(fighter);
    }
}

/* Rouge power attack 3: phase dispatcher */
void pl_rouge_attack_kind3(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_rouge_attack_kind3_phase0(fighter);
        break;
    case 1:
        pl_rouge_attack_kind3_phase1(fighter);
        break;
    case 2:
        pl_rouge_attack_kind3_phase2(fighter);
        break;
    default:
        pl_rouge_attack_kind3_phase3(fighter);
        break;
    }
}
