/* @unit 0c081bd8-0c0830b4 -extra=a=400 */
/* Rouge: power attacks 2 and 4 to 8 (flaming dashes, eight-way burst, spin grab, hover), the result pose (state 21)
   and the entrance (state 22). */

#define OWN_g_cam_yaw16
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern int g_cam_yaw16;
extern signed char hit_calc_step_up_height(Fighter *, float, float *);
extern void fx_spawn_30(Fighter *, int);
extern void fx_spawn_rouge_joint_flame_set(Fighter *, int);

#define RANDOM(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))
#define FABS(v) ((v) < 0.0f ? -(v) : (v))

/* Rouge power attack 2, phase 0: spends gauge and starts the flaming dash */
void pl_rouge_attack_kind2_phase0(Fighter *fighter)
{
    int i;
    Vec3 pos;
    fighter->step++;
    if ((fighter->power_gauge -= 240.0f) < 0)
        fighter->power_gauge = 0;
    fighter->rot.y = pl_angle_to_opponent(fighter);
    fighter->vel.x = math_sin_angle16(fighter->rot.y) * 17.0f;
    fighter->vel.z = math_cos_angle16(fighter->rot.y) * 17.0f;
    fighter->acc.x = fighter->acc.z = 0.0f;
    fighter->pos.y += 100.0f;
    fighter->vel.y = -10.0f;
    fighter->acc.y = 1.0f;
    fighter->ground_mode = GROUND_STAND;
    pl_start_motion(fighter, MOT_BANK_ATTACK, 100);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    snd_play_char_voice(fighter, 25);
    snd_play_char_voice(fighter, 53);
    fx_spawn_rouge_aura((GameObject *)fighter, 0);
    for (i = 0; i < 4; i++) {
        pos = fighter->pos;
        pos.x += RANDOM(50);
        pos.z += RANDOM(50);
        fx_spawn_with_params(&pos, 1.0f, 1.0f, 1.0f, 4.0f);
    }
    fighter->timer = 30;
    fighter->count_a = 0;
    obj_set_record_char((GameObject *)fighter, 115);
}

/* Rouge power attack 2, phase 1: dash with up to three hits */
void pl_rouge_attack_kind2_phase1(Fighter *fighter)
{
    int i;
    Vec3 pos;
    pl_apply_acceleration(fighter);
    pl_apply_velocity(fighter);
    pl_step_motion(fighter);
    if (fighter->vel.y > 20.0f)
        fighter->acc.y = 0.0f;
    if (fighter->hit_count && fighter->count_a < 3) {
        fighter->count_a++;
        if (fighter->count_a >= 2)
            obj_set_record_char((GameObject *)fighter, 122);
        else
            obj_set_record_char((GameObject *)fighter, 115);
    }
    if (--fighter->timer == 0 || fighter->count_a >= 3 || fighter->nwalls) {
        fighter->step++;
        pl_start_motion(fighter, MOT_BANK_ATTACK, 101);
        fighter->rot.x = 0;
        fighter->vel.x = -(math_sin_angle16(fighter->rot.y) * 5.0f);
        fighter->vel.z = -(math_cos_angle16(fighter->rot.y) * 5.0f);
        fighter->acc.x = fighter->acc.z = 0.0f;
        fighter->vel.y = 15.0f;
        fighter->acc.y = -1.0f;
        for (i = 0; i < 4; i++) {
            pos = fighter->pos;
            pos.x += RANDOM(50);
            pos.z += RANDOM(50);
            fx_spawn_with_params(&pos, 1.0f, 1.0f, 1.0f, 4.0f);
        }
    }
}

/* Rouge power attack 2, phase 2: falls and lands */
void pl_rouge_attack_kind2_phase2(Fighter *fighter)
{
    pl_apply_acceleration(fighter);
    pl_apply_velocity(fighter);
    pl_step_motion(fighter);
    if (fighter->vel.y < 0.0f && pl_landed(fighter, 0.0f)) {
        fighter->step++;
        pl_start_motion(fighter, MOT_BANK_BASIC, MOT_LAND);
    }
}

/* Rouge power attack 2, phase 3: ends the action */
void pl_rouge_attack_kind2_phase3(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        fighter->attack_kind = 0;
        pl_end_action_choose_state(fighter);
    }
}

