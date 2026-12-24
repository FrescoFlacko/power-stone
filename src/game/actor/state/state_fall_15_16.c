/* @unit 0c094a58-0c094fb8 */
/* The states fall (14), down (15) and get up (16). */
#include "game/game.h"
#include "../include/ps1_constants.h"

typedef struct {
    float x, y, z;
} Vec3View;
typedef struct {
    int x, y, z;
} Rot3View;
typedef struct {
    char p00[0x6C];
    Vec3View scale; /* 0x6C */
    char p78[0xB0 - 0x78];
} Mat;
typedef struct {
    char p00[6];
    unsigned char f6; /* 0x06 */
} Hit;
typedef struct {
    char p00[2];
    signed char script; /* 0x02 */
    signed char mode[5]; /* 0x03 */
    signed char count[5]; /* 0x08 */
} ScaleScript;
typedef struct Pl Pl;
struct Pl {
    char p0000[0x3 - 0x0];
    signed char slot; /* 0x0003 */
    signed char chara; /* 0x0004 */
    char p0005[0x8 - 0x5];
    signed char state; /* 0x0008 */
    signed char ctrl; /* 0x0009 */
    signed char step; /* 0x000A */
    signed char step2; /* 0x000B */
    signed char f0c; /* 0x000C */
    char p000d[0x1C - 0xD];
    Pl *opponent; /* 0x001C */
    Vec3View pos; /* 0x0020 */
    Rot3View rot; /* 0x002C */
    Vec3View vel; /* 0x0038 */
    Vec3View acc; /* 0x0044 */
    Vec3View scale; /* 0x0050 */
    float alpha; /* 0x005C */
    char p0060[0xEC - 0x60];
    short timer; /* 0x00EC */
    short count_a; /* 0x00EE */
    short count_b; /* 0x00F0 */
    short count_c; /* 0x00F2 */
    char p00f4[0xF8 - 0xF4];
    Hit *recv_rec; /* 0x00F8 */
    char p00fc[0x106 - 0xFC];
    signed char f106; /* 0x0106 */
    signed char f107; /* 0x0107 */
    signed char hit_count; /* 0x0108 */
    char p0109[0x10B - 0x109];
    signed char hitstop; /* 0x010B */
    char p010c[0x274 - 0x10C];
    float ground_contact; /* 0x0274 */
    char p0278[0x27C - 0x278];
    signed char surface_type; /* 0x027C */
    char p027d[0x2D4 - 0x27D];
    float ground_height; /* 0x02D4 */
    char p02d8[0x2D9 - 0x2D8];
    signed char special_flag; /* 0x02D9 */
    char p02da[0x2DC - 0x2DA];
    int held; /* 0x02DC */
    char p02e0[0x2E4 - 0x2E0];
    int pressed; /* 0x02E4 */
    char p02e8[0x2FC - 0x2E8];
    short f2fc; /* 0x02FC */
    unsigned short f2fe; /* 0x02FE */
    Mat mats[8][20]; /* 0x0300 */
    char p7100[0x7198 - 0x7100];
    unsigned short motion_base; /* 0x7198 */
    char p719a[0x719C - 0x719A];
    signed char key_index; /* 0x719C */
    char p719d[0x719E - 0x719D];
    unsigned short motion_frame; /* 0x719E */
    char p71a0[0x71A4 - 0x71A0];
    signed char motion_bank; /* 0x71A4 */
    unsigned char motion_id; /* 0x71A5 */
    char p71a6[0x71A8 - 0x71A6];
    signed char motion_dirty_a; /* 0x71A8 */
    signed char motion_dirty_b; /* 0x71A9 */
    char p71aa[0x71BA - 0x71AA];
    signed char state_id; /* 0x71BA */
    char p71bb[0x71BC - 0x71BB];
    signed char ground_mode; /* 0x71BC */
    char p71bd[0x71D4 - 0x71BD];
    short hp; /* 0x71D4 */
    char p71d6[0x71E0 - 0x71D6];
    float jump_start_y; /* 0x71E0 */
    float gravity; /* 0x71E4 */
    float fall_speed; /* 0x71E8 */
    char p71ec[0x71ED - 0x71EC];
    signed char cpu_controlled; /* 0x71ED */
    char p71ee[0x71EF - 0x71EE];
    signed char jump_stick_zone; /* 0x71EF */
    char p71f0[0x71F1 - 0x71F0];
    signed char power_form; /* 0x71F1 */
    char p71f2[0x7204 - 0x71F2];
    signed char f7204; /* 0x7204 */
    signed char hit_side; /* 0x7205 */
    char p7206[0x720C - 0x7206];
    short throw_protect_timer; /* 0x720C */
    char p720e[0x7214 - 0x720E];
    signed char stun_meter; /* 0x7214 */
    char p7215[0x7219 - 0x7215];
    signed char air_jump_count; /* 0x7219 */
    char p721a[0x721B - 0x721A];
    signed char jump_kind; /* 0x721B */
    signed char air_attack_count; /* 0x721C */
    char p721d[0x721E - 0x721D];
    signed char attack_button; /* 0x721E */
    char p721f[0x7236 - 0x721F];
    signed char held_kind; /* 0x7236 */
    char p7237[0x7243 - 0x7237];
    signed char turn_frames; /* 0x7243 */
    char p7244[0x7248 - 0x7244];
    int target_yaw; /* 0x7248 */
    char p724c[0x7254 - 0x724C];
    float move_speed; /* 0x7254 */
    char p7258[0x729C - 0x7258];
    float hang_y; /* 0x729C */
    char p72a0[0x72BC - 0x72A0];
    ScaleScript script; /* 0x72BC */
    char p72c9[0x72D0 - 0x72C9];
};
extern signed char pl_step_motion(Pl *pl);
extern void pl_start_motion(Pl *pl, int bank, int motion);
extern signed char pl_landed(Pl *pl, float y);
extern void pl_change_state(Pl *pl, int state, int arg);
extern void pl_apply_velocity(Pl *pl);
extern void pl_apply_gravity(Pl *pl);
extern int pl_no_ground(Pl *pl);
extern int pl_angle_to_opponent(Pl *pl);
extern void pl_end_action_choose_state(Pl *pl);
extern signed char hit_probe_step_max(Pl *pl, float max, float *dy);
extern int pl_stick_dir_angle(Pl *pl);
extern signed char pl_check_dual_button_input(Pl *pl);
extern signed char pl_try_dual_button_action(Pl *pl);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);
extern int g_cam_yaw16;
#define NORM16(a)            \
    if (a & ANGLE_SIGN) {    \
        a |= ANGLE_SIGN_EXT; \
    }

