/* @unit 0c07b3cc-0c07c1e4 @fill 00 -macsave=1 */
/* Garuda: the power attacks (state 11) dispatch and the step machines of its moves. */
#include "game/globals.h"
#include "../include/ps1_constants.h"

extern void pl_end_action_choose_state(Fighter *p);
extern int pl_angle_to_opponent(Fighter *p);
extern void pl_start_motion(Fighter *p, int bank, int motion);
extern signed char pl_step_motion(Fighter *p);
extern void pl_apply_motion_translation(Fighter *p);
extern void pl_apply_velocity(Fighter *p);
extern void pl_apply_acceleration(Fighter *p);
extern void pl_start_hit_freeze(void *, int);
extern void pl_enter_state_27_28(Fighter *p, int kind);
extern void pl_change_state(Fighter *p, int state, char sub);
extern char pl_get_hit_count_of_opponent(void *);
extern signed char pl_landed(Fighter *p, float limit);
extern void pl_spawn_hit_effect_with_se(Fighter *p);
extern void snd_play_char_voice(Fighter *p, int voice);
extern void fx_spawn_garuda_debris(GameObject *, char);
extern void fx_spawn_garuda_fan_shot(GameObject *, char);
extern void fx_spawn_state11_aura(Fighter *p, int kind);
extern signed char pl_try_cancel_into_special(Fighter *p, int kind);
extern void pl_garuda_attack_kind7(Fighter *p);
extern void fx_spawn_garuda_falling_shot(Fighter *, signed char);
extern void fx_spawn_garuda_spin_aura(Fighter *p, int kind);
extern void fx_spawn_garuda_hand_shot(GameObject *, char);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);

#define MOTION_FLAGS(p) (p)->motion_dirty_a = (p)->motion_dirty_b = 1
#define USE_GAUGE(p, n)                \
    if (((p)->power_gauge -= (n)) < 0) \
    (p)->power_gauge = 0
#define COS_YAW(p) math_cos_angle16(-(p)->rot.y + HEADING_BASE)
#define SIN_YAW(p) math_sin_angle16(-(p)->rot.y + HEADING_BASE)

static void garuda_move1_step0(Fighter *p);
static void garuda_move1_step1(Fighter *p);
static void garuda_move1_step2(Fighter *p);
static void garuda_move1(Fighter *p);
static void garuda_move5_step0(Fighter *p);
static void garuda_move5_step1(Fighter *p);
static void garuda_move5_step2(Fighter *p);
static void garuda_move5_step3(Fighter *p);
static void garuda_move5_step4(Fighter *p);
static void garuda_move5_step5(Fighter *p);
static void garuda_move5(Fighter *p);
static void garuda_move2_step0(Fighter *p);
static void garuda_move2_step1(Fighter *p);
static void garuda_move2_step2(Fighter *p);
static void garuda_move2_step3(Fighter *p);
static void garuda_move2_step4(Fighter *p);
static void garuda_move2_step5(Fighter *p);
static void garuda_move2(Fighter *p);
static void garuda_move4_step0(Fighter *p);
static void garuda_move4_step1(Fighter *p);
static void garuda_move4_step2(Fighter *p);
static void garuda_move4_step3(Fighter *p);
static void garuda_move4_step4(Fighter *p);
static void garuda_move4(Fighter *p);
static void garuda_move6_step0(Fighter *p);
static void garuda_move6_step1(Fighter *p);
static void garuda_move6_step2(Fighter *p);
static void garuda_move6_step3(Fighter *p);
static void garuda_move6_step4(Fighter *p);
static void garuda_move6_step5(Fighter *p);
static void garuda_move6(Fighter *p);
static void garuda_move8_step0(Fighter *p);
static void garuda_move8(Fighter *p);
static void garuda_move3_step0(Fighter *p);
static void garuda_move3_step1(Fighter *p);
static void garuda_move3_step2(Fighter *p);
static void garuda_move3(Fighter *p);

/* Garuda power form attacks: dispatches by attack kind */
void pl_garuda_attack_dispatch(Fighter *fighter)
{
    switch (fighter->attack_kind) {
    case POWER_ATTACK_GROUND_X:
        garuda_move1(fighter);
        break;
    case POWER_ATTACK_GROUND_Y:
        garuda_move2(fighter);
        break;
    case POWER_ATTACK_AIR_X:
        garuda_move3(fighter);
        break;
    case POWER_ATTACK_AIR_Y:
        garuda_move4(fighter);
        break;
    case POWER_CHORD_GROUND_X:
        garuda_move5(fighter);
        break;
    case POWER_CHORD_GROUND_Y:
        garuda_move6(fighter);
        break;
    case POWER_CHORD_AIR_X:
        pl_garuda_attack_kind7(fighter);
        break;
    case POWER_CHORD_AIR_Y:
        garuda_move8(fighter);
        break;
    }
}