/* Rouge power attack 2: phase dispatcher */
void pl_rouge_attack_kind2(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_rouge_attack_kind2_phase0(fighter);
        break;
    case 1:
        pl_rouge_attack_kind2_phase1(fighter);
        break;
    case 2:
        pl_rouge_attack_kind2_phase2(fighter);
        break;
    case 3:
        pl_rouge_attack_kind2_phase3(fighter);
        break;
    }
}

/* Rouge power attack 4, phase 0: spends gauge and starts the air dash */
void pl_rouge_attack_kind4_phase0(Fighter *fighter)
{
    int i;
    Vec3 pos;
    fighter->step++;
    if ((fighter->power_gauge -= 240.0f) < 0)
        fighter->power_gauge = 0;
    fighter->rot.y = pl_angle_to_opponent(fighter);
    fighter->rot.x += 0x1555;
    fighter->vel.x = math_sin_angle16(fighter->rot.y) * 17.0f;
    fighter->vel.z = math_cos_angle16(fighter->rot.y) * 17.0f;
    fighter->acc.z = 0.0f;
    fighter->acc.x = 0.0f;
    fighter->vel.y = 0.0f;
    fighter->acc.y = -0.5f;
    fighter->ground_mode = GROUND_AIR;
    pl_start_motion(fighter, MOT_BANK_ATTACK, 102);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    snd_play_char_voice(fighter, 25);
    snd_play_char_voice(fighter, 53);
    fx_spawn_rouge_aura((GameObject *)fighter, 1);
    for (i = 0; i < 4; i++) {
        pos = fighter->pos;
        pos.x += RANDOM(50);
        pos.z += RANDOM(50);
        fx_spawn_with_params(&pos, 1.0f, 1.0f, 1.0f, 4.0f);
    }
    fighter->timer = 30;
    fighter->count_a = 0;
    obj_set_record_char((GameObject *)fighter, 116);
}

/* Rouge power attack 4, phase 1: dash with up to three hits */
void pl_rouge_attack_kind4_phase1(Fighter *fighter)
{
    int i;
    Vec3 pos;
    pl_apply_acceleration(fighter);
    pl_apply_velocity(fighter);
    pl_step_motion(fighter);
    if (fighter->hit_count && fighter->count_a < 3) {
        fighter->count_a++;
        if (fighter->count_a >= 2)
            obj_set_record_char((GameObject *)fighter, 123);
        else
            obj_set_record_char((GameObject *)fighter, 116);
    }
    if (fighter->count_a >= 3 || fighter->nwalls) {
        fighter->step++;
        pl_start_motion(fighter, MOT_BANK_ATTACK, 101);
        fighter->rot.x = 0;
        fighter->vel.x = -(math_sin_angle16(fighter->rot.y) * 5.0f);
        fighter->vel.z = -(math_cos_angle16(fighter->rot.y) * 5.0f);
        fighter->acc.x = fighter->acc.z = 0.0f;
        fighter->vel.y = 15.0f;
        fighter->acc.y = -1.0f;
        for (i = 0; i < 4; i++) {
            pos = fighter->pos;
            pos.x += RANDOM(50);
            pos.z += RANDOM(50);
            fx_spawn_with_params(&pos, 1.0f, 1.0f, 1.0f, 4.0f);
        }
    }
}

/* Rouge power attack 4, phase 2: falls and lands */
void pl_rouge_attack_kind4_phase2(Fighter *fighter)
{
    pl_apply_acceleration(fighter);
    pl_apply_velocity(fighter);
    pl_step_motion(fighter);
    if (fighter->vel.y < 0.0f && pl_landed(fighter, 0.0f)) {
        fighter->step++;
        pl_start_motion(fighter, MOT_BANK_BASIC, MOT_LAND);
    }
}

/* Rouge power attack 4, phase 3: ends the action */
void pl_rouge_attack_kind4_phase3(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        fighter->attack_kind = 0;
        pl_end_action_choose_state(fighter);
    }
}

/* Rouge power attack 4: phase dispatcher */
void pl_rouge_attack_kind4(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_rouge_attack_kind4_phase0(fighter);
        break;
    case 1:
        pl_rouge_attack_kind4_phase1(fighter);
        break;
    case 2:
        pl_rouge_attack_kind4_phase2(fighter);
        break;
    case 3:
        pl_rouge_attack_kind4_phase3(fighter);
        break;
    }
}

