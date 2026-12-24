/* @unit 0c084b1c-0c085df8 @fill 00 -macsave=1 -extra=a=400 */
/* Kraken: the power attacks. 1 and 3 are the bomb, 2 and 4 the hook, 5 the grab with a growing weapon, 6, 7 and 8
   the salvo; the second number of a pair is the one used in the air. */
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    char pad0[0x308];
    char f308;
} FxObj_0;
typedef struct {
    char f0;
    int f4;
    FxObj_0 *obj;
} PlWork_0;
typedef struct {
    Joint parts[40];
} PlPartsBlock_0;
typedef struct Player_0 {
    char pad0[0xb - 0x0];
    char step2;
    char padc[0x30 - 0xc];
    int angle;
    char pad34[0x38 - 0x34];
    Vec3 vel;
    Vec3 acc;
    char pad50[0xec - 0x50];
    short timer;
    short count_a;
    short count_b;
    char padf2[0x2dc - 0xf2];
    unsigned int held;
    char pad2e0[0x1e80 - 0x2e0];
    PlPartsBlock_0 pb;
    char pad3a00[0x5ca0 - 0x3a00];
    char f5ca0;
    char pad5ca1[0x719e - 0x5ca1];
    unsigned short motion_frame;
    char pad71a0[0x71a8 - 0x71a0];
    char motion_dirty_a;
    char motion_dirty_b;
    char key_flags;
    char pad71ab[0x71bc - 0x71ab];
    char ground_mode;
    char pad71bd[0x71f4 - 0x71bd];
    short power_gauge;
    char pad71f6[0x7223 - 0x71f6];
    char attack_kind;
    char pad7224[0x7243 - 0x7224];
    char turn_frames;
    char pad7244[0x7248 - 0x7244];
    int target_yaw;
    char pad724c[0x72bc - 0x724c];
    PlWork_0 f72bc;
} Player_0;
typedef struct {
    char pad0[0x580];
    float f580[16];
    char pad5c0[3520 - 0x5c0];
} PlForm_1;
typedef struct {
    char pad0[0x20];
    Vec3 pos;
    char pad2c[0x308 - 0x2c];
    char f308;
} FxObj_1;
typedef struct {
    char f0;
    int f4;
    FxObj_1 *obj;
} PlWork_1;
typedef struct Player_1 {
    char pad0[0x3 - 0x0];
    char slot;
    char pad4[0xb - 0x4];
    char step2;
    char padc[0x20 - 0xc];
    Vec3 pos;
    char pad2c[0x38 - 0x2c];
    Vec3 vel;
    char pad44[0xec - 0x44];
    short timer;
    char padee[0x300 - 0xee];
    PlForm_1 form[2];
    char pad1e80[0x3620 - 0x1e80];
    char f3620;
    char pad3621[0x36d0 - 0x3621];
    char f36d0;
    char pad36d1[0x5ca0 - 0x36d1];
    char f5ca0;
    char pad5ca1[0x71a8 - 0x5ca1];
    char motion_dirty_a;
    char motion_dirty_b;
    char key_flags;
    char pad71ab[0x71f1 - 0x71ab];
    char power_form;
    char pad71f2[0x7223 - 0x71f2];
    char attack_kind;
    char pad7224[0x7243 - 0x7224];
    char turn_frames;
    char pad7244[0x7254 - 0x7244];
    Vec3 f7254;
    char pad7260[0x72bc - 0x7260];
    PlWork_1 f72bc;
    char pad72c8[0x72d0 - 0x72c8];
} Player_1;
typedef struct Player_2 {
    char p0[0xB];
    signed char step2;
    char p0c[0x30 - 0xC];
    int angle;
    char p34[4];
    Vec3 vel;
    Vec3 acc;
    char p50[0xEC - 0x50];
    short timer;
    short count_a;
    short count_b;
    short count_c;
    char pf4[0x2DC - 0xF4];
    int held;
    char p2e0[0x710B - 0x2E0];
    signed char effect_flag_b;
    signed char effect_flag_c;
    char p710d[0x71A8 - 0x710D];
    signed char motion_dirty_a;
    signed char motion_dirty_b;
    signed char key_flags;
    char p71ab[0x71BC - 0x71AB];
    signed char ground_mode;
    char p71bd[0x721D - 0x71BD];
    signed char power_level;
    char p721e[0x7223 - 0x721E];
    signed char attack_kind;
    char p7224[0x7248 - 0x7224];
    int target_yaw;
} Player_2;
typedef struct {
    short frame;
    short pad;
    int x, y, z;
} KeyFrame_3;
typedef struct {
    KeyFrame_3 *kf;
} PlWork_3;
typedef struct Player_3 Player_3;
struct Player_3 {
    char pad0[0x4];
    signed char chara;
    char pad5[0xb - 0x5];
    signed char step2;
    char padc[0x1c - 0xc];
    Player_3 *opponent;
    Vec3 pos;
    int rot_x;
    int angle;
    int rot_z;
    Vec3 vel;
    Vec3 acc;
    char pad50[0xec - 0x50];
    short timer;
    short count_a;
    short count_b;
    short count_c;
    char padf4[0x294 - 0xf4];
    Player_3 *contacts[5];
    signed char ncontacts;
    char pad2a9[0x2dc - 0x2a9];
    unsigned int held;
    char pad2e0[0x300 - 0x2e0];
    Joint parts0[25];
    char pad1430[0x1e80 - (0x300 + 25 * 0xb0)];
    Joint parts1[31];
    char pad33d0[0x710b - (0x1e80 + 31 * 0xb0)];
    signed char effect_flag_b;
    signed char effect_flag_c;
    char pad710d[0x719e - 0x710d];
    unsigned short motion_frame;
    char pad71a0[0x71a8 - 0x71a0];
    signed char motion_dirty_a;
    signed char motion_dirty_b;
    signed char key_flags;
    char pad71ab[0x71bc - 0x71ab];
    signed char ground_mode;
    char pad71bd[0x71f4 - 0x71bd];
    short power_gauge;
    char pad71f6[0x720a - 0x71f6];
    signed char throw_kind;
    char pad720b[0x7223 - 0x720b];
    signed char attack_kind;
    char pad7224[0x7248 - 0x7224];
    int target_yaw;
    char pad724c[0x72bc - 0x724c];
    PlWork_3 f72bc;
};
extern void *fx_spawn_kraken_hook(void *, int);
extern void fx_spawn_kraken_spin_rings(void *, char);
void pl_kraken_attack_kind3();
void pl_kraken_attack_kind4();
void pl_kraken_attack_kind5();
void pl_kraken_attack_kind78();
void pl_kraken_attack_kind1(Player_0 *p);
void pl_kraken_attack_kind2();
void pl_kraken_attack_kind6();
void pl_kraken_attack_kind1_phase1(Player_0 *p);
void pl_kraken_attack_kind2_phase1(Player_0 *p);
extern Player_1 g_players[2];
void pl_kraken_attack_kind6_phase1(Player_2 *p);
extern KeyFrame_3 k_kraken_attack5_start_keys[];
extern KeyFrame_3 k_kraken_attack5_loop_keys[];
void pl_kraken_attack_kind5_phase1(Player_3 *p);
void pl_kraken_attack_kind3_phase1(Player_3 *p);

