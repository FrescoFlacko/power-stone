/* @unit 0c085df8-0c08669c -macsave=1 -extra=a=400 */
/* Kraken: power attack 4, the hook thrown in the air, and 7 and 8, the salvo from the air. */
#define OWN_g_cam_yaw16
#define OWN_g_players
#define OWN_hit_probe_step_by_velocity
#define OWN_math_cos_angle16
#define OWN_math_sin_angle16
#define OWN_pl_angle_to_target_pos
#define OWN_pl_start_hit_freeze
#define OWN_pl_start_motion
#define OWN_pl_step_motion
#define OWN_snd_play_char_voice
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"


typedef struct {
    Joint part[20];
} PlForm;

typedef struct {
    char pad0[0x20];
    Vec3 pos;
    char pad2c[0x308 - 0x2c];
    char f308;
} FxObj;

typedef struct {
    int f0;
    int f4;
    FxObj *obj;
} PlWork;


typedef struct Player {
    char pad0[0x3 - 0x0];
    char slot;
    char pad4[0xb - 0x4];
    char step2;
    char padc[0x20 - 0xc];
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
    char padf4[0x2dc - 0xf4];
    int held;
    char pad2e0[0x300 - 0x2e0];
    PlForm form[2];
    Joint parts[91];
    char pad5d10[0x710b - 0x5d10];
    char effect_flag_b;
    char effect_flag_c;
    char pad710d[0x719e - 0x710d];
    unsigned short motion_frame;
    char pad71a0[0x71a8 - 0x71a0];
    char motion_dirty_a;
    char motion_dirty_b;
    char key_flags;
    char pad71ab[0x71bc - 0x71ab];
    char ground_mode;
    char pad71bd[0x71f1 - 0x71bd];
    char power_form;
    char pad71f2[0x71f4 - 0x71f2];
    short power_gauge;
    char pad71f6[0x721d - 0x71f6];
    char power_level;
    char pad721e[0x7223 - 0x721e];
    char attack_kind;
    char pad7224[0x7243 - 0x7224];
    char turn_frames;
    char pad7244[0x7248 - 0x7244];
    int target_yaw;
    char pad724c[0x7254 - 0x724c];
    float move_speed;
    char pad7258[0x72bc - 0x7258];
    PlWork f72bc;
    char pad72c8[0x72d0 - 0x72c8];
} Player;

extern signed char pl_step_motion(Fighter *);
extern void pl_start_motion(Fighter *, int, int);
extern void pl_start_hit_freeze(void *, int);
extern void snd_play_char_voice(Fighter *, int);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern int pl_angle_to_target_pos(void *);
extern short g_cam_yaw16;
extern void pl_kraken_step_shot_salvo(void *, int);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern char hit_probe_step_by_velocity(void *, float, void *);
extern void *fx_spawn_kraken_hook(void *, int);
extern void fx_spawn_kraken_spin_rings(void *, char);

void pl_kraken_attack_kind4_phase1(Player *p);
void pl_kraken_attack_kind78_phase1(Player *p);

extern Fighter g_players[2];

/* Stops in the air, spends 120 gauge and aims at the stick direction or, without one, at the target. */
void pl_kraken_attack_kind4_phase0(Player *fighter)
{
    fighter->step2++;
    fighter->vel.x = fighter->vel.y = fighter->vel.z = 0.0f;
    fighter->acc.x = fighter->acc.y = fighter->acc.z = 0.0f;
    fighter->ground_mode = GROUND_AIR;
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 99);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    if (fighter->held & BTN_DIRS) {
        fighter->target_yaw =
            (unsigned short)(pl_stick_dir_angle((Fighter *)fighter) + g_cam_yaw16);
    } else {
        fighter->target_yaw = (unsigned short)pl_angle_to_target_pos(fighter);
    }
    if ((fighter->power_gauge -= 120.0f) < 0) {
        fighter->power_gauge = 0;
    }
    fighter->count_b = 13;
    pl_kraken_attack_kind4_phase1(fighter);
}

/* Turns to the aim and throws the hook in frame 13. The hook of the model disappears (parts 34, 35 and 90). If no
   object is free the attack ends. */