/* Rouge power attack 5, phase 0: stops and starts the cast */
void pl_rouge_attack_kind5_phase0(Fighter *fighter)
{
    fighter->step++;
    fighter->vel.z = 0.0f;
    fighter->vel.x = 0.0f;
    fighter->acc.z = 0.0f;
    fighter->acc.x = 0.0f;
    fighter->vel.y = 0.0f;
    fighter->ground_mode = GROUND_STAND;
    pl_start_motion(fighter, MOT_BANK_ATTACK, 105);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    snd_play_char_voice(fighter, 28);
    fighter->timer = 0;
}

/* Rouge power attack 5, phase 1: spawns the eight-way burst and ends */
void pl_rouge_attack_kind5_phase1(Fighter *fighter)
{
    fighter->timer++;
    if (fighter->timer == 31) {
        fx29_spawn_burst8((GameObject *)fighter, 0);
        snd_play_char_voice(fighter, 54);
    }
    if (fighter->timer == 19)
        snd_play_char_voice(fighter, 27);
    if (fighter->timer == 18)
        pl_start_hit_freeze(fighter, 0);
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->timer > 80) {
        fighter->attack_kind = 0;
        pl_end_action_choose_state(fighter);
    }
}

/* Rouge power attack 5: phase dispatcher */
void pl_rouge_attack_kind5(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_rouge_attack_kind5_phase0(fighter);
        break;
    case 1:
        pl_rouge_attack_kind5_phase1(fighter);
        break;
    }
}

/* Rouge power attack 6, phase 0: stops and starts */
void pl_rouge_attack_kind6_phase0(Fighter *fighter)
{
    fighter->step++;
    fighter->step2 = 0;
    fighter->vel.y = 0.0f;
    fighter->vel.z = 0.0f;
    fighter->vel.x = 0.0f;
    fighter->acc.y = 0.0f;
    fighter->acc.z = 0.0f;
    fighter->acc.x = 0.0f;
    fighter->ground_mode = GROUND_STAND;
    pl_start_motion(fighter, MOT_BANK_ATTACK, 103);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    snd_play_char_voice(fighter, 27);
    fighter->timer = 0;
    fighter->hit_count = 0;
}

/* Rouge power attack 6, phase 1: spins while moved by the stick */
void pl_rouge_attack_kind6_phase1(Fighter *fighter)
{
    int angle;
    fighter->timer++;
    pl_step_motion(fighter);
    switch (fighter->step2) {
    case 0:
        if (fighter->timer == 5) {
            pl_start_hit_freeze(fighter, 0);
            fighter->step2++;
        }
        break;
    default:
        if (fighter->timer == 8)
            snd_play_char_voice(fighter, 52);
        fighter->rot.y += 0x888;
        fighter->rot.y &= ANGLE_MASK;
        pl_apply_velocity(fighter);
        pl_apply_acceleration(fighter);
        if (fighter->timer > 5) {
            if (fighter->timer % 8 == 0)
                fx_spawn_30(fighter, 0);
        }
        if (pl_no_ground(fighter)) {
            pl_apply_gravity(fighter);
        } else {
            if (hit_calc_step_up_height(fighter, 60.0f, &fighter->move_speed) == 2)
                fighter->pos.y += fighter->move_speed;
            if (((unsigned int)fighter->held) & BTN_DIRS) {
                angle = pl_stick_dir_angle(fighter) + g_cam_yaw16;
                fighter->vel.x = math_sin_angle16(angle) * 5.0f;
                fighter->vel.y = 0.0f;
                fighter->vel.z = math_cos_angle16(angle) * 5.0f;
            } else {
                fighter->vel.x = fighter->vel.y = fighter->vel.z = 0.0f;
            }
        }
        if (fighter->hit_count && fighter->opponent->chara != CHARA_VALGAS_BOSS) {
            fighter->step++;
            fighter->step2 = 0;
            fighter->rot.y = pl_angle_to_opponent(fighter);
            pl_start_motion(fighter, MOT_BANK_ATTACK, 107);
            snd_play_char_voice(fighter, 28);
            fighter->timer = 0;
            fx_spawn_rouge_joint_flame_set(fighter, 0);
            fighter->hit_on[1] = -1;
            fighter->opponent->hit_on[1] = -1;
        } else if (fighter->timer == 120) {
            fighter->step = 99;
            fighter->step2 = 0;
        }
    }
}