/* Fall: until the landing. */
void pl_state_fall_update(Pl *fighter)
{
    pl_apply_gravity(fighter);
    pl_apply_velocity(fighter);
    pl_step_motion(fighter);
    if (fighter->vel.y < 0.0f && pl_landed(fighter, 0.0f)) {
        pl_change_state(fighter, PL_STATE_LAND, 0);
    }
}

/* Down: lies until the time is up. A defeated fighter stays there. */
void pl_state15_update(Pl *fighter)
{
    fighter->f106 = 1;
    if (pl_no_ground(fighter)) {
        fighter->pos.y += fighter->vel.y;
        fighter->vel.y += fighter->acc.y;
    } else {
        fighter->vel.y = 0.0f;
    }
    if (fighter->hp >= 0 && --fighter->timer <= 0) {
        pl_change_state(fighter, PL_STATE_GET_UP, 0);
        return;
    }
    pl_step_motion(fighter);
}

/* State 16: turns to the opponent and waits on the ground */
void pl_state16_turn_and_wait(Pl *fighter)
{
    int diff;

    if (fighter->timer <= 16) {
        diff = (fighter->rot.y - pl_angle_to_opponent(fighter)) & ANGLE_MASK;
        NORM16(diff)
        if (diff <= -ANGLE_10 || diff >= ANGLE_10) {
            if (diff < 0) {
                fighter->rot.y += ANGLE_10;
            } else {
                fighter->rot.y -= ANGLE_10;
            }
            fighter->rot.y &= ANGLE_MASK;
        }
    }
    if (!fighter->count_a && pl_step_motion(fighter)) {
        pl_start_motion(fighter, MOT_BANK_BASIC, MOT_IDLE);
        fighter->motion_dirty_a = 0;
        fighter->motion_dirty_b = fighter->timer;
        fighter->count_a = 1;
    }
    if (--fighter->timer <= 0 || (fighter->pressed & BTN_A)) {
        if (fighter->stun_meter) {
            fighter->ground_mode = GROUND_STAND;
            pl_end_action_choose_state(fighter);
        } else {
            pl_change_state(fighter, PL_STATE_STUN, 0);
        }
    }
}