void pl_kraken_attack_kind4_phase1(Player *fighter)
{
    PlWork *work = &fighter->f72bc;
    int diff;

    if (fighter->motion_frame == 11) {
        fighter->parts[34].rot.x -= ANGLE_90;
        fighter->parts[35].rot.x += ANGLE_90;
    }
    if (fighter->motion_frame == 13) {
        if ((work->obj = fx_spawn_kraken_hook(fighter, 1)) != 0) {
            fx_spawn_kraken_spin_rings(fighter, 0);
            fighter->parts[34].rot.x = 0;
            fighter->parts[35].rot.x = 0;
            fighter->parts[34].active = 0;
            fighter->parts[35].active = 0;
            fighter->parts[90].active = 0;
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
    diff = (unsigned short)(fighter->target_yaw - fighter->angle);
    if (diff & ANGLE_SIGN) {
        diff |= ANGLE_SIGN_EXT;
    }
    fighter->angle = (unsigned short)(fighter->angle + diff / fighter->count_b);
}

/* Waits up to 180 frames for the hook: 2 = it caught something, 3 = it missed. */
void pl_kraken_attack_kind4_phase2(Player *fighter)
{
    PlWork *work = &fighter->f72bc;
    FxObj *obj = work->obj;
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

/* The hook holds: is pulled to it at 30 units per frame. Within 30 units he has arrived and gets his hook back. A
   wall on the way ends the pull and tells the hook to come back; so do 30 frames. */
void pl_kraken_attack_kind4_phase3(Player *fighter)
{
    Player *self;
    char *hit;
    Vec3 diff;
    PlWork *work;
    FxObj *shot;
    float dist;
    float len;
    int ang;

    work = &fighter->f72bc;
    shot = work->obj;
    hit = &shot->f308;
    pl_step_motion((Fighter *)fighter);
    thunk_math_mat_get_translate(
        &((self = (Player *)&g_players[fighter->slot])->form[self->power_form].part[8]), &diff);
    diff.x = shot->pos.x - diff.x;
    diff.y = shot->pos.y - diff.y;
    diff.z = shot->pos.z - diff.z;
    dist = _builtin_sqrtf(math_pow_float(diff.x, 2.0f) + math_pow_float(diff.z, 2.0f));
    len = _builtin_sqrtf(math_pow_float(diff.y, 2.0f) + math_pow_float(dist, 2.0f));
    if (dist <= 30.0f) {
        fighter->pos.x += len * math_sin_angle16(ang);
        fighter->pos.z += len * math_cos_angle16(ang);
        fighter->vel.x = fighter->vel.y = fighter->vel.z = 0.0f;
        fighter->parts[34].active = 1;
        fighter->parts[35].active = 1;
        fighter->parts[90].active = 1;
        pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 109);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step2++;
    } else {
        ang = math_atan2_angle16(diff.x, diff.z);
        math_atan2_angle16(diff.y, dist);
        fighter->vel.x = math_sin_angle16(ang) * 30.0f;
        fighter->vel.z = math_cos_angle16(ang) * 30.0f;
        pl_apply_velocity((Fighter *)fighter);
        switch (hit_probe_step_by_velocity(fighter, 60.0f, &fighter->move_speed)) {
        case 1:
            fighter->timer = 30;
            fighter->step2 = 6;
            *hit = 9;
            break;
        case 2:
            if (--fighter->turn_frames) {
                break;
            }
            fighter->pos.y += fighter->move_speed;
        default:
            fighter->turn_frames = 4;
            if (--fighter->timer == 0) {
                fighter->vel.x = fighter->vel.y = fighter->vel.z = 0.0f;
                fighter->parts[34].active = 1;
                fighter->parts[35].active = 1;
                fighter->parts[90].active = 1;
                pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 109);
                fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
                fighter->step2++;
            }
            break;
        }
    }
}

/* Waits for the end of the motion. */
void pl_kraken_attack_kind4_phase4(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->key_flags) {
        fighter->step2++;
    }
}

/* Ends the attack. */
void pl_kraken_attack_kind4_phase5(Player *fighter)
{
    fighter->attack_kind = 0;
    pl_end_action_choose_state((Fighter *)fighter);
}

/* Missed: waits for the hook to come back, at most 30 frames. */
void pl_kraken_attack_kind4_phase6(Player *fighter)
{
    char *hit;
    PlWork *work = &fighter->f72bc;
    FxObj *shot = work->obj;

    hit = &shot->f308;

    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (--fighter->timer == 0 || *hit == 0) {
        fighter->vel.x = fighter->vel.y = fighter->vel.z = 0.0f;
        fighter->parts[34].active = 1;
        fighter->parts[35].active = 1;
        fighter->parts[90].active = 1;
        pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 109);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step2 = 4;
    }
}