/* Rouge power attack 6, phase 2: both fighters vanish in smoke */
void pl_rouge_attack_kind6_phase2(Fighter *fighter)
{
    int i;
    Vec3 pos;
    fighter->hit_on[1] = -1;
    fighter->opponent->hit_on[1] = -1;
    pl_step_motion(fighter);
    fighter->timer++;
    if (fighter->timer == 90) {
        fighter->step++;
        fighter->step2 = 0;
    }
    if (fighter->timer >= 60) {
        fighter->visible = 0;
        fighter->opponent->visible = 0;
    }
    if (fighter->timer == 60) {
        for (i = 0; i < 4; i++) {
            pos = fighter->pos;
            pos.x += RANDOM(50);
            pos.z += RANDOM(50);
            pos.y += 100.0f;
            fx_spawn_with_params(&pos, 1.0f, 1.0f, 1.0f, 4.0f);
        }
        for (i = 0; i < 4; i++) {
            pos = fighter->opponent->pos;
            pos.x += RANDOM(50);
            pos.z += RANDOM(50);
            pos.y += 100.0f;
            fx_spawn_with_params(&pos, 1.0f, 1.0f, 1.0f, 4.0f);
        }
    }
}

/* Rouge power attack 6, phase 3: starts the throw scene */
void pl_rouge_attack_kind6_phase3(Fighter *fighter)
{
    fighter->hit_on[1] = -1;
    fighter->opponent->hit_on[1] = -1;
    fighter->throw_kind = THROW_KIND_MOVE;
    pl_enter_state_27_28(fighter, 3);
    fighter->visible = 0;
    fighter->opponent->visible = 0;
}

/* Rouge power attack 6: ends the action */
void pl_rouge_attack_kind6_end(Fighter *fighter)
{
    fighter->attack_kind = 0;
    pl_end_action_choose_state(fighter);
}

/* Rouge power attack 6: phase dispatcher */
void pl_rouge_attack_kind6(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_rouge_attack_kind6_phase0(fighter);
        break;
    case 1:
        pl_rouge_attack_kind6_phase1(fighter);
        break;
    case 2:
        pl_rouge_attack_kind6_phase2(fighter);
        break;
    case 3:
        pl_rouge_attack_kind6_phase3(fighter);
        break;
    default:
        pl_rouge_attack_kind6_end(fighter);
        break;
    }
}

/* Rouge power attack 7, phase 0: stops in the air and starts the cast */
void pl_rouge_attack_kind7_phase0(Fighter *fighter)
{
    fighter->step++;
    fighter->vel.z = 0.0f;
    fighter->vel.x = 0.0f;
    fighter->acc.z = 0.0f;
    fighter->acc.x = 0.0f;
    fighter->vel.y = 0.0f;
    fighter->ground_mode = GROUND_AIR;
    pl_start_motion(fighter, MOT_BANK_ATTACK, 106);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    snd_play_char_voice(fighter, 28);
    fighter->timer = 0;
}

/* Rouge power attack 7, phase 1: cast, then starts the fall */
void pl_rouge_attack_kind7_phase1(Fighter *fighter)
{
    pl_step_motion(fighter);
    fighter->timer++;
    if (fighter->timer == 18)
        pl_start_hit_freeze(fighter, 0);
    if (fighter->timer == 19)
        snd_play_char_voice(fighter, 27);
    if (fighter->timer == 72) {
        fighter->step++;
        fighter->vel.y = 0.0f;
        fighter->acc.y = -1.0f;
    }
}

/* Rouge power attack 7, phase 2: falls and lands */
void pl_rouge_attack_kind7_phase2(Fighter *fighter)
{
    pl_apply_acceleration(fighter);
    pl_apply_velocity(fighter);
    pl_step_motion(fighter);
    if (fighter->vel.y < 0.0f && pl_landed(fighter, 0.0f)) {
        fighter->attack_kind = 0;
        pl_end_action_choose_state(fighter);
    }
}

