/* @unit 0c08a7d4-0c08b7d6 -extra=a=400 -macsave=1 */
/* Final boss: the attacks of attack_kind 1 to 8 and 11. Many exist twice, for the left and the right arm; the side
   on which the opponent stands decides. */
#define OWN_pl_start_motion
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    char p0[0x6C];
    Vec3 v;
    char p78[0x108 - 0x78];
} Bone;
typedef struct Pl Pl;
struct Pl {
    char p0[3];
    signed char slot;
    char p4[0xA - 4];
    signed char step;
    char pb[0x1C - 0xB];
    Pl *opponent;
    Vec3 pos;
    char p2c[4];
    int ang;
    char p34[0xEC - 0x34];
    short timer;
    short count_a;
    short count_b;
    short count_c;
    char pf4[0x300 - 0xF4];
    Joint body[2][20];
    Bone face[2][20];
    Joint m47c0;
    char p4870[0x719E - 0x4870];
    unsigned short motion_frame;
    char p71a0[0x71A8 - 0x71A0];
    signed char motion_dirty_a;
    signed char motion_dirty_b;
    signed char key_flags;
    char p71ab[0x71F1 - 0x71AB];
    signed char power_form;
    char p71f2[0x7223 - 0x71F2];
    signed char attack_kind;
    char p7224[0x7244 - 0x7224];
    int aim_pitch;
};
int pl_boss_calc_opponent_side(Pl *pl);
extern void pl_start_motion(Pl *p, int kind, unsigned char id);
extern void fx_spawn_boss_shot(Pl *p, int n);
extern void pl_boss_attack9(Pl *p);
extern void pl_boss_attack10(Pl *p);
void pl_boss_lunge_phase0(Pl *p);
void pl_boss_lunge_phase1(Pl *p);
void pl_boss_lunge_phase2(Pl *p);
void pl_boss_lunge(Pl *p);
void pl_boss_shot_barrage_phase0(Pl *p);
void pl_boss_shot_barrage_phase1(Pl *p);
void pl_boss_shot_barrage_phase2(Pl *p);
void pl_boss_shot_barrage_phase3(Pl *p);
void pl_boss_shot_barrage_phase4(Pl *p);
void pl_boss_shot_barrage(Pl *p);
void pl_boss_ground_slam_phase0(Pl *p);
void pl_boss_ground_slam_phase1(Pl *p);
void pl_boss_ground_slam_phase2(Pl *p);
void pl_boss_ground_slam_phase3(Pl *p);
void pl_boss_ground_slam(Pl *p);
void pl_boss_swing_a_phase0(Pl *p);
void pl_boss_swing_a_phase1(Pl *p);
void pl_boss_swing_a_phase2(Pl *p);
void pl_boss_swing_a_phase3(Pl *p);
void pl_boss_swing_a(Pl *p);
void pl_boss_swing_b_phase0(Pl *p);
void pl_boss_swing_b_phase1(Pl *p);
void pl_boss_swing_b_phase2(Pl *p);
void pl_boss_swing_b_phase3(Pl *p);
void pl_boss_swing_b(Pl *p);
void pl_boss_target_beam_phase0(Pl *p);
void pl_boss_target_beam_phase1(Pl *p);
void pl_boss_target_beam_phase2(Pl *p);
void pl_boss_target_beam_phase3(Pl *p);
void pl_boss_target_beam_phase4(Pl *p);
void pl_boss_target_beam_phase5(Pl *p);
void pl_boss_target_beam(Pl *p);
void pl_boss_six_shots_phase0(Pl *p);
void pl_boss_six_shots_phase1(Pl *p);
void pl_boss_six_shots_phase2(Pl *p);
void pl_boss_six_shots(Pl *p);
void pl_boss_slant_beam_phase0(Pl *p);
void pl_boss_slant_beam_phase1(Pl *p);
void pl_boss_slant_beam_phase2(Pl *p);
void pl_boss_slant_beam(Pl *p);

/* Sound and dust under one foot of the walking boss */
void pl_boss_spawn_footstep_fx(Pl *fighter, signed char flag)
{
    Vec3 pos;
    int idx;

    idx = 8;
    if (flag)
        idx = 12;
    snd_play_floor_impact_se(fighter->slot, 2);
    pos.x = 0.0f;
    pos.y = 50.0f;
    pos.z = 0.0f;
    math_mat_transform_point(&pos, &fighter->body[fighter->power_form][idx]);
    pos.y = 0.0f;
    fx_spawn_ground_burst(&pos, 2);
}