/* Runs the step machine of the attack kind. */
void pl_kraken_attack_dispatch(Player_0 *fighter)
{
    switch (fighter->attack_kind) {
    case POWER_ATTACK_GROUND_X:
        pl_kraken_attack_kind1(fighter);
        break;
    case POWER_ATTACK_GROUND_Y:
        pl_kraken_attack_kind2(fighter);
        break;
    case POWER_ATTACK_AIR_X:
        pl_kraken_attack_kind3(fighter);
        break;
    case POWER_ATTACK_AIR_Y:
        pl_kraken_attack_kind4(fighter);
        break;
    case POWER_CHORD_GROUND_X:
        pl_kraken_attack_kind5(fighter);
        break;
    case POWER_CHORD_GROUND_Y:
        pl_kraken_attack_kind6(fighter);
        break;
    case POWER_CHORD_AIR_X:
    case POWER_CHORD_AIR_Y:
        pl_kraken_attack_kind78(fighter);
        break;
    }
}

/* Spends 288 gauge and aims at the stick direction or, without one, at the target. */
void pl_kraken_attack_kind1_phase0(Player_0 *fighter)
{
    fighter->step2++;
    fighter->vel.z = 0.0f;
    fighter->vel.y = 0.0f;
    fighter->vel.x = 0.0f;
    fighter->acc.z = 0.0f;
    fighter->acc.y = 0.0f;
    fighter->acc.x = 0.0f;
    fighter->ground_mode = GROUND_STAND;
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 100);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    if (fighter->held & BTN_DIRS) {
        fighter->target_yaw = (pl_stick_dir_angle((Fighter *)fighter) + g_cam_yaw16) & ANGLE_MASK;
    } else {
        fighter->target_yaw = pl_angle_to_target_pos(fighter) & ANGLE_MASK;
    }
    if ((fighter->power_gauge -= 288.0f) < 0) {
        fighter->power_gauge = 0;
    }
    fighter->timer = 21;
    pl_kraken_attack_kind1_phase1(fighter);
}