/* Rouge power attack 7: phase dispatcher */
void pl_rouge_attack_kind7(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_rouge_attack_kind7_phase0(fighter);
        break;
    case 1:
        pl_rouge_attack_kind7_phase1(fighter);
        break;
    case 2:
        pl_rouge_attack_kind7_phase2(fighter);
        break;
    }
}

/* Rouge power attack 8, phase 0: stops in the air and starts the cast */
void pl_rouge_attack_kind8_phase0(Fighter *fighter)
{
    fighter->step++;
    fighter->vel.z = 0.0f;
    fighter->vel.x = 0.0f;
    fighter->vel.y = 0.0f;
    fighter->acc.z = 0.0f;
    fighter->acc.x = 0.0f;
    fighter->acc.y = 0.0f;
    fighter->ground_mode = GROUND_AIR;
    pl_start_motion(fighter, MOT_BANK_ATTACK, 106);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    snd_play_char_voice(fighter, 28);
    snd_play_char_voice(fighter, 56);
    fighter->timer = 0;
}

/* Rouge power attack 8, phase 1: turns to the opponent */
void pl_rouge_attack_kind8_phase1(Fighter *fighter)
{
    Vec3 unused;
    fighter->rot.y = pl_angle_to_opponent(fighter);
    pl_step_motion(fighter);
    fighter->timer++;
    if (fighter->timer == 18) {
        fighter->step++;
        pl_start_hit_freeze(fighter, 0);
        fighter->timer = 0;
    }
}

/* Rouge power attack 8, phase 2: flies, moved by the stick */
void pl_rouge_attack_kind8_phase2(Fighter *fighter)
{
    int angle;
    Vec3 unused;
    if (fighter->vel.x > 10.0f)
        fighter->vel.x = 10.0f;
    if (fighter->vel.x < -10.0f)
        fighter->vel.x = -10.0f;
    if (fighter->vel.y > 10.0f)
        fighter->vel.y = 10.0f;
    if (fighter->vel.y < -10.0f)
        fighter->vel.y = -10.0f;
    if (fighter->vel.z > 10.0f)
        fighter->vel.z = 10.0f;
    if (fighter->vel.z < -10.0f)
        fighter->vel.z = -10.0f;
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (((unsigned int)fighter->held) & BTN_DIRS) {
        angle = pl_stick_dir_angle(fighter) + g_cam_yaw16;
        fighter->acc.x = math_sin_angle16(angle) * 1.0f;
        fighter->acc.y = 0.0f;
        fighter->acc.z = math_cos_angle16(angle) * 1.0f;
    } else {
        fighter->acc.x = 0.0f;
        fighter->acc.y = 0.0f;
        fighter->acc.z = 0.0f;
        if (FABS(fighter->vel.x) < 1.0f)
            fighter->vel.x = 0.0f;
        else if (fighter->vel.x > 0.0f)
            fighter->vel.x -= 0.5f;
        else if (fighter->vel.x < 0.0f)
            fighter->vel.x += 0.5f;
        if (FABS(fighter->vel.y) < 1.0f)
            fighter->vel.y = 0.0f;
        else if (fighter->vel.y > 0.0f)
            fighter->vel.y -= 0.5f;
        else if (fighter->vel.y < 0.0f)
            fighter->vel.y += 0.5f;
        if (FABS(fighter->vel.z) < 1.0f)
            fighter->vel.z = 0.0f;
        else if (fighter->vel.z > 0.0f)
            fighter->vel.z -= 0.5f;
        else if (fighter->vel.z < 0.0f)
            fighter->vel.z += 0.5f;
    }
    fighter->rot.y = pl_angle_to_opponent(fighter);
    fighter->timer++;
    if (fighter->timer == 180) {
        fighter->step++;
        pl_start_motion(fighter, MOT_BANK_BASIC, MOT_FALL_AFTER_MOVE);
        fighter->vel.y = 0.0f;
        fighter->acc.y = -1.0f;
    }
}

/* Rouge power attack 8, phase 3: falls and lands */
void pl_rouge_attack_kind8_phase3(Fighter *fighter)
{
    pl_apply_acceleration(fighter);
    pl_apply_velocity(fighter);
    pl_step_motion(fighter);
    if (fighter->vel.y < 0.0f && pl_landed(fighter, 0.0f)) {
        fighter->step++;
        pl_start_motion(fighter, MOT_BANK_BASIC, MOT_LAND);
    }
}