/* Returns the side of the opponent for the choice of the grab */
int pl_boss_get_grab_side(Pl *fighter)
{
    return pl_boss_calc_opponent_side(fighter);
}

/* Tests on which side of the boss the opponent stands */
int pl_boss_calc_opponent_side(Pl *fighter)
{
    Vec3 to_opponent;
    int angle;

    math_vec3_sub(&to_opponent, &fighter->opponent->pos, &fighter->pos);
    if (to_opponent.z == 0.0f)
        to_opponent.z = 0.0001f;
    angle = math_atan_angle16(to_opponent.x / to_opponent.z);
    if (to_opponent.z < 0.0f)
        angle += ANGLE_180;
    angle = (unsigned short)(angle - fighter->ang);
    if (angle >= ANGLE_180)
        return 0;
    return 1;
}

/* Angle from the facing of the boss to the opponent. */
int pl_rel_angle_to_linked(Pl *fighter)
{
    Vec3 to_opponent;
    int angle;

    math_vec3_sub(&to_opponent, &fighter->opponent->pos, &fighter->pos);
    if (to_opponent.z == 0.0f)
        to_opponent.z = 0.0001f;
    angle = math_atan_angle16(to_opponent.x / to_opponent.z);
    if (to_opponent.z < 0.0f)
        angle += ANGLE_180;
    angle = (unsigned short)(angle - fighter->ang);
    return angle;
}

/* Tests if the opponent is within 500 units and 45 degrees ahead */
int pl_boss_is_opponent_close_ahead(Pl *fighter)
{
    Vec3 to_opponent;
    int angle;

    math_vec3_sub(&to_opponent, &fighter->opponent->pos, &fighter->pos);
    to_opponent.y = 0.0f;
    if (math_vec3_length(&to_opponent) < 500.0f) {
        if (to_opponent.z == 0.0f)
            to_opponent.z = 0.00001f;
        angle = math_atan_angle16(to_opponent.x / to_opponent.z);
        if (to_opponent.z < 0.0f)
            angle += ANGLE_180;
        angle = (unsigned short)(angle - fighter->ang);
        angle += ANGLE_45;
        angle = (unsigned short)angle;
        if (angle <= ANGLE_90)
            return 1;
    }
    return 0;
}

/* Boss attacks: dispatches by attack kind */
void pl_boss_attack_dispatch(Pl *fighter)
{
    switch (fighter->attack_kind) {
    case 1:
        pl_boss_lunge(fighter);
        break;
    case 2:
        pl_boss_shot_barrage(fighter);
        break;
    case 3:
        pl_boss_ground_slam(fighter);
        break;
    case 4:
        pl_boss_swing_a(fighter);
        break;
    case 5:
        pl_boss_swing_b(fighter);
        break;
    case 7:
        pl_boss_six_shots(fighter);
        break;
    case 8:
        pl_boss_slant_beam(fighter);
        break;
    case 9:
        pl_boss_attack9(fighter);
        break;
    case 10:
        pl_boss_attack10(fighter);
        break;
    case 6:
    case 11:
        pl_boss_target_beam(fighter);
        break;
    }
}

/* Picks one of four motions: arm by the side of the opponent, high version if the opponent is 50 units above. */
void pl_boss_lunge_phase0(Pl *fighter)
{
    signed char motion;

    motion = 0;
    if (fighter->pos.y + 50.0f <= fighter->opponent->pos.y) {
        motion = 14;
    }
    if (pl_boss_calc_opponent_side(fighter)) {
        motion++;
    }
    fighter->step++;
    pl_start_motion(fighter, 1, motion);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
}

/* Follows the motion to its end. */
void pl_boss_lunge_phase1(Pl *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->key_flags) {
        fighter->step++;
    }
}

/* Back to a neutral state. */
void pl_boss_lunge_phase2(Pl *fighter)
{
    fighter->attack_kind = 0;
    pl_end_action_reset((Fighter *)fighter);
}

/* Attack 1, a swing with one arm: phase dispatcher. */
void pl_boss_lunge(Pl *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_boss_lunge_phase0(fighter);
        break;
    case 1:
        pl_boss_lunge_phase1(fighter);
        break;
    case 2:
        pl_boss_lunge_phase2(fighter);
        break;
    }
}

/* Starts the wind-up. count_b and count_c are the frames of two later voices. */
void pl_boss_shot_barrage_phase0(Pl *fighter)
{
    fighter->step++;
    fighter->timer = 30;
    fighter->count_b = 54;
    fighter->count_c = 88;
    pl_start_motion(fighter, MOT_BANK_ATTACK, 97);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
}