/* Turns to the aim for 21 frames, then throws the bomb. */
void pl_kraken_attack_kind1_phase1(Player_0 *fighter)
{
    int diff;

    if (--fighter->timer == 0) {
        fighter->step2++;
        snd_play_char_voice((Fighter *)fighter, 54);
        fx_spawn_kraken_bomb((GameObject *)fighter, 0);
    } else {
        diff = (fighter->target_yaw - fighter->angle) & ANGLE_MASK;
        if (diff & ANGLE_SIGN) {
            diff |= ANGLE_SIGN_EXT;
        }
        fighter->angle = (fighter->angle + diff / fighter->timer) & ANGLE_MASK;
    }
    pl_step_motion((Fighter *)fighter);
}

/* Waits for the end of the motion. */
void pl_kraken_attack_kind1_phase2(Player_0 *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->key_flags) {
        fighter->step2++;
    }
}

/* Ends the attack. */
void pl_kraken_attack_kind1_phase3(Player_0 *fighter)
{
    fighter->attack_kind = 0;
    pl_end_action_choose_state((Fighter *)fighter);
}

/* Power attack 1, a bomb from the ground: phase dispatcher. */
void pl_kraken_attack_kind1(Player_0 *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_kraken_attack_kind1_phase0(fighter);
        break;
    case 1:
        pl_kraken_attack_kind1_phase1(fighter);
        break;
    case 2:
        pl_kraken_attack_kind1_phase2(fighter);
        break;
    case 3:
        pl_kraken_attack_kind1_phase3(fighter);
        break;
    }
}

/* Spends 120 gauge and aims at the stick direction or, without one, at the target. */
void pl_kraken_attack_kind2_phase0(Player_0 *fighter)
{
    int angle;

    fighter->step2++;
    fighter->vel.z = 0.0f;
    fighter->vel.y = 0.0f;
    fighter->vel.x = 0.0f;
    fighter->acc.z = 0.0f;
    fighter->acc.y = 0.0f;
    fighter->acc.x = 0.0f;
    fighter->ground_mode = GROUND_STAND;
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 96);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    if (fighter->held & BTN_DIRS) {
        fighter->target_yaw = (pl_stick_dir_angle((Fighter *)fighter) + g_cam_yaw16) & ANGLE_MASK;
    } else {
        fighter->target_yaw = pl_angle_to_target_pos(fighter) & ANGLE_MASK;
    }
    if ((fighter->power_gauge -= 120.0f) < 0) {
        fighter->power_gauge = 0;
    }
    fighter->count_b = 13;
    pl_kraken_attack_kind2_phase1(fighter);
}

/* Turns to the aim and throws the hook in frame 13. The hook of the model disappears. If no object is free the
   attack ends. */
void pl_kraken_attack_kind2_phase1(Player_0 *fighter)
{
    PlWork_0 *work = &fighter->f72bc;
    int diff;

    if (fighter->motion_frame == 11) {
        fighter->pb.parts[34].rot.x -= ANGLE_90;
        fighter->pb.parts[35].rot.x += ANGLE_90;
    }
    if (fighter->motion_frame == 13) {
        if ((work->obj = fx_spawn_kraken_hook(fighter, 0)) != 0) {
            fx_spawn_kraken_spin_rings(fighter, 0);
            fighter->pb.parts[34].rot.x = 0;
            fighter->pb.parts[35].rot.x = 0;
            fighter->pb.parts[34].active = 0;
            fighter->pb.parts[35].active = 0;
            fighter->f5ca0 = 0;
            snd_play_char_voice((Fighter *)fighter, 50);
            fighter->step2++;
            fighter->timer = 180;
        } else {
            fighter->attack_kind = 0;
            pl_end_action_choose_state((Fighter *)fighter);
        }
    }
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (--fighter->count_b == 0) {
        fighter->count_b = 1;
    }
    diff = (fighter->target_yaw - fighter->angle) & ANGLE_MASK;
    if (diff & ANGLE_SIGN) {
        diff |= ANGLE_SIGN_EXT;
    }
    fighter->angle = (fighter->angle + diff / fighter->count_b) & ANGLE_MASK;
}