/* Spends 360 gauge and turns to the opponent. */
static void garuda_move1_step0(Fighter *fighter)
{
    fighter->step2++;
    fighter->vel.x = fighter->vel.y = fighter->vel.z = 0.0f;
    fighter->acc.x = fighter->acc.y = fighter->acc.z = 0.0f;
    fighter->ground_mode = GROUND_STAND;
    pl_start_motion(fighter, MOT_BANK_ATTACK, 96);
    MOTION_FLAGS(fighter);
    USE_GAUGE(fighter, 360.0f);
    fighter->rot.y = pl_angle_to_opponent(fighter);
    fighter->timer = 17;
    fx_spawn_garuda_debris((GameObject *)fighter, 0);
}

/* Three shots in a fan after 17 frames. */
static void garuda_move1_step1(Fighter *fighter)
{
    if (--fighter->timer == 0) {
        fx_spawn_garuda_fan_shot((GameObject *)fighter, 0);
        fx_spawn_garuda_fan_shot((GameObject *)fighter, 1);
        fx_spawn_garuda_fan_shot((GameObject *)fighter, 2);
        snd_play_char_voice(fighter, 24);
        snd_play_char_voice(fighter, 49);
    }
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags) {
        fighter->step2++;
    }
}

/* Ends the attack. */
static void garuda_move1_step2(Fighter *fighter)
{
    fighter->attack_kind = 0;
    pl_end_action_choose_state(fighter);
}

/* Power attack 1, a fan of three shots from the ground. */
static void garuda_move1(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        garuda_move1_step0(fighter);
        break;
    case 1:
        garuda_move1_step1(fighter);
        break;
    case 2:
        garuda_move1_step2(fighter);
        break;
    }
}

/* Starts the cast with a glow around the body. */
static void garuda_move5_step0(Fighter *fighter)
{
    fighter->step2++;
    fighter->vel.x = fighter->vel.y = fighter->vel.z = 0.0f;
    fighter->acc.x = fighter->acc.y = fighter->acc.z = 0.0f;
    fighter->ground_mode = GROUND_STAND;
    pl_start_motion(fighter, MOT_BANK_ATTACK, 98);
    MOTION_FLAGS(fighter);
    fighter->rot.y = pl_angle_to_opponent(fighter);
    fx_spawn_garuda_debris((GameObject *)fighter, 1);
    fx_spawn_garuda_hand_shot((GameObject *)fighter, 0);
    fx_spawn_state11_aura(fighter, 0);
    fighter->timer = 64;
    fighter->count_a = 10;
    fighter->count_b = 60;
}

/* Meant as a wait of 10 frames, but the test is the wrong way round: it goes on at once. */
static void garuda_move5_step1(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (--fighter->count_a != 0) {
        fighter->step2++;
    }
}

/* Both fighters freeze after 60 frames; right after that ten shots rain down. */
static void garuda_move5_step2(Fighter *fighter)
{
    int i;

    if (--fighter->count_b == 0) {
        pl_start_hit_freeze(fighter, 0);
        snd_play_char_voice(fighter, 29);
    }
    if (--fighter->timer == 0) {
        for (i = 0; i < 10; i++) {
            fx_spawn_garuda_falling_shot(fighter, i);
        }
        snd_play_char_voice(fighter, 49);
    }
    pl_apply_motion_translation(fighter);
    if (pl_step_motion(fighter)) {
        fighter->timer = 30;
        fighter->step2++;
    }
}

/* Holds the pose for 30 frames. */
static void garuda_move5_step3(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (--fighter->timer == 0) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 105);
        fighter->step2++;
    }
}

/* Closing motion. */
static void garuda_move5_step4(Fighter *fighter)
{
    pl_apply_motion_translation(fighter);
    if (pl_step_motion(fighter)) {
        fighter->step2++;
    }
}

/* Ends the attack. */
static void garuda_move5_step5(Fighter *fighter)
{
    fighter->attack_kind = 0;
    pl_end_action_choose_state(fighter);
}