/* After 30 frames the shooting starts, for 30, 60 or 90 frames at random. */
void pl_boss_shot_barrage_phase1(Pl *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->motion_frame == 10) {
        snd_play_char_voice((Fighter *)fighter, VOICE_THROW_OBJECT);
    }
    if (--fighter->timer == 0) {
        fighter->step++;
        fighter->timer = ((unsigned int)(math_rand_float() * RAND_SPAN) % 3 + 1) * 30;
        fighter->count_a = 1;
        pl_start_motion(fighter, MOT_BANK_ATTACK, 98);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    }
    if (fighter->count_b) {
        if (--fighter->count_b == 0) {
            snd_play_char_voice((Fighter *)fighter, 51);
        }
    }
    if (fighter->count_c) {
        if (--fighter->count_c == 0) {
            snd_play_char_voice((Fighter *)fighter, 52);
        }
    }
}

/* One shot of a random kind every 30 frames. */
void pl_boss_shot_barrage_phase2(Pl *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (--fighter->count_a == 0) {
        fighter->count_a = 30;
        fx_spawn_boss_shot(fighter, (unsigned int)(math_rand_float() * RAND_SPAN) % 6);
    }
    if (--fighter->timer == 0) {
        fighter->step++;
        pl_start_motion(fighter, MOT_BANK_ATTACK, 104);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    }
    if (fighter->count_b) {
        if (--fighter->count_b == 0) {
            snd_play_char_voice((Fighter *)fighter, 51);
        }
    }
    if (fighter->count_c) {
        if (--fighter->count_c == 0) {
            snd_play_char_voice((Fighter *)fighter, 52);
        }
    }
}

/* Waits for the end of the last motion. */
void pl_boss_shot_barrage_phase3(Pl *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->key_flags) {
        fighter->step++;
    }
    if (fighter->count_b) {
        if (--fighter->count_b == 0) {
            snd_play_char_voice((Fighter *)fighter, 51);
        }
    }
    if (fighter->count_c) {
        if (--fighter->count_c == 0) {
            snd_play_char_voice((Fighter *)fighter, 52);
        }
    }
}

/* Back to a neutral state. */
void pl_boss_shot_barrage_phase4(Pl *fighter)
{
    fighter->attack_kind = 0;
    pl_end_action_reset((Fighter *)fighter);
}

/* Attack 2, single shots for a random time: phase dispatcher. */
void pl_boss_shot_barrage(Pl *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_boss_shot_barrage_phase0(fighter);
        break;
    case 1:
        pl_boss_shot_barrage_phase1(fighter);
        break;
    case 2:
        pl_boss_shot_barrage_phase2(fighter);
        break;
    case 3:
        pl_boss_shot_barrage_phase3(fighter);
        break;
    case 4:
        pl_boss_shot_barrage_phase4(fighter);
        break;
    }
}

/* Raises the arm on the side of the opponent. timer remembers which one. */
void pl_boss_ground_slam_phase0(Pl *fighter)
{
    signed char motion;

    motion = 6;
    fighter->step++;
    fighter->timer = 0;
    if (pl_boss_calc_opponent_side(fighter)) {
        fighter->timer = 1;
        motion = 10;
    }
    pl_start_motion(fighter, 1, motion);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
}

/* Arm is up: picks the blow that falls ahead, to the left or to the right, by the angle to the opponent. */
void pl_boss_ground_slam_phase1(Pl *fighter)
{
    signed char motion;
    int angle;

    pl_step_motion((Fighter *)fighter);
    if (fighter->key_flags) {
        fighter->step++;
        angle = pl_rel_angle_to_linked(fighter);
        motion = 9;
        if (fighter->timer) {
            motion = 13;
        }
        if ((unsigned short)(angle + 2275) > 4096) {
            angle += 4096;
            angle = (unsigned short)angle;
            motion--;
            if (angle < ANGLE_45) {
                motion--;
            }
        }
        pl_start_motion(fighter, 1, motion);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    }
}