/* Power attack 4: phase dispatcher. */
void pl_kraken_attack_kind4(Player *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_kraken_attack_kind4_phase0(fighter);
        break;
    case 1:
        pl_kraken_attack_kind4_phase1(fighter);
        break;
    case 2:
        pl_kraken_attack_kind4_phase2(fighter);
        break;
    case 3:
        pl_kraken_attack_kind4_phase3(fighter);
        break;
    case 4:
        pl_kraken_attack_kind4_phase4(fighter);
        break;
    case 5:
        pl_kraken_attack_kind4_phase5(fighter);
        break;
    case 6:
        pl_kraken_attack_kind4_phase6(fighter);
        break;
    }
}

/* Kraken power attacks 7 and 8, phase 0: starts in the air */
void pl_kraken_attack_kind78_phase0(Player *fighter)
{
    fighter->step2++;
    fighter->vel.x = fighter->vel.y = fighter->vel.z = 0.0f;
    fighter->acc.x = fighter->acc.y = fighter->acc.z = 0.0f;
    fighter->target_yaw = fighter->angle;
    fighter->effect_flag_b = 0;
    fighter->effect_flag_c = 0;
    fighter->ground_mode = GROUND_AIR;
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 110);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->timer = 15;
    if (fighter->held & BTN_DIRS) {
        fighter->target_yaw =
            (unsigned short)(pl_stick_dir_angle((Fighter *)fighter) + g_cam_yaw16);
    } else {
        fighter->target_yaw = (unsigned short)pl_angle_to_target_pos(fighter);
    }
    pl_kraken_attack_kind78_phase1(fighter);
}

/* Kraken power attacks 7 and 8, phase 1: turns to the chosen direction */
void pl_kraken_attack_kind78_phase1(Player *fighter)
{
    int diff;

    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->key_flags) {
        fighter->step2++;
        fighter->timer = k_kraken_salvo_start_delays[fighter->power_level];
        pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 111);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        pl_start_hit_freeze(fighter, 0);
        return;
    }
    if (0U) { /* no effect: steers SHC's registers */
    }
    if (--fighter->timer == 0) {
        fighter->timer = 1;
    }
    diff = (unsigned short)((short)fighter->target_yaw - fighter->angle);
    if (diff & ANGLE_SIGN) {
        diff |= ANGLE_SIGN_EXT;
    }
    fighter->angle = (unsigned short)(fighter->angle + diff / fighter->timer);
}

/* Kraken power attacks 7 and 8, phase 2: timed motion 111 */
void pl_kraken_attack_kind78_phase2(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    if (--fighter->timer == 0) {
        fighter->step2++;
        fighter->timer = 10;
        pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 112);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    }
}

/* Kraken power attacks 7 and 8, phase 3: prepares the salvo */
void pl_kraken_attack_kind78_phase3(Player *fighter)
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

/* Kraken power attacks 7 and 8, phase 4: salvo during motion 112 */
void pl_kraken_attack_kind78_phase4(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->key_flags) {
        fighter->step2++;
        pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 113);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    }
    pl_kraken_step_shot_salvo(fighter, 16);
    fighter->timer--;
}

/* Kraken power attacks 7 and 8, phase 5: salvo during motion 113 */
void pl_kraken_attack_kind78_phase5(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    pl_kraken_step_shot_salvo(fighter, 16);
    if (--fighter->timer == 0) {
        fighter->step2++;
        pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 114);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    }
}

/* Kraken power attacks 7 and 8, phase 6: waits for the end of the motion */
void pl_kraken_attack_kind78_phase6(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->key_flags) {
        fighter->step2++;
    }
}

/* Kraken power attacks 7 and 8, phase 7: ends the action */
void pl_kraken_attack_kind78_phase7(Player *fighter)
{
    fighter->attack_kind = 0;
    pl_end_action_choose_state((Fighter *)fighter);
}

/* Power attacks 7 and 8: phase dispatcher. */
void pl_kraken_attack_kind78(Player *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_kraken_attack_kind78_phase0(fighter);
        break;
    case 1:
        pl_kraken_attack_kind78_phase1(fighter);
        break;
    case 2:
        pl_kraken_attack_kind78_phase2(fighter);
        break;
    case 3:
        pl_kraken_attack_kind78_phase3(fighter);
        break;
    case 4:
        pl_kraken_attack_kind78_phase4(fighter);
        break;
    case 5:
        pl_kraken_attack_kind78_phase5(fighter);
        break;
    case 6:
        pl_kraken_attack_kind78_phase6(fighter);
        break;
    case 7:
        pl_kraken_attack_kind78_phase7(fighter);
        break;
    }
}