/* Power attack 5, a rain of ten shots, cast on the ground. */
static void garuda_move5(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        garuda_move5_step0(fighter);
        break;
    case 1:
        garuda_move5_step1(fighter);
        break;
    case 2:
        garuda_move5_step2(fighter);
        break;
    case 3:
        garuda_move5_step3(fighter);
        break;
    case 4:
        garuda_move5_step4(fighter);
        break;
    case 5:
        garuda_move5_step5(fighter);
        break;
    }
}

/* Spends 480 gauge and turns to the opponent. work_d counts the parts of the attack. */
static void garuda_move2_step0(Fighter *fighter)
{
    fighter->vel.x = fighter->vel.z = fighter->vel.y = 0.0f;
    fighter->acc.x = fighter->acc.z = fighter->acc.y = 0.0f;
    fighter->ground_mode = GROUND_STAND;
    fighter->rot.y = pl_angle_to_opponent(fighter);
    pl_start_motion(fighter, MOT_BANK_ATTACK, 107);
    MOTION_FLAGS(fighter);
    USE_GAUGE(fighter, 480.0f);
    fx_spawn_garuda_spin_aura(fighter, 0);
    fighter->work_d = (fighter->work_d, 0);
    fighter->step2++;
}

/* End of the wind-up: takes off forward and up. */
static void garuda_move2_step1(Fighter *fighter)
{
    pl_apply_motion_translation(fighter);
    if (pl_step_motion(fighter)) {
        fighter->ground_mode = GROUND_AIR;
        pl_start_motion(fighter, MOT_BANK_ATTACK, 108);
        snd_play_char_voice(fighter, 25);
        fighter->vel.x = COS_YAW(fighter) * 30.0f;
        fighter->vel.y = 40.0f;
        fighter->acc.y = -2.0f;
        fighter->vel.z = SIN_YAW(fighter) * 30.0f;
        fighter->timer = 12;
        fighter->step2++;
        fighter->work_d++;
    }
}

/* After 12 frames of flight only a slow drift is left. */
static void garuda_move2_step2(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (--fighter->timer == 0) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 109);
        fighter->vel.x = COS_YAW(fighter) * 5.0f;
        fighter->vel.y = 1.0f;
        fighter->acc.y = 0.0f;
        fighter->vel.z = SIN_YAW(fighter) * 5.0f;
        fighter->step2++;
        fighter->work_d++;
    }
}

/* Drifts to the end of the motion, then starts to fall. */
static void garuda_move2_step3(Fighter *fighter)
{
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (pl_step_motion(fighter)) {
        fighter->vel.x = COS_YAW(fighter) * 3.0f;
        fighter->vel.z = SIN_YAW(fighter) * 3.0f;
        fighter->vel.y = -3.0f;
        fighter->acc.y = -1.0f;
        fighter->step2++;
    }
}

/* Falls and lands. Can turn into another power attack on the way. */
static void garuda_move2_step4(Fighter *fighter)
{
    if (!pl_try_cancel_into_special(fighter, 0)) {
        pl_step_motion(fighter);
        pl_apply_velocity(fighter);
        pl_apply_acceleration(fighter);
        if (fighter->vel.y < 0.0f && pl_landed(fighter, 0.0f)) {
            pl_spawn_hit_effect_with_se(fighter);
            fighter->vel.y = 0.0f;
            fighter->acc.y = 0.0f;
            fighter->ground_mode = GROUND_STAND;
            fighter->step2++;
        }
    }
}

/* Ends the attack in the landing state. */
static void garuda_move2_step5(Fighter *fighter)
{
    fighter->attack_kind = 0;
    pl_change_state(fighter, PL_STATE_LAND, 0);
}

/* Power attack 2, the spinning flight upward from the ground. */
static void garuda_move2(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        garuda_move2_step0(fighter);
        break;
    case 1:
        garuda_move2_step1(fighter);
        break;
    case 2:
        garuda_move2_step2(fighter);
        break;
    case 3:
        garuda_move2_step3(fighter);
        break;
    case 4:
        garuda_move2_step4(fighter);
        break;
    case 5:
        garuda_move2_step5(fighter);
        break;
    }
}

/* Spends 480 gauge and turns to the opponent. */
static void garuda_move4_step0(Fighter *fighter)
{
    fighter->vel.x = fighter->vel.z = fighter->vel.y = 0.0f;
    fighter->acc.x = fighter->acc.z = fighter->acc.y = 0.0f;
    fighter->ground_mode = GROUND_AIR;
    fighter->rot.y = pl_angle_to_opponent(fighter);
    pl_start_motion(fighter, MOT_BANK_ATTACK, 110);
    MOTION_FLAGS(fighter);
    USE_GAUGE(fighter, 480.0f);
    fx_spawn_garuda_spin_aura(fighter, 0);
    fighter->work_d = 0;
    fighter->step2++;
}