/* The fist lands in frame 7: impact sound and a burst from the ground under the hand. */
void pl_boss_ground_slam_phase2(Pl *fighter)
{
    Vec3 pos;
    int idx;

    pl_step_motion((Fighter *)fighter);
    if (fighter->motion_frame == 7) {
        snd_play_floor_impact_se(fighter->slot, 2);
        pos.x = 0.0f;
        pos.y = 50.0f;
        pos.z = 0.0f;
        idx = 8;
        if (fighter->timer) {
            idx = 12;
        }
        math_mat_transform_point(&pos, &fighter->body[fighter->power_form][idx]);
        pos.y = 0.0f;
        fx_spawn_ground_burst(&pos, 2);
    }
    if (fighter->key_flags) {
        fighter->step++;
    }
}

/* Back to a neutral state. */
void pl_boss_ground_slam_phase3(Pl *fighter)
{
    fighter->attack_kind = 0;
    pl_end_action_reset((Fighter *)fighter);
}

/* Attack 3, a fist on the ground: phase dispatcher. */
void pl_boss_ground_slam(Pl *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_boss_ground_slam_phase0(fighter);
        break;
    case 1:
        pl_boss_ground_slam_phase1(fighter);
        break;
    case 2:
        pl_boss_ground_slam_phase2(fighter);
        break;
    case 3:
        pl_boss_ground_slam_phase3(fighter);
        break;
    }
}

/* Starts the swing with the arm on the side of the opponent (count_a). count_b becomes 1 if a press of A asks for the second blow (see pl_boss_update_limits). */
void pl_boss_swing_a_phase0(Pl *fighter)
{
    signed char motion;

    motion = 2;
    fighter->step++;
    if (fighter->count_a = pl_boss_calc_opponent_side(fighter)) {
        motion = 3;
    }
    pl_start_motion(fighter, 1, motion);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    if (!fighter->count_a) {
        fighter->timer = 40;
    } else {
        fighter->timer = 45;
    }
    fighter->count_b = 0;
}

/* First blow. At the timer's end it runs on into the second blow if that was asked for. */
void pl_boss_swing_a_phase1(Pl *fighter)
{
    signed char motion;

    pl_step_motion((Fighter *)fighter);
    if (fighter->count_a == 0) {
        if (fighter->motion_frame == 23) {
            snd_play_char_voice((Fighter *)fighter, 5);
        }
    } else if (fighter->motion_frame == 16) {
        snd_play_char_voice((Fighter *)fighter, 5);
    }
    if (--fighter->timer == 0 && fighter->count_b) {
        fighter->step++;
        motion = 16;
        if (fighter->count_a) {
            motion = 17;
        }
        pl_start_motion(fighter, 1, motion);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        return;
    }
    if (fighter->key_flags) {
        fighter->step = 3;
    }
}

/* Second blow. */
void pl_boss_swing_a_phase2(Pl *fighter)
{
    pl_step_motion((Fighter *)fighter);
    if (fighter->count_a && fighter->motion_frame == 9) {
        snd_play_char_voice((Fighter *)fighter, 3);
    }
    if (fighter->key_flags) {
        fighter->step++;
    }
}

/* Back to a neutral state. */
void pl_boss_swing_a_phase3(Pl *fighter)
{
    fighter->attack_kind = 0;
    pl_end_action_reset((Fighter *)fighter);
}

/* Attack 4, a swing that can be followed by a second one: phase dispatcher. */
void pl_boss_swing_a(Pl *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_boss_swing_a_phase0(fighter);
        break;
    case 1:
        pl_boss_swing_a_phase1(fighter);
        break;
    case 2:
        pl_boss_swing_a_phase2(fighter);
        break;
    case 3:
        pl_boss_swing_a_phase3(fighter);
        break;
    }
}

/* Starts the swing with the arm on the side of the opponent. */
void pl_boss_swing_b_phase0(Pl *fighter)
{
    signed char motion;

    motion = 4;
    fighter->step++;
    if (fighter->count_a = pl_boss_calc_opponent_side(fighter)) {
        motion = 5;
    }
    pl_start_motion(fighter, 1, motion);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
}

/* First blow, then always the second. */
void pl_boss_swing_b_phase1(Pl *fighter)
{
    signed char motion;

    pl_step_motion((Fighter *)fighter);
    if (fighter->count_a == 0) {
        if (fighter->motion_frame == 2) {
            snd_play_char_voice((Fighter *)fighter, 5);
        }
    } else if (fighter->motion_frame == 9) {
        snd_play_char_voice((Fighter *)fighter, 5);
    }
    if (fighter->key_flags) {
        fighter->step++;
        motion = 16;
        if (fighter->count_a) {
            motion = 17;
        }
        pl_start_motion(fighter, 1, motion);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    }
}