/* Waits up to 180 frames for the hook: 2 = it caught something, 3 = it missed. */
void pl_kraken_attack_kind2_phase2(Player_0 *fighter)
{
    PlWork_0 *work = &fighter->f72bc;
    FxObj_0 *obj = work->obj;
    char *state = &obj->f308;

    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (*state == 2) {
        fighter->timer = 30;
        pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 97);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step2++;
        fighter->turn_frames = 4;
    } else if (--fighter->timer == 0 || *state == 3) {
        fighter->timer = 30;
        fighter->step2 = 6;
    }
}

/* The hook holds: is pulled to it until he is within 30 units. A wall on the way or a time-out ends the pull. Same
   code as in attack 4. */
void pl_kraken_attack_kind2_phase3(Player_1 *fighter)
{
    PlWork_1 *work = &fighter->f72bc;
    FxObj_1 *obj = work->obj;
    char *state = &obj->f308;
    Vec3 diff;
    float dist;
    float len;
    int angle;

    pl_step_motion((Fighter *)fighter);
    thunk_math_mat_get_translate(
        (Joint *)g_players[fighter->slot].form[g_players[fighter->slot].power_form].f580, &diff);
    diff.x = obj->pos.x - diff.x;
    diff.y = obj->pos.y - diff.y;
    diff.z = obj->pos.z - diff.z;
    dist = _builtin_sqrtf(math_pow_float(diff.x, 2.0f) + math_pow_float(diff.z, 2.0f));
    len = _builtin_sqrtf(math_pow_float(diff.y, 2.0f) + math_pow_float(dist, 2.0f));
    if (dist <= 30.0f) {
        fighter->pos.x += len * math_sin_angle16(angle);
        fighter->pos.z += len * math_cos_angle16(angle);
        fighter->vel.x = fighter->vel.y = fighter->vel.z = 0.0f;
        fighter->f3620 = 1;
        fighter->f36d0 = 1;
        fighter->f5ca0 = 1;
        pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 98);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step2++;
    } else {
        angle = math_atan2_angle16(diff.x, diff.z);
        math_atan2_angle16(diff.y, dist);
        fighter->vel.x = math_sin_angle16(angle) * 30.0f;
        fighter->vel.z = math_cos_angle16(angle) * 30.0f;
        pl_apply_velocity((Fighter *)fighter);
        switch (hit_probe_step_by_velocity(fighter, 60.0f, &fighter->f7254)) {
        case 1:
            fighter->timer = 30;
            fighter->step2 = 6;
            *state = 9;
            break;
        case 2:
            if (--fighter->turn_frames) {
                break;
            }
            fighter->pos.y += fighter->f7254.x;
        default:
            fighter->turn_frames = 4;
            if (--fighter->timer == 0) {
                fighter->vel.x = fighter->vel.y = fighter->vel.z = 0.0f;
                fighter->f3620 = 1;
                fighter->f36d0 = 1;
                fighter->f5ca0 = 1;
                pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 98);
                fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
                fighter->step2++;
            }
            break;
        }
    }
}

/* Waits for the end of the motion. */
void pl_kraken_attack_kind2_phase4(Player_1 *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->key_flags) {
        fighter->step2++;
    }
}

/* Ends the attack. */
void pl_kraken_attack_kind2_phase5(Player_1 *fighter)
{
    fighter->attack_kind = 0;
    pl_end_action_choose_state((Fighter *)fighter);
}

/* Missed: waits for the hook to come back, at most 30 frames. */
void pl_kraken_attack_kind2_phase6(Player_1 *fighter)
{
    PlWork_1 *work = &fighter->f72bc;
    FxObj_1 *obj = work->obj;
    char *state = &obj->f308;

    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (--fighter->timer == 0 || *state == 0) {
        fighter->vel.x = fighter->vel.y = fighter->vel.z = 0.0f;
        fighter->f3620 = 1;
        fighter->f36d0 = 1;
        fighter->f5ca0 = 1;
        pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 98);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step2 = 4;
    }
}