/* End of the wind-up: dives forward at 45 degrees. */
static void garuda_move4_step1(Fighter *fighter)
{
    pl_apply_motion_translation(fighter);
    if (pl_step_motion(fighter)) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 111);
        snd_play_char_voice(fighter, 25);
        fighter->vel.x = COS_YAW(fighter) * 20.0f;
        fighter->vel.y = -20.0f;
        fighter->acc.y = -0.0f;
        fighter->vel.z = SIN_YAW(fighter) * 20.0f;
        fighter->step2++;
        fighter->work_d++;
    }
}

/* Dives until the ground. */
static void garuda_move4_step2(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (fighter->vel.y < 0.0f && pl_landed(fighter, 0.0f)) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 112);
        fighter->vel.x = fighter->vel.y = fighter->vel.z = 0.0f;
        fighter->acc.x = fighter->acc.y = fighter->acc.z = 0.0f;
        fighter->ground_mode = GROUND_STAND;
        fighter->step2++;
        fighter->work_d++;
    }
}

/* Recovers. Can turn into another power attack. */
static void garuda_move4_step3(Fighter *fighter)
{
    if (!pl_try_cancel_into_special(fighter, 0)) {
        pl_apply_motion_translation(fighter);
        if (pl_step_motion(fighter)) {
            fighter->step2++;
        }
    }
}

/* Ends the attack. */
static void garuda_move4_step4(Fighter *fighter)
{
    fighter->attack_kind = 0;
    pl_end_action_choose_state(fighter);
}

/* Power attack 4, the spinning dive from the air. */
static void garuda_move4(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        garuda_move4_step0(fighter);
        break;
    case 1:
        garuda_move4_step1(fighter);
        break;
    case 2:
        garuda_move4_step2(fighter);
        break;
    case 3:
        garuda_move4_step3(fighter);
        break;
    case 4:
        garuda_move4_step4(fighter);
        break;
    }
}

/* Turns to the opponent. */
static void garuda_move6_step0(Fighter *fighter)
{
    fighter->vel.x = fighter->vel.z = fighter->vel.y = 0.0f;
    fighter->acc.x = fighter->acc.z = fighter->acc.y = 0.0f;
    fighter->ground_mode = GROUND_STAND;
    fighter->rot.y = pl_angle_to_opponent(fighter);
    pl_start_motion(fighter, MOT_BANK_ATTACK, 101);
    MOTION_FLAGS(fighter);
    fx_spawn_garuda_spin_aura(fighter, 1);
    fighter->work_d = 0;
    fighter->timer = 10;
    fighter->step2++;
}

/* Both fighters freeze, then Garuda takes off forward and up. */
static void garuda_move6_step1(Fighter *fighter)
{
    pl_apply_motion_translation(fighter);
    if (pl_step_motion(fighter)) {
        pl_start_hit_freeze(fighter, 0);
        fighter->ground_mode = GROUND_AIR;
        pl_start_motion(fighter, MOT_BANK_ATTACK, 113);
        snd_play_char_voice(fighter, 25);
        fighter->vel.x = COS_YAW(fighter) * 30.0f;
        fighter->vel.y = 40.0f;
        fighter->acc.y = -1.0f;
        fighter->vel.z = SIN_YAW(fighter) * 30.0f;
        fighter->timer = 15;
        fighter->step2++;
        fighter->work_d++;
    }
}

/* The first hit in flight turns into throw 5, except against the final boss. After 15 frames without one only a
   slow drift is left. */
static void garuda_move6_step2(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (fighter->opponent->chara != CHARA_VALGAS_BOSS &&
        pl_get_hit_count_of_opponent(fighter) == 1) {
        fighter->throw_kind = THROW_KIND_MOVE;
        pl_enter_state_27_28(fighter, 5);
        return;
    }
    if (--fighter->timer == 0) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 102);
        fighter->vel.x = COS_YAW(fighter) * 5.0f;
        fighter->vel.y = 1.0f;
        fighter->acc.y = 0.0f;
        fighter->vel.z = SIN_YAW(fighter) * 5.0f;
        fighter->step2++;
        fighter->work_d++;
    }
}

/* Drifts to the end of the motion, then starts to fall. */
static void garuda_move6_step3(Fighter *fighter)
{
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (pl_step_motion(fighter)) {
        fighter->vel.x = COS_YAW(fighter) * 3.0f;
        fighter->vel.z = SIN_YAW(fighter) * 3.0f;
        fighter->vel.y = -5.0f;
        fighter->acc.y = -1.0f;
        fighter->step2++;
    }
}