/* Rouge power attack 8, last phase: ends the action */
void pl_rouge_attack_kind8_phase4(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        fighter->attack_kind = 0;
        pl_end_action_choose_state(fighter);
    }
}

/* Rouge power attack 8: phase dispatcher */
void pl_rouge_attack_kind8(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_rouge_attack_kind8_phase0(fighter);
        break;
    case 1:
        pl_rouge_attack_kind8_phase1(fighter);
        break;
    case 2:
        pl_rouge_attack_kind8_phase2(fighter);
        break;
    case 3:
        pl_rouge_attack_kind8_phase3(fighter);
        break;
    default:
        pl_rouge_attack_kind8_phase4(fighter);
        break;
    }
}

/* Rouge power form attacks: dispatches by attack kind */
void pl_rouge_attack_dispatch(Fighter *fighter)
{
    switch (fighter->attack_kind) {
    case POWER_ATTACK_GROUND_X:
        pl_rouge_attack_kind1(fighter);
        break;
    case POWER_ATTACK_GROUND_Y:
        pl_rouge_attack_kind2(fighter);
        break;
    case POWER_ATTACK_AIR_X:
        pl_rouge_attack_kind3(fighter);
        break;
    case POWER_ATTACK_AIR_Y:
        pl_rouge_attack_kind4(fighter);
        break;
    case POWER_CHORD_GROUND_X:
        pl_rouge_attack_kind5(fighter);
        break;
    case POWER_CHORD_GROUND_Y:
        pl_rouge_attack_kind6(fighter);
        break;
    case POWER_CHORD_AIR_X:
        pl_rouge_attack_kind7(fighter);
        break;
    case POWER_CHORD_AIR_Y:
        pl_rouge_attack_kind8(fighter);
        break;
    }
}

/* Result pose. In the two winning poses Rouge floats up and down. */
void pl_rouge_state21_update(Fighter *fighter)
{
    Vec3 pos;

    switch (fighter->step) {
    case 0:
        fighter->step++;
        fighter->count_a = 0;
        switch (fighter->step2) {
        case 0:
            pl_start_motion(fighter, MOT_BANK_SCENE, MOT_RESULT_A);
            snd_play_char_voice(fighter, 19);
            fx_spawn_rouge_aura((GameObject *)fighter, 3);
            break;
        case 1:
            pl_start_motion(fighter, MOT_BANK_SCENE, MOT_RESULT_A);
            snd_play_char_voice(fighter, 20);
            fx_spawn_rouge_aura((GameObject *)fighter, 3);
            break;
        case 2:
        case 3:
            pl_start_motion(fighter, MOT_BANK_SCENE, MOT_RESULT_A_NEXT);
            break;
        }
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        break;
    case 1:
        pl_step_motion(fighter);
        pl_apply_motion_translation(fighter);
        switch (fighter->step2) {
        case 0:
        case 1:
            fighter->hit_on[2] = 1;
            fighter->pos.y += math_sin_angle16(fighter->count_a) * 5.0f;
            fighter->count_a += 0x400;
            break;
        }
        break;
    }
}

/* Rouge state 22: starts motion bank 3 with effects */
void pl_rouge_state22_phase0(Fighter *fighter)
{
    fighter->step++;
    if (fighter->step2) {
        pl_start_motion(fighter, MOT_BANK_SCENE, MOT_ENTRANCE_A);
        fx_spawn_rouge_aura((GameObject *)fighter, 2);
        snd_play_char_voice(fighter, 30);
    } else {
        pl_start_motion(fighter, MOT_BANK_SCENE, MOT_ENTRANCE_B);
        snd_play_char_voice(fighter, 0);
        fx_spawn_rouge_flame_pair(fighter);
    }
    fighter->count_a = 0;
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
}

/* Rouge state 22: waits for the end of the motion */
void pl_rouge_state22_phase1(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
        pl_timer_arm_forever(fighter);
    }
    pl_apply_motion_translation(fighter);
}

/* Entrance. */
void pl_rouge_state22_update(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_rouge_state22_phase0(fighter);
        break;
    case 1:
        pl_rouge_state22_phase1(fighter);
        break;
    }
}