/* Power attack 2, the hook from the ground: phase dispatcher. */
void pl_kraken_attack_kind2(Player_1 *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_kraken_attack_kind2_phase0((Player_0 *)fighter);
        break;
    case 1:
        pl_kraken_attack_kind2_phase1((Player_0 *)fighter);
        break;
    case 2:
        pl_kraken_attack_kind2_phase2((Player_0 *)fighter);
        break;
    case 3:
        pl_kraken_attack_kind2_phase3(fighter);
        break;
    case 4:
        pl_kraken_attack_kind2_phase4(fighter);
        break;
    case 5:
        pl_kraken_attack_kind2_phase5(fighter);
        break;
    case 6:
        pl_kraken_attack_kind2_phase6(fighter);
        break;
    }
}

/* Fires five shots with waits from a table (kinds 6, 7 and 8) */
void pl_kraken_step_shot_salvo(Player_2 *fighter, short add)
{
    if (fighter->count_b < 5) {
        if (fighter->count_a == 0) {
            fx_spawn_34((GameObject *)fighter, fighter->count_b + add);
            fighter->count_a = k_kraken_salvo_shot_counts[fighter->count_b];
            fighter->count_b++;
        } else {
            fighter->count_a--;
        }
    }
    if (fighter->count_c) {
        fighter->count_c--;
    }
}

/* Aims at the stick direction or, without one, at the target. */
void pl_kraken_attack_kind6_phase0(Player_2 *fighter)
{
    fighter->step2++;
    fighter->vel.x = fighter->vel.y = fighter->vel.z = 0.0f;
    fighter->acc.x = fighter->acc.y = fighter->acc.z = 0.0f;
    fighter->target_yaw = fighter->angle;
    fighter->effect_flag_b = 0;
    fighter->effect_flag_c = 0;
    fighter->ground_mode = GROUND_STAND;
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 102);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->timer = 15;
    if (fighter->held & BTN_DIRS) {
        fighter->target_yaw = (pl_stick_dir_angle((Fighter *)fighter) + g_cam_yaw16) & ANGLE_MASK;
    } else {
        fighter->target_yaw = pl_angle_to_target_pos(fighter) & ANGLE_MASK;
    }
    pl_kraken_attack_kind6_phase1(fighter);
}

/* Turns to the aim, then both fighters freeze. The waits from here on depend on the power level. */
void pl_kraken_attack_kind6_phase1(Player_2 *fighter)
{
    int diff;

    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->key_flags) {
        fighter->step2++;
        fighter->timer = k_kraken_salvo_start_delays[fighter->power_level];
        pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 103);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        pl_start_hit_freeze(fighter, 0);
    } else {
        if (--fighter->timer == 0) {
            fighter->timer = 1;
        }
        diff = ((short)fighter->target_yaw - fighter->angle) & ANGLE_MASK;
        if (diff & ANGLE_SIGN) {
            diff |= ANGLE_SIGN_EXT;
        }
        fighter->angle = (fighter->angle + diff / fighter->timer) & ANGLE_MASK;
    }
}

/* Holds motion 103 for its delay. */
void pl_kraken_attack_kind6_phase2(Player_2 *fighter)
{
    pl_step_motion((Fighter *)fighter);
    if (--fighter->timer == 0) {
        fighter->step2++;
        fighter->timer = 10;
        pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 104);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    }
}

/* After 10 frames the salvo starts. */
void pl_kraken_attack_kind6_phase3(Player_2 *fighter)
{
    pl_step_motion((Fighter *)fighter);
    if (--fighter->timer == 0) {
        fighter->step2++;
        fighter->timer = k_kraken_salvo_end_delays[fighter->power_level];
        fighter->count_a = 0;
        fighter->count_b = 0;
        fighter->count_c = 60;
        snd_play_char_voice((Fighter *)fighter, 48);
    }
}

/* Salvo during motion 104. */
void pl_kraken_attack_kind6_phase4(Player_2 *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->key_flags) {
        fighter->step2++;
        pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 105);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    }
    pl_kraken_step_shot_salvo(fighter, 0);
    fighter->timer--;
}

/* Salvo during motion 105 until the time is up. */
void pl_kraken_attack_kind6_phase5(Player_2 *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    pl_kraken_step_shot_salvo(fighter, 0);
    if (--fighter->timer == 0) {
        fighter->step2++;
        pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 106);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    }
}