/* Second blow. */
void pl_boss_swing_b_phase2(Pl *fighter)
{
    pl_step_motion((Fighter *)fighter);
    if (fighter->key_flags) {
        fighter->step++;
    }
}

/* Back to a neutral state. */
void pl_boss_swing_b_phase3(Pl *fighter)
{
    fighter->attack_kind = 0;
    pl_end_action_reset((Fighter *)fighter);
}

/* Attack 5, two blows in a row: phase dispatcher. */
void pl_boss_swing_b(Pl *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_boss_swing_b_phase0(fighter);
        break;
    case 1:
        pl_boss_swing_b_phase1(fighter);
        break;
    case 2:
        pl_boss_swing_b_phase2(fighter);
        break;
    case 3:
        pl_boss_swing_b_phase3(fighter);
        break;
    }
}

/* Starts the aiming motion with its target mark. */
void pl_boss_target_beam_phase0(Pl *fighter)
{
    fighter->step++;
    pl_start_motion(fighter, MOT_BANK_ATTACK, 99);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fx_spawn_boss_target_beam((Fighter *)fighter);
}

/* End of the aiming: fires the beam. Attack 11 starts flat and sweeps. Attack 6 aims at the feet of the opponent:
   aim_pitch is the angle below the horizon, 10 to 60 degrees, or 30 when the opponent is behind. */
void pl_boss_target_beam_phase1(Pl *fighter)
{
    float x;
    float z;
    Vec3 target_pos;
    Vec3 to_target;
    float flat_dist;
    int angle;

    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->key_flags) {
        fighter->step++;
        pl_start_motion(fighter, MOT_BANK_ATTACK, 100);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->timer = 46;
        fighter->count_a = 0;
        fighter->count_b = 0;
        if (fighter->attack_kind == 11) {
            fx_spawn_boss_beam((GameObject *)fighter, 1);
            fighter->aim_pitch = ANGLE_10;
        } else {
            fx_spawn_boss_beam((GameObject *)fighter, 0);
            angle = pl_rel_angle_to_linked(fighter);
            angle += ANGLE_90;
            angle = (unsigned short)angle;
            if (angle > ANGLE_180) {
                fighter->aim_pitch = ANGLE_30;
            } else {
                to_target = k_boss_beam_offsets[0];
                math_mat_transform_point(&to_target, &fighter->m47c0);
                to_target.y = fighter->pos.y + 200.0f;
                target_pos = fighter->opponent->pos;
                target_pos.y = 0.0f;
                math_vec3_sub(&to_target, &target_pos, &to_target);
                flat_dist = math_signed_sqrt((x = to_target.x) * x + (z = to_target.z) * z);
                if (flat_dist == 0.0f) {
                    flat_dist = 0.00001f;
                }
                angle = (ANGLE_360 - math_atan_angle16(to_target.y / flat_dist)) & ANGLE_MASK;
                if (angle > ANGLE_60) {
                    angle = ANGLE_60;
                }
                if (angle < ANGLE_10) {
                    angle = ANGLE_10;
                }
                fighter->aim_pitch = angle;
            }
        }
        snd_play_char_voice((Fighter *)fighter, 49);
    }
}

/* Holds the beam for 46 frames, then lets the motion end. */
void pl_boss_target_beam_phase2(Pl *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (--fighter->timer == 0 && fighter->count_a == 0) {
        fighter->count_a = 1;
    }
    if (fighter->key_flags) {
        fighter->step = 5;
    }
}

/* A press of A with X held during attack 6 (see pl_boss_update_limits) fires once more: ahead, or turning to the side of the opponent. */
void pl_boss_target_beam_phase3(Pl *fighter)
{
    signed char motion;
    int angle;

    fighter->timer = 46;
    fighter->step = 2;
    angle = pl_rel_angle_to_linked(fighter);
    angle += ANGLE_10;
    angle = (unsigned short)angle;
    if (angle <= ANGLE_20) {
        if (fighter->aim_pitch >= ANGLE_30) {
            fighter->step = 4;
        }
        motion = 100;
    } else if (pl_boss_calc_opponent_side(fighter)) {
        motion = 101;
    } else {
        motion = 103;
    }
    pl_start_motion(fighter, 1, motion);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
}

/* The beam rises by 0.43 degrees per frame while it burns. Phase 3 leads here if the angle is 30 degrees or steeper. */
void pl_boss_target_beam_phase4(Pl *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (--fighter->timer == 0 && fighter->count_a == 0) {
        fighter->count_a = 1;
    }
    if (fighter->count_a == 0) {
        fighter->aim_pitch -= 79.1304321f;
    }
    if (fighter->key_flags) {
        fighter->step = 5;
    }
}