/* Falls and lands. */
static void garuda_move6_step4(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (fighter->vel.y < 0.0f && pl_landed(fighter, 0.0f)) {
        pl_spawn_hit_effect_with_se(fighter);
        fighter->vel.y = 0.0f;
        fighter->acc.y = 0.0f;
        fighter->ground_mode = GROUND_STAND;
        fighter->step2++;
    }
}

/* Ends the attack in the landing state. */
static void garuda_move6_step5(Fighter *fighter)
{
    fighter->attack_kind = 0;
    pl_change_state(fighter, PL_STATE_LAND, 0);
}

/* Power attack 6: the flight of attack 2, but a hit carries the opponent away. */
static void garuda_move6(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        garuda_move6_step0(fighter);
        break;
    case 1:
        garuda_move6_step1(fighter);
        break;
    case 2:
        garuda_move6_step2(fighter);
        break;
    case 3:
        garuda_move6_step3(fighter);
        break;
    case 4:
        garuda_move6_step4(fighter);
        break;
    case 5:
        garuda_move6_step5(fighter);
        break;
    }
}

/* Starts in the air and turns to the opponent. */
static void garuda_move8_step0(Fighter *fighter)
{
    fighter->ground_mode = GROUND_AIR;
    pl_start_motion(fighter, MOT_BANK_ATTACK, 103);
    MOTION_FLAGS(fighter);
    fighter->rot.y = pl_angle_to_opponent(fighter);
    fighter->vel.x = fighter->vel.z = fighter->vel.y = 0.0f;
    fighter->acc.x = fighter->acc.z = fighter->acc.y = 0.0f;
    fx_spawn_garuda_spin_aura(fighter, 1);
    fighter->work_d = 0;
    fighter->timer = 10;
    fighter->step2++;
}

/* Power attack 8: attack 6 started in the air. Only the first phase differs. */
static void garuda_move8(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        garuda_move8_step0(fighter);
        break;
    case 1:
        garuda_move6_step1(fighter);
        break;
    case 2:
        garuda_move6_step2(fighter);
        break;
    case 3:
        garuda_move6_step3(fighter);
        break;
    case 4:
        garuda_move6_step4(fighter);
        break;
    case 5:
        garuda_move6_step5(fighter);
        break;
    }
}

/* Stops in the air, spends 360 gauge and turns to the opponent. */
static void garuda_move3_step0(Fighter *fighter)
{
    fighter->step2++;
    fighter->vel.x = fighter->vel.y = fighter->vel.z = 0.0f;
    fighter->acc.x = fighter->acc.y = fighter->acc.z = 0.0f;
    fighter->ground_mode = GROUND_AIR;
    pl_start_motion(fighter, MOT_BANK_ATTACK, 97);
    MOTION_FLAGS(fighter);
    USE_GAUGE(fighter, 360.0f);
    fighter->rot.y = pl_angle_to_opponent(fighter);
    fighter->timer = 16;
    fx_spawn_garuda_debris((GameObject *)fighter, 0);
}

/* Three shots in a fan after 16 frames, then the fall. */
static void garuda_move3_step1(Fighter *fighter)
{
    if (--fighter->timer == 0) {
        fx_spawn_garuda_fan_shot((GameObject *)fighter, 0);
        fx_spawn_garuda_fan_shot((GameObject *)fighter, 1);
        fx_spawn_garuda_fan_shot((GameObject *)fighter, 2);
        snd_play_char_voice(fighter, 24);
        snd_play_char_voice(fighter, 49);
    }
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags) {
        fighter->vel.y = -1.0f;
        fighter->acc.y = -1.1999999f;
        fighter->step2++;
    }
}

/* Falls and lands. */
static void garuda_move3_step2(Fighter *fighter)
{
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (fighter->vel.y < 0.0f && pl_landed(fighter, 0.0f)) {
        pl_spawn_hit_effect_with_se(fighter);
        fighter->vel.y = 0.0f;
        fighter->acc.y = 0.0f;
        fighter->ground_mode = GROUND_STAND;
        fighter->attack_kind = 0;
        pl_change_state(fighter, PL_STATE_LAND, 0);
    }
}

/* Power attack 3, a fan of three shots from the air. */
static void garuda_move3(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        garuda_move3_step0(fighter);
        break;
    case 1:
        garuda_move3_step1(fighter);
        break;
    case 2:
        garuda_move3_step2(fighter);
        break;
    }
}