/* Waits for the end of the motion. */
void pl_kraken_attack_kind6_phase6(Player_2 *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->key_flags) {
        fighter->step2++;
    }
}

/* Ends the attack. */
void pl_kraken_attack_kind6_phase7(Player_2 *fighter)
{
    fighter->attack_kind = 0;
    pl_end_action_choose_state((Fighter *)fighter);
}

/* Power attack 6, a salvo of shots from the ground: phase dispatcher. */
void pl_kraken_attack_kind6(Player_2 *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_kraken_attack_kind6_phase0(fighter);
        break;
    case 1:
        pl_kraken_attack_kind6_phase1(fighter);
        break;
    case 2:
        pl_kraken_attack_kind6_phase2(fighter);
        break;
    case 3:
        pl_kraken_attack_kind6_phase3(fighter);
        break;
    case 4:
        pl_kraken_attack_kind6_phase4(fighter);
        break;
    case 5:
        pl_kraken_attack_kind6_phase5(fighter);
        break;
    case 6:
        pl_kraken_attack_kind6_phase6(fighter);
        break;
    case 7:
        pl_kraken_attack_kind6_phase7(fighter);
        break;
    }
}

/* Rotates one Kraken joint along a keyframe table */
void pl_kraken_step_joint_keyframes(Player_3 *fighter)
{
    Joint *part = &fighter->parts1[30];
    PlWork_3 *work = &fighter->f72bc;
    KeyFrame_3 *key;

    key = work->kf;
    while (fighter->motion_frame > key->frame) {
        key++;
    }
    if (fighter->motion_frame == key->frame) {
        part->rot.x = key->x;
        part->rot.y = key->y;
        part->rot.z = key->z;
    } else {
        Rot3 step;
        short delta;

        delta = key->x - (key - 1)->x;
        delta = delta / (key->frame - (key - 1)->frame);
        step.x = delta;
        if (step.x & ANGLE_SIGN) {
            step.x |= ANGLE_SIGN_EXT;
        }
        part->rot.x += step.x;

        delta = key->y - (key - 1)->y;
        delta = delta / (key->frame - (key - 1)->frame);
        step.y = delta;
        if (step.y & ANGLE_SIGN) {
            step.y |= ANGLE_SIGN_EXT;
        }
        part->rot.y += step.y;

        delta = key->z - (key - 1)->z;
        delta = delta / (key->frame - (key - 1)->frame);
        step.z = delta;
        if (step.z & ANGLE_SIGN) {
            step.z |= ANGLE_SIGN_EXT;
        }
        part->rot.z += step.z;
    }
}

/* One splash for the weapon. One time in 32 it is the next of a short list picked by count_b, otherwise a common
   one at random. */
void pl_kraken_spawn_random_fx(Player_3 *fighter)
{
    if ((unsigned int)(math_rand_float() * RAND_SPAN) % 32 == 0 && fighter->count_a > 0) {
        fx_spawn_kraken_splash((GameObject *)fighter,
                               k_kraken_salvo_shot_kinds[fighter->count_b][--fighter->count_a]);
    } else {
        fx_spawn_kraken_splash((GameObject *)fighter,
                               (unsigned int)(math_rand_float() * RAND_SPAN) % 3);
    }
}

/* Moves the opponent sideways when in front of Kraken's spin */
void pl_kraken_drag_opponent(Player_3 *fighter)
{
    int i;
    float dx, dy, dz;
    int angle;
    int diff;
    int ang2;

    for (i = 0; i < fighter->ncontacts; i++) {
        if (fighter->contacts[i] == fighter->opponent) {
            return;
        }
    }
    dx = fighter->opponent->pos.x - fighter->pos.x;
    dy = fighter->opponent->pos.y - fighter->pos.y;
    dz = fighter->opponent->pos.z - fighter->pos.z;
    if (dx == 0.0f) {
        dx = 0.000001f;
    }
    if (dy == 0.0f) {
        dy = 0.000001f;
    }
    if (dz == 0.0f) {
        dz = 0.000001f;
    }
    angle = math_atan_angle16(-dz / dx);
    if (dx < 0.0f) {
        angle += ANGLE_180;
    }
    diff = (fighter->angle - angle + 0xE000) & ANGLE_MASK;
    if (diff < ANGLE_90) {
        angle += ANGLE_90;
        ang2 = angle & ANGLE_MASK;
        fighter->opponent->pos.x -= math_sin_angle16(ang2) * 5.0f;
        fighter->opponent->pos.z -= math_cos_angle16(ang2) * 5.0f;
    }
}