/* Get up: crawls toward the stick, over steps up to 60 units. Returns 1 when that ended the state. */
signed char pl_state16_walk_step(Pl *fighter)
{
    float speed;
    int diff;

    if (hit_probe_step_max(fighter, 60.0f, &fighter->move_speed) == 2) {
        if (--fighter->turn_frames == 0) {
            fighter->pos.y += fighter->move_speed;
            fighter->turn_frames = 4;
        }
    } else {
        fighter->turn_frames = 4;
    }
    if ((fighter->held & BTN_DIRS) || fighter->count_a) {
        if (fighter->count_a == 0) {
            diff = pl_stick_dir_angle(fighter) + g_cam_yaw16;
            diff = (diff - fighter->rot.y) & ANGLE_MASK;
            NORM16(diff)
            if (diff <= -1456) {
                fighter->rot.y -= 1456;
            } else if (diff >= 1456) {
                fighter->rot.y += 1456;
            } else {
                fighter->rot.y += diff / 2;
            }
            fighter->rot.y &= ANGLE_MASK;
        }
        if (fighter->step2 == 0) {
            speed = 12.0f;
        } else {
            speed = 8.0f;
        }
        fighter->vel.x = math_cos_angle16(HEADING_BASE - fighter->rot.y) * speed;
        fighter->vel.z = math_sin_angle16(HEADING_BASE - fighter->rot.y) * speed;
        pl_apply_velocity(fighter);
        fighter->count_b = 4;
    } else {
        if (--fighter->count_b <= 0) {
            pl_start_motion(fighter, MOT_BANK_COMMON, MOT_CRAWL_END);
            fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
            fighter->step2 = 2;
            return 1;
        }
    }
    if (fighter->count_a) {
        fighter->count_a--;
    }
    return 0;
}

/* Get up, crawling, phase 0: starts the crawl motion. */
void pl_state16_phase0(Pl *fighter)
{
    if (!pl_state16_walk_step(fighter) && pl_step_motion(fighter)) {
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_CRAWL);
        fighter->step2++;
    }
}

/* Get up, crawling, phase 1: until the time is up or an attack button is pressed; jump leaves at once. */
void pl_state16_phase1(Pl *fighter)
{
    if (!pl_state16_walk_step(fighter)) {
        pl_step_motion(fighter);
        if (--fighter->timer == 0 || (fighter->pressed & BTN_XY)) {
            pl_start_motion(fighter, MOT_BANK_COMMON, MOT_CRAWL_END);
            fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
            fighter->timer = 10;
            fighter->step2++;
            return;
        }
        if (fighter->pressed & BTN_A) {
            pl_change_state(fighter, PL_STATE_JUMP, JUMP_NORMAL);
        }
    }
}

/* State 16, phase 2: moves, turns and gets up */
void pl_state16_phase2(Pl *fighter)
{
    int diff;

    if (fighter->timer) {
        diff = pl_angle_to_opponent(fighter) - fighter->rot.y;
        NORM16(diff)
        diff /= fighter->timer;
        fighter->rot.y = (fighter->rot.y + diff) & ANGLE_MASK;
        fighter->timer--;
    }
    pl_apply_velocity(fighter);
    if (pl_step_motion(fighter)) {
        fighter->ground_mode = GROUND_STAND;
        pl_end_action_choose_state(fighter);
    }
}

/* Get up, crawling: gravity and phase dispatcher. Two buttons can start a throw from here. */
void pl_state16_phase_dispatch(Pl *fighter)
{
    if (pl_check_dual_button_input(fighter) && pl_try_dual_button_action(fighter)) {
        return;
    }
    if (fighter->ground_mode != GROUND_AIR && !(fighter->ground_contact > 0.0f) &&
        fighter->special_flag != PUSH_OFF) {
        fighter->fall_speed += fighter->gravity;
        fighter->pos.y += fighter->fall_speed;
        if (++fighter->count_c > 10) {
            pl_change_state(fighter, PL_STATE_JUMP, JUMP_FALL);
            return;
        }
    } else {
        fighter->fall_speed = 0.0f;
        fighter->count_c = 0;
    }
    switch (fighter->step2) {
    case 0:
        pl_state16_phase0(fighter);
        break;
    case 1:
        pl_state16_phase1(fighter);
        break;
    case 2:
        pl_state16_phase2(fighter);
        break;
    }
}

/* Get up: 0 on the spot, 1 crawling. The fighter cannot be hit or thrown. */
void pl_state16_update(Pl *fighter)
{
    fighter->f106 = 1;
    fighter->throw_protect_timer = 5;
    switch (fighter->step) {
    case 0:
        pl_state16_turn_and_wait(fighter);
        break;
    case 1:
        pl_state16_phase_dispatch(fighter);
        break;
    }
}