/* Back to a neutral state. */
void pl_boss_target_beam_phase5(Pl *fighter)
{
    fighter->attack_kind = 0;
    pl_end_action_reset((Fighter *)fighter);
}

/* Attacks 6 and 11, the aimed beam: phase dispatcher. */
void pl_boss_target_beam(Pl *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_boss_target_beam_phase0(fighter);
        break;
    case 1:
        pl_boss_target_beam_phase1(fighter);
        break;
    case 2:
        pl_boss_target_beam_phase2(fighter);
        break;
    case 3:
        pl_boss_target_beam_phase3(fighter);
        break;
    case 4:
        pl_boss_target_beam_phase4(fighter);
        break;
    case 5:
        pl_boss_target_beam_phase5(fighter);
        break;
    }
}

/* Starts the motion. */
void pl_boss_six_shots_phase0(Pl *fighter)
{
    fighter->step++;
    pl_start_motion(fighter, MOT_BANK_ATTACK, 102);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->timer = 12;
}

/* Fires all six kinds of shot at once in frame 12. One part of the model shrinks away before and grows back at the
   end. */
void pl_boss_six_shots_phase1(Pl *fighter)
{
    int i;

    if (--fighter->timer == 0) {
        for (i = 0; i < 6; i++) {
            fx_spawn_boss_shot(fighter, i);
        }
        snd_play_char_voice((Fighter *)fighter, 10);
    }
    if (fighter->motion_frame >= 1 && fighter->motion_frame <= 21) {
        fighter->face[fighter->power_form][4].v.x -= 0.0499999970f;
        fighter->face[fighter->power_form][4].v.y -= 0.0499999970f;
        fighter->face[fighter->power_form][4].v.z -= 0.0499999970f;
    }
    if (fighter->motion_frame >= 98 && fighter->motion_frame <= 108) {
        fighter->face[fighter->power_form][4].v.x += 0.0999999940f;
        fighter->face[fighter->power_form][4].v.y += 0.0999999940f;
        fighter->face[fighter->power_form][4].v.z += 0.0999999940f;
    }
    pl_step_motion((Fighter *)fighter);
    if (fighter->key_flags) {
        fighter->step++;
    }
}

/* Back to a neutral state. */
void pl_boss_six_shots_phase2(Pl *fighter)
{
    fighter->attack_kind = 0;
    pl_end_action_reset((Fighter *)fighter);
}

/* Attack 7, six shots at once: phase dispatcher. */
void pl_boss_six_shots(Pl *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_boss_six_shots_phase0(fighter);
        break;
    case 1:
        pl_boss_six_shots_phase1(fighter);
        break;
    case 2:
        pl_boss_six_shots_phase2(fighter);
        break;
    }
}

/* Starts the motion. */
void pl_boss_slant_beam_phase0(Pl *fighter)
{
    fighter->step++;
    pl_start_motion(fighter, MOT_BANK_ATTACK, 96);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->count_b = 0;
}

/* Beam in frame 42 with flashes around it, then two shock waves in frames 59 and 61. */
void pl_boss_slant_beam_phase1(Pl *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    switch (fighter->motion_frame) {
    case 30:
        fx_spawn_state11_accent((GameObject *)fighter, 0);
        break;
    case 42:
        fx_spawn_boss_slant_beam((GameObject *)fighter, 0);
        break;
    case 43:
        fx_spawn_state11_accent((GameObject *)fighter, 1);
        fx_spawn_state11_accent((GameObject *)fighter, 3);
        break;
    case 53:
        fx_spawn_state11_accent((GameObject *)fighter, 2);
    case 59:
    case 61:
        fx_spawn_boss_shockwave((GameObject *)fighter, fighter->count_b);
        fighter->count_b++;
        break;
    }
    if (fighter->key_flags) {
        fighter->step++;
    }
}

/* Back to a neutral state. */
void pl_boss_slant_beam_phase2(Pl *fighter)
{
    fighter->attack_kind = 0;
    pl_end_action_reset((Fighter *)fighter);
}

/* Attack 8, the slanted beam: phase dispatcher. */
void pl_boss_slant_beam(Pl *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_boss_slant_beam_phase0(fighter);
        break;
    case 1:
        pl_boss_slant_beam_phase1(fighter);
        break;
    case 2:
        pl_boss_slant_beam_phase2(fighter);
        break;
    }
}