/* Turns Kraken to the opponent by at most three degrees */
void pl_kraken_turn_to_opponent_slow(Player_3 *fighter)
{
    int diff;

    diff = (pl_angle_to_target_pos(fighter) - fighter->angle) & ANGLE_MASK;
    if (diff & ANGLE_SIGN) {
        diff |= ANGLE_SIGN_EXT;
    }
    if (diff >= 0) {
        if (diff > ANGLE_3) {
            fighter->angle += ANGLE_3;
        } else {
            fighter->angle += diff;
        }
    } else {
        if (diff >= -ANGLE_3) {
            fighter->angle += diff;
        } else {
            fighter->angle += -ANGLE_3;
        }
    }
    fighter->angle &= ANGLE_MASK;
}

/* Kraken power attack 5, phase 0: stops and starts */
void pl_kraken_attack_kind5_phase0(Player_3 *fighter)
{
    PlWork_3 *work = &fighter->f72bc;

    fighter->step2++;
    fighter->vel.z = 0.0f;
    fighter->vel.y = 0.0f;
    fighter->vel.x = 0.0f;
    fighter->acc.z = 0.0f;
    fighter->acc.y = 0.0f;
    fighter->acc.x = 0.0f;
    fighter->effect_flag_b = 0;
    fighter->effect_flag_c = 0;
    fighter->ground_mode = GROUND_STAND;
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 107);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->count_a = 4;
    fighter->count_b = (unsigned int)(math_rand_float() * RAND_SPAN) % 8;
    fighter->target_yaw = pl_angle_to_target_pos(fighter) & ANGLE_MASK;
    fighter->timer = 13;
    work->kf = k_kraken_attack5_start_keys;
    pl_kraken_step_joint_keyframes(fighter);
    pl_kraken_attack_kind5_phase1(fighter);
}

/* Kraken power attack 5, phase 1: grows the weapon part and turns */
void pl_kraken_attack_kind5_phase1(Player_3 *fighter)
{
    PlWork_3 *work = &fighter->f72bc;
    Joint *part;
    float scale;
    int diff;

    part = &fighter->parts0[24];
    scale = part->scale.x;
    scale += 0.16666666f;
    if (scale > 3.0f) {
        scale = 3.0f;
    }
    part->scale.x = part->scale.y = part->scale.z = scale;
    diff = ((short)fighter->target_yaw - fighter->angle) & ANGLE_MASK;
    if (diff & ANGLE_SIGN) {
        diff |= ANGLE_SIGN_EXT;
    }
    fighter->angle = (fighter->angle + diff / fighter->timer) & ANGLE_MASK;
    if (--fighter->timer == 0) {
        fighter->timer = 1;
    }
    pl_step_motion((Fighter *)fighter);
    pl_kraken_step_joint_keyframes(fighter);
    if (fighter->key_flags) {
        fighter->step2++;
        fighter->timer = 120;
        pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 108);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        part = &fighter->parts0[24];
        part->scale.x = part->scale.y = part->scale.z = 3.0f;
        work->kf = k_kraken_attack5_loop_keys;
        pl_kraken_step_joint_keyframes(fighter);
        snd_play_char_voice((Fighter *)fighter, 52);
        obj_set_record_char((GameObject *)fighter, 116);
        pl_start_hit_freeze(fighter, 0);
    }
}

/* Kraken power attack 5, phase 2: drags the opponent in, throws on a hit */
void pl_kraken_attack_kind5_phase2(Player_3 *fighter)
{
    PlWork_3 *work = &fighter->f72bc;

    if (pl_get_hit_count_of_opponent(fighter) && fighter->opponent->chara != CHARA_VALGAS_BOSS &&
        game_is_battle_active()) {
        fighter->throw_kind = THROW_KIND_MOVE;
        pl_enter_state_27_28((Fighter *)fighter, 3);
        return;
    }
    pl_kraken_turn_to_opponent_slow(fighter);
    pl_kraken_spawn_random_fx(fighter);
    pl_kraken_drag_opponent(fighter);
    pl_step_motion((Fighter *)fighter);
    pl_kraken_step_joint_keyframes(fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (--fighter->timer == 0 || !game_is_battle_active()) {
        fighter->step2++;
        pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 106);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        work->kf = (KeyFrame_3 *)k_kraken_dive_end_keys;
        pl_kraken_step_joint_keyframes(fighter);
    }
}

/* Kraken power attack 5, phase 3: shrinks the weapon part */
void pl_kraken_attack_kind5_phase3(Player_3 *fighter)
{
    Joint *part;
    float scale;

    part = &fighter->parts0[24];
    scale = part->scale.x;
    scale += -0.10526315f;
    if (scale < 1.0f) {
        scale = 1.0f;
    }
    part->scale.x = part->scale.y = part->scale.z = scale;
    pl_step_motion((Fighter *)fighter);
    pl_kraken_step_joint_keyframes(fighter);
    if (fighter->key_flags) {
        fighter->step2++;
        part = &fighter->parts0[24];
        part->scale.x = part->scale.y = part->scale.z = 1.0f;
    }
}

/* Kraken power attack 5, phase 4: ends the action */
void pl_kraken_attack_kind5_phase4(Player_3 *fighter)
{
    fighter->attack_kind = 0;
    pl_end_action_choose_state((Fighter *)fighter);
}

/* Power attack 5, the grab: phase dispatcher. */
void pl_kraken_attack_kind5(Player_3 *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_kraken_attack_kind5_phase0(fighter);
        break;
    case 1:
        pl_kraken_attack_kind5_phase1(fighter);
        break;
    case 2:
        pl_kraken_attack_kind5_phase2(fighter);
        break;
    case 3:
        pl_kraken_attack_kind5_phase3(fighter);
        break;
    case 4:
        pl_kraken_attack_kind5_phase4(fighter);
        break;
    }
}

/* Stops in the air, spends 288 gauge and aims. */
void pl_kraken_attack_kind3_phase0(Player_3 *fighter)
{
    fighter->step2++;
    fighter->vel.z = 0.0f;
    fighter->vel.y = 0.0f;
    fighter->vel.x = 0.0f;
    fighter->acc.z = 0.0f;
    fighter->acc.y = 0.0f;
    fighter->acc.x = 0.0f;
    fighter->ground_mode = GROUND_AIR;
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 101);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    if (fighter->held & BTN_DIRS) {
        fighter->target_yaw = (pl_stick_dir_angle((Fighter *)fighter) + g_cam_yaw16) & ANGLE_MASK;
    } else {
        fighter->target_yaw = pl_angle_to_target_pos(fighter) & ANGLE_MASK;
    }
    if ((fighter->power_gauge -= 288.0f) < 0) {
        fighter->power_gauge = 0;
    }
    fighter->timer = 21;
    pl_kraken_attack_kind3_phase1(fighter);
}

/* Turns to the aim for 21 frames, then throws the bomb. */
void pl_kraken_attack_kind3_phase1(Player_3 *fighter)
{
    int diff;

    if (--fighter->timer == 0) {
        fighter->step2++;
        snd_play_char_voice((Fighter *)fighter, 54);
        fx_spawn_kraken_bomb((GameObject *)fighter, 1);
    } else {
        diff = ((short)fighter->target_yaw - fighter->angle) & ANGLE_MASK;
        if (diff & ANGLE_SIGN) {
            diff |= ANGLE_SIGN_EXT;
        }
        fighter->angle = (fighter->angle + diff / fighter->timer) & ANGLE_MASK;
    }
    pl_step_motion((Fighter *)fighter);
}

/* Waits for the end of the motion. */
void pl_kraken_attack_kind3_phase2(Player_3 *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->key_flags) {
        fighter->step2++;
    }
}

/* Ends the attack. */
void pl_kraken_attack_kind3_phase3(Player_3 *fighter)
{
    fighter->attack_kind = 0;
    pl_end_action_choose_state((Fighter *)fighter);
}

/* Power attack 3, a bomb from the air: phase dispatcher. */
void pl_kraken_attack_kind3(Player_3 *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_kraken_attack_kind3_phase0(fighter);
        break;
    case 1:
        pl_kraken_attack_kind3_phase1(fighter);
        break;
    case 2:
        pl_kraken_attack_kind3_phase2(fighter);
        break;
    case 3:
        pl_kraken_attack_kind3_phase3(fighter);
        break;
    }
}
