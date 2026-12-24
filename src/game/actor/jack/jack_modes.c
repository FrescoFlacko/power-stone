/* @unit 0c07282c-0c073814 -extra=a=400 -macsave=1 */
/* Jack: normal attacks (state 10): enter and update by move class, his own versions of classes 1/3, 4 and 7/12,
   and the start of an unused punch combo. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct Pl Pl;
struct Pl {
    unsigned char active, visible, cls;
    signed char slot;
    signed char chara;
    char p05[4];
    signed char ctrl, step, step2, f0c;
    char p0d[0x1C - 0x0D];
    Pl *opponent;
    Vec3 pos;
    Rot3 rot;
    Vec3 vel;
    Vec3 acc;
    char p50[0xEC - 0x50];
    short timer, count_a, count_b, count_c;
    char pf4[4];
    HitRecord *recv_rec;
    char pfc[0x106 - 0xFC];
    signed char f106, f107, hit_count;
    char p109;
    signed char hit_effect_on, hitstop;
    char p10c[0x11C - 0x10C];
    Pl *hits[10];
    signed char nhits;
    char p145[0x294 - 0x145];
    Pl *contacts[5];
    signed char ncontacts;
    char p2a9[0x2D4 - 0x2A9];
    float ground_height;
    char p2d8[0x2DC - 0x2D8];
    int held;
    int held_prev, pressed, released;
    char p2ec[0x300 - 0x2EC];
    Joint mats[8][20];
    char p6e00[0x710B - 0x7100];
    signed char effect_flag_b, effect_flag_c;
    char p710d[0x7118 - 0x710D];
    float f7118;
    char p711c[0x719E - 0x711C];
    unsigned short motion_frame;
    char p71a0[4];
    signed char motion_bank;
    unsigned char motion_id;
    char p71a6[2];
    signed char motion_dirty_a, motion_dirty_b, key_flags;
    char p71ab[0x71BA - 0x71AB];
    signed char state_id;
    char p71bb;
    signed char ground_mode;
    char p71bd[0x71C8 - 0x71BD];
    int near_obj;
    Pl *held_obj;
    char p71d0[0x71DD - 0x71D0];
    signed char hit_reaction_id;
    char p71de[0x71F1 - 0x71DE];
    signed char power_form;
    char p71f2[0x7209 - 0x71F2];
    signed char special_index, throw_kind, throw_escape_frames;
    char p720c[0x720E - 0x720C];
    signed char combo_count;
    char p720f[0x7213 - 0x720F];
    signed char push_strength;
    char p7214[0x721A - 0x7214];
    signed char wall_hit_count;
    char p721b[0x721E - 0x721B];
    signed char attack_button;
    signed char move_class;
    char p7220[0x7223 - 0x7220];
    signed char attack_kind;
    char p7224;
    signed char extra_push;
    signed char status_effect;
    char p7227;
    short status_timer;
    char p722a[0x7236 - 0x722A];
    signed char held_kind, f7237, move_slot;
    char p7239[0x7240 - 0x7239];
    signed char status_tick;
    char p7241;
    signed char special_cam;
    char p7243[0x7248 - 0x7243];
    int target_yaw;
    char p724c[0x728C - 0x724C];
    float saved_acc_y;
    char p7290[0x72A4 - 0x7290];
    short recover_lock;
    char p72a6[0x72A8 - 0x72A6];
    int push_heading;
    signed char recover_input_timer, f72ad, f72ae, f72af;
    char p72b0[0x72D0 - 0x72B0];
};
typedef struct Player {
    char p0[0xA];
    signed char step;
    char pb[0xF0 - 0xB];
    short count_b;
    char pf2[0x300 - 0xF2];
    Joint body[2][20];
    char p1e80[0x71AA - 0x1E80];
    signed char key_flags;
    char p71ab[0x71F1 - 0x71AB];
    signed char power_form;
} Player;
typedef struct Pl_3 Pl_3;
struct Pl_3 {
    char p0[3];
    signed char slot; /* 0x003 */
    signed char chara; /* 0x004 */
    char p5[0xA - 5];
    signed char step; /* 0x00A */
    signed char step2;
    char p0c[0x1C - 0xC];
    Pl_3 *opponent; /* 0x01C */
    Vec3 pos; /* 0x020 */
    Rot3 rot; /* 0x02C */
    Vec3 vel; /* 0x038 */
    Vec3 acc; /* 0x044 */
    char p50[0xEC - 0x50];
    short timer;
    short count_a;
    short count_b;
    short count_c;
    char pf4[0x106 - 0xF4];
    signed char f106;
    char p107;
    signed char hit_count;
    char p109[0x27C - 0x109];
    signed char surface_type;
    char p27d[0x2D9 - 0x27D];
    signed char special_flag;
    char p2da[0x2DC - 0x2DA];
    int held;
    char p2e0[0x300 - 0x2E0];
    Joint mats[8][20]; /* 0x300 */
    char p7100[0x710A - 0x300 - 8 * 20 * 0xB0];
    signed char effect_flag_a;
    signed char effect_flag_b;
    signed char effect_flag_c;
    char p710d[0x719E - 0x710D];
    unsigned short motion_frame;
    char p71a0[0x71A8 - 0x71A0];
    signed char motion_dirty_a;
    signed char motion_dirty_b;
    signed char key_flags;
    char p71ab[0x71BA - 0x71AB];
    signed char state_id; /* 0x71BA */
    char p71bb;
    signed char ground_mode;
    char p71bd[0x71DF - 0x71BD];
    signed char f71df;
    char p71e0[0x71F1 - 0x71E0];
    signed char power_form;
    char p71f2[2];
    short power_gauge;
    char p71f6[0x7205 - 0x71F6];
    signed char hit_side;
    char p7206[3];
    signed char special_index;
    signed char throw_kind;
    signed char throw_escape_frames;
    char p720c[0x7214 - 0x720C];
    signed char stun_meter;
    char p7215[0x721E - 0x7215];
    signed char attack_button;
    signed char move_class;
    char p7220[0x7223 - 0x7220];
    signed char attack_kind;
    char p7224[0x722C - 0x7224];
    float opponent_dist;
    char p7230[0x7238 - 0x7230];
    signed char move_slot;
    char p7239[0x7243 - 0x7239];
    signed char turn_frames;
    char p7244[0x7250 - 0x7244];
    float ground_speed;
    float f7254[2];
};
#define FABS(x) _builtin_fabsf(x)
extern void (*g_pl_jack_update_action_tbl[])(Pl_3 *);
void pl_jack_mode01_03_update(Pl_3 *p);
void pl_jack_mode04_update(Pl_3 *p);
void pl_jack_mode12_update(Pl_3 *p);
void pl_jack_mode01_03_enter(Pl_3 *p);
extern void (*g_pl_jack_start_action_tbl[])(Pl *p);

/* Starts the attack of the current move class: 0 and 2 are his own ground and air moves (table by move slot). In
   the air X is his own drill, Y the common attack. */
void pl_jack_state_enter(Pl *fighter)
{
    switch (fighter->move_class) {
    case MOVE_CLASS_GROUND:
    case MOVE_CLASS_RUN:
        fighter->count_b = 0;
        g_pl_jack_start_action_tbl[fighter->move_slot](fighter);
        break;
    case MOVE_CLASS_AIR:
    case MOVE_CLASS_AIR_2:
        switch (fighter->attack_button) {
        case ATTACK_BUTTON_X:
            pl_jack_mode01_03_enter((Pl_3 *)fighter);
            break;
        default:
            pl_mode01_03_enter((Fighter *)fighter);
            break;
        }
        break;
    case MOVE_CLASS_DIVE:
        pl_mode04_enter((Fighter *)fighter);
        break;
    case MOVE_CLASS_THROW_OBJECT:
        pl_mode05_enter((Fighter *)fighter);
        break;
    case MOVE_CLASS_KICK_OBJECT:
        pl_mode06_enter((Fighter *)fighter);
        break;
    case MOVE_CLASS_POLE_JUMP:
        pl_mode07_enter((Fighter *)fighter);
        break;
    case MOVE_CLASS_EDGE:
        pl_mode08_enter((Fighter *)fighter);
        break;
    case MOVE_CLASS_BAR:
        pl_mode09_enter((Fighter *)fighter);
        break;
    case MOVE_CLASS_POLE:
        pl_mode10_enter((Fighter *)fighter);
        break;
    case MOVE_CLASS_WALL_RUN:
        pl_mode11_enter((Fighter *)fighter);
        break;
    case MOVE_CLASS_WALL_AIR:
        pl_mode12_enter((Fighter *)fighter);
        fighter->timer = 20;
        break;
    case MOVE_CLASS_BEHIND:
        pl_mode13_enter((Fighter *)fighter);
        break;
    case MOVE_CLASS_GET_UP:
        pl_mode14_enter((Fighter *)fighter);
        break;
    case MOVE_CLASS_ITEM:
        pl_mode15_enter((Fighter *)fighter);
        break;
    }
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
}

/* The starts of his ground and air moves: each one only starts its motion of bank 1. */
void pl_jack_start_motion_16(Pl *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 16);
}

void pl_jack_start_motion_24(Pl *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 24);
}

void pl_jack_start_motion_17(Pl *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 17);
}

void pl_jack_start_motion_25(Pl *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 25);
}

void pl_jack_start_motion_18(Pl *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 18);
}

void pl_jack_start_motion_27(Pl *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 27);
}

void pl_jack_start_motion_20(Pl *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 20);
}

void pl_jack_start_motion_26(Pl *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 26);
}

void pl_jack_start_motion_19(Pl *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 19);
}

void pl_jack_start_motion_26_b(Pl *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 26);
}

void pl_jack_start_motion_2(Pl *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 2);
}

void pl_jack_start_motion_28(Pl *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 28);
}

void pl_jack_start_motion_0(Pl *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 0);
}

void pl_jack_start_motion_3(Pl *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 3);
}

void pl_jack_start_motion_0_b(Pl *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 0);
}

void pl_jack_start_motion_1(Pl *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 1);
}

void pl_jack_start_motion_2_b(Pl *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 2);
}

void pl_jack_start_motion_3_b(Pl *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 3);
}

void pl_jack_start_motion_4(Pl *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 4);
    fighter->step = 0;
}

void pl_jack_start_motion_5(Pl *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 5);
    fighter->step = 0;
}

void pl_jack_start_motion_14(Pl *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 14);
}

void pl_jack_start_motion_48(Pl *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 48);
}

void pl_jack_start_motion_49(Pl *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 49);
}

/* Both arms stretch from frame 18 to 22, stay for 10 frames and shrink again. The hands get the inverse scale so
   that they keep their size. */
void pl_jack_update_action_18(Pl *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    switch (fighter->step) {
    case 0:
        fighter->step = 1;
        fighter->count_b = 18;
    case 1:
        if (--fighter->count_b == 0) {
            fighter->step = 2;
            fighter->count_b = 4;
        }
        break;
    case 2:
        fighter->mats[fighter->power_form][11].scale.y += 1.5f;
        fighter->mats[fighter->power_form][7].scale.y += 1.5f;
        fighter->mats[fighter->power_form][12].scale.z =
            1.0f / fighter->mats[fighter->power_form][11].scale.y;
        fighter->mats[fighter->power_form][8].scale.z =
            1.0f / fighter->mats[fighter->power_form][7].scale.y;
        if (--fighter->count_b == 0) {
            fighter->step = 3;
            fighter->count_b = 10;
        }
        break;
    case 3:
        if (--fighter->count_b == 0) {
            fighter->step = 4;
            fighter->count_b = 4;
        }
        break;
    case 4:
        fighter->mats[fighter->power_form][11].scale.y -= 1.5f;
        fighter->mats[fighter->power_form][7].scale.y -= 1.5f;
        fighter->mats[fighter->power_form][12].scale.z =
            1.0f / fighter->mats[fighter->power_form][11].scale.y;
        fighter->mats[fighter->power_form][8].scale.z =
            1.0f / fighter->mats[fighter->power_form][7].scale.y;
        if (--fighter->count_b == 0)
            fighter->step = 5;
        break;
    case 5:
        if (fighter->key_flags)
            pl_end_action_choose_state((Fighter *)fighter);
        break;
    }
}

/* A kick with a stretching leg. The steps are a list of waits (3, 5, 4 and 3 frames), then the leg grows for 3
   frames, stays for 6 and shrinks for 3; the foot gets the inverse scale so that it keeps its size. */
void pl_jack_update_action_19(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    switch (fighter->step) {
    case 0:
        fighter->step = 1;
        fighter->count_b = 3;
    case 1:
        if (--fighter->count_b == 0) {
            fighter->step = 2;
            fighter->count_b = 5;
        }
        break;
    case 2:
        if (--fighter->count_b == 0) {
            fighter->step = 3;
            fighter->count_b = 4;
        }
        break;
    case 3:
        if (--fighter->count_b == 0) {
            fighter->step = 4;
            fighter->count_b = 3;
        }
        break;
    case 4:
        if (--fighter->count_b == 0) {
            fighter->step = 5;
            fighter->count_b = 3;
        }
        break;
    case 5:
        fighter->body[fighter->power_form][14].scale.y += 1.0f;
        fighter->body[fighter->power_form][15].scale.z =
            1.0f / fighter->body[fighter->power_form][14].scale.y;
        if (--fighter->count_b == 0) {
            fighter->step = 6;
            fighter->count_b = 6;
        }
        break;
    case 6:
        if (--fighter->count_b == 0) {
            fighter->step = 7;
            fighter->count_b = 3;
        }
        break;
    case 7:
        fighter->body[fighter->power_form][14].scale.y -= 1.0f;
        fighter->body[fighter->power_form][15].scale.z =
            1.0f / fighter->body[fighter->power_form][14].scale.y;
        if (--fighter->count_b == 0) {
            fighter->step = 8;
            fighter->count_b = 4;
        }
        break;
    case 8:
        if (--fighter->count_b == 0) {
            fighter->step = 9;
            fighter->count_b = 10;
        }
        break;
    case 9:
        if (--fighter->count_b == 0) {
            fighter->step = 10;
        }
        break;
    case 10:
        if (fighter->key_flags) {
            pl_end_action_choose_state((Fighter *)fighter);
        }
        break;
    }
}

/* Like the default, moving twice as far as the motion says. */
void pl_jack_update_action_14(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->key_flags) {
        pl_end_action_choose_state((Fighter *)fighter);
    }
}

/* State 10: runs the update of the current move class. */
void pl_jack_state_update(Pl_3 *fighter)
{
    switch (fighter->move_class) {
    case MOVE_CLASS_GROUND:
    case MOVE_CLASS_RUN:
        g_pl_jack_update_action_tbl[fighter->move_slot](fighter);
        break;
    case MOVE_CLASS_AIR:
    case MOVE_CLASS_AIR_2:
        switch (fighter->attack_button) {
        case ATTACK_BUTTON_X:
            pl_jack_mode01_03_update(fighter);
            break;
        default:
            pl_mode01_03_update((Fighter *)fighter);
            break;
        }
        break;
    case MOVE_CLASS_DIVE:
        pl_jack_mode04_update(fighter);
        break;
    case MOVE_CLASS_THROW_OBJECT:
        pl_mode05_update((Fighter *)fighter);
        break;
    case MOVE_CLASS_KICK_OBJECT:
        pl_mode06_update((Fighter *)fighter);
        break;
    case MOVE_CLASS_POLE_JUMP:
        pl_jack_mode12_update(fighter);
        break;
    case MOVE_CLASS_EDGE:
        pl_mode08_update((Fighter *)fighter);
        break;
    case MOVE_CLASS_BAR:
        pl_mode09_update((Fighter *)fighter);
        break;
    case MOVE_CLASS_POLE:
        pl_mode10_update((Fighter *)fighter);
        break;
    case MOVE_CLASS_WALL_RUN:
        pl_jack_mode11_update((Fighter *)fighter);
        break;
    case MOVE_CLASS_WALL_AIR:
        pl_jack_mode12_update(fighter);
        break;
    case MOVE_CLASS_BEHIND:
        pl_mode13_update((Fighter *)fighter);
        break;
    case MOVE_CLASS_GET_UP:
        pl_mode14_update(fighter);
        break;
    case MOVE_CLASS_ITEM:
        pl_mode15_update((Fighter *)fighter);
        break;
    }
}

/* Plays the attack motion with its own movement and leaves the state when it ends. */
void pl_jack_update_action_default(Pl_3 *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->key_flags)
        pl_end_action_choose_state((Fighter *)fighter);
}

/* Air attack with X: brakes, then sinks slowly. */
void pl_jack_mode01_03_enter(Pl_3 *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 10);
    fighter->vel.y = -5.0f;
    fighter->acc.y = 0.5f;
}

/* Floats for 60 frames: slower and slower down, then faster again. Lands at any time. */
void pl_jack_mode01_03_update(Pl_3 *fighter)
{
    if (fighter->vel.y <= 0.0f && pl_landed((Fighter *)fighter, 0.0f)) {
        pl_change_state((Fighter *)fighter, PL_STATE_LAND, 0);
        return;
    }
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
    pl_step_motion((Fighter *)fighter);
    switch (fighter->step) {
    case 0:
        fighter->count_b = 30;
        fighter->step = 1;
    case 1:
        if (--fighter->count_b == 0) {
            fighter->acc.y = -0.5f;
            fighter->count_b = 30;
            fighter->step = 2;
        }
        break;
    case 2:
        break;
    case 3:
        pl_end_action_choose_state((Fighter *)fighter);
        break;
    }
}

/* After the start motion: dives straight down. */
void pl_jack_mode04_phase0(Pl_3 *fighter)
{
    if (pl_step_motion((Fighter *)fighter)) {
        pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, MOT_DIVE);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->vel.x = fighter->acc.x = fighter->vel.z = fighter->acc.z = 0.0f;
        fighter->vel.y = -10.0f;
        fighter->acc.y = -1.0f;
        fighter->hit_count = 0;
        fighter->step++;
    }
}

/* Dive: drifts toward an opponent within 200 units. A hit goes on to phase 2, the ground to phase 3. */
void pl_jack_mode04_phase1(Pl_3 *fighter)
{
    pl_step_motion((Fighter *)fighter);
    if (g_fighter_distance < 200.0f) {
        fighter->pos.x += (fighter->opponent->pos.x - fighter->pos.x) / 8.0f;
        fighter->pos.z += (fighter->opponent->pos.z - fighter->pos.z) / 8.0f;
    }
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
    if (pl_landed((Fighter *)fighter, 0.0f)) {
        pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, MOT_DIVE_END);
        fighter->step = 3;
    }
    if (fighter->hit_count && pl_get_hit_count_of_opponent(fighter) == 1) {
        fighter->hit_count = 0;
        fighter->step = 2;
    }
}

/* Falls on after the hit. */
void pl_jack_mode04_phase2(Pl_3 *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
    if (pl_landed((Fighter *)fighter, 0.0f)) {
        pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, MOT_DIVE_NEXT);
        fighter->step++;
    }
}

/* Waits for the end of the motion. */
void pl_jack_wait_anim_end(Pl_3 *fighter)
{
    if (pl_step_motion((Fighter *)fighter))
        pl_end_action_choose_state((Fighter *)fighter);
}

/* Move class 4: dive from the air. */
void pl_jack_mode04_update(Pl_3 *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_jack_mode04_phase0(fighter);
        break;
    case 1:
        pl_jack_mode04_phase1(fighter);
        break;
    case 2:
        pl_jack_mode04_phase2(fighter);
        break;
    case 3:
        pl_jack_wait_anim_end(fighter);
        break;
    }
}

/* Computes a jump that comes down on the opponent: the flight time follows from the start speed, the gravity and
   the height difference, and the distance (at most 800) is spread over it. */
void pl_jack_mode12_phase0(Pl_3 *fighter, float speed_y, float gravity)
{
    float dist;
    float time;
    float height;

    dist = g_fighter_distance;
    if (dist <= 1.0f)
        dist = 1.0f;
    if (dist >= 800.0f)
        dist = 800.0f;
    time = -(speed_y / gravity);
    height = (speed_y * time - gravity * time * time) / 2.0f;
    height += FABS(fighter->pos.y - fighter->opponent->pos.y);
    fighter->f7254[0] = height;
    fighter->f7254[1] = math_signed_sqrt(fighter->f7254[0] * 2.0f / -gravity) + time;
    dist /= fighter->f7254[1];
    fighter->vel.x = math_cos_angle16(-fighter->rot.y + HEADING_BASE) * dist;
    fighter->vel.z = math_sin_angle16(-fighter->rot.y + HEADING_BASE) * dist;
    fighter->vel.y = speed_y;
    fighter->acc.y = gravity;
    fighter->acc.x = fighter->acc.z = 0.0f;
}

/* Jack mode 12: waits, then jumps at the opponent */
void pl_jack_mode12_jump_at_opponent(Pl_3 *fighter)
{
    fighter->special_flag = PUSH_OFF;
    pl_step_motion((Fighter *)fighter);
    if (--fighter->timer <= 0) {
        fighter->ground_mode = GROUND_AIR;
        fighter->rot.y = pl_angle_to_opponent((Fighter *)fighter);
        pl_jack_mode12_phase0(fighter, 35.0f, -3.5f);
        pl_start_motion((Fighter *)fighter, 1, -105);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->timer = 10;
        fighter->step++;
    }
}

/* In the air: a hit starts the follow-up, the ground ends the move. */
void pl_jack_mode12_phase1(Pl_3 *fighter)
{
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
    pl_step_motion((Fighter *)fighter);
    if (fighter->hit_count && pl_get_hit_count_of_opponent(fighter) == 1) {
        fighter->hit_count = 0;
        pl_start_motion((Fighter *)fighter, 1, -91);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step++;
    } else if (fighter->vel.y < 0.0f && pl_landed((Fighter *)fighter, 0.0f)) {
        pl_change_state((Fighter *)fighter, PL_STATE_LAND, 0);
        fighter->step++;
        fighter->step++;
        fighter->step++;
    }
}

/* After the hit: jumps off backwards. */
void pl_jack_mode12_phase2(Pl_3 *fighter)
{
    if (pl_step_motion((Fighter *)fighter)) {
        pl_start_motion((Fighter *)fighter, 1, -90);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->vel.x = -(math_cos_angle16(-fighter->rot.y + HEADING_BASE) * 5.0f);
        fighter->vel.z = -(math_sin_angle16(-fighter->rot.y + HEADING_BASE) * 5.0f);
        fighter->vel.y = 20.0f;
        fighter->acc.y = -1.0f;
        fighter->acc.x = fighter->acc.z = 0.0f;
        fighter->step++;
    }
}

/* Jack mode 12 phase 3: falls and lands */
void pl_jack_mode12_phase3(Pl_3 *fighter)
{
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
    pl_step_motion((Fighter *)fighter);
    if (fighter->vel.y < 0.0f && pl_landed((Fighter *)fighter, 0.0f)) {
        pl_change_state((Fighter *)fighter, PL_STATE_LAND, 0);
        fighter->step++;
    }
}

/* Waits for the end of the motion (second copy). */
void pl_jack_wait_anim_end_b(Pl_3 *fighter)
{
    if (pl_step_motion((Fighter *)fighter))
        pl_end_action_choose_state((Fighter *)fighter);
}

/* Move classes 7 and 12: the jump attack. */
void pl_jack_mode12_update(Pl_3 *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_jack_mode12_jump_at_opponent(fighter);
        break;
    case 1:
        pl_jack_mode12_phase1(fighter);
        break;
    case 2:
        pl_jack_mode12_phase2(fighter);
        break;
    case 3:
        pl_jack_mode12_phase3(fighter);
        break;
    case 4:
        pl_jack_wait_anim_end_b(fighter);
        break;
    }
}

/* Unused Jack stretch punch combo: after the start motion turns to the opponent and approaches at 10 units per
   frame. */
void pl_jack_stretch_combo_start(Pl_3 *fighter)
{
    fighter->ground_mode = GROUND_AIR;
    pl_apply_motion_translation((Fighter *)fighter);
    if (pl_step_motion((Fighter *)fighter)) {
        pl_start_motion((Fighter *)fighter, 1, -99);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->effect_flag_b = (fighter->effect_flag_b, 1);
        fighter->effect_flag_c = (fighter->effect_flag_c, 1);
        fighter->rot.y = (unsigned short)(fighter->rot.y + ANGLE_180);
        pl_turn_to_opponent((Fighter *)fighter, 0x1555);
        fighter->rot.y = pl_angle_to_opponent((Fighter *)fighter);
        fighter->ground_speed = fighter->opponent_dist;
        if (fighter->ground_speed <= 100.0f)
            fighter->ground_speed = 100.0f;
        if (fighter->ground_speed >= 500.0f)
            fighter->ground_speed = 500.0f;
        fighter->ground_speed = fighter->ground_speed - (200.0f - fighter->ground_speed) / 4.0f;
        fighter->ground_speed = fighter->ground_speed / 20.0f;
        fighter->vel.x = math_cos_angle16(-fighter->rot.y + HEADING_BASE) * 10.0f;
        fighter->vel.y = 0.0f;
        fighter->vel.z = math_sin_angle16(-fighter->rot.y + HEADING_BASE) * 10.0f;
        fighter->acc.x = fighter->acc.y = fighter->acc.z = 0.0f;
        fighter->timer = 5;
        fighter->step++;
    }
}

/* Unused Jack stretch punch combo: approaches for 5 frames. */
void pl_jack_stretch_combo_approach(Pl_3 *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
    if (--fighter->timer == 0) {
        fighter->timer = 3;
        fighter->step++;
    }
}

/* Unused Jack stretch punch combo: stretches arm A for 3 frames. */
void pl_jack_stretch_combo_stretch_a(Pl_3 *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
    fighter->mats[fighter->power_form][11].scale.y += 1.0f;
    fighter->mats[fighter->power_form][12].scale.z =
        1.0f / fighter->mats[fighter->power_form][11].scale.y;
    if (--fighter->timer == 0) {
        fighter->timer = 3;
        fighter->step++;
    }
}

/* Unused Jack stretch punch combo: holds the first punch for a few frames */
void pl_jack_stretch_combo_hold_a(Pl_3 *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
    if (--fighter->timer == 0) {
        fighter->timer = 3;
        fighter->step++;
    }
}

/* Unused Jack stretch punch combo: shortens arm A */
void pl_jack_stretch_combo_retract_a(Pl_3 *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
    fighter->mats[fighter->power_form][11].scale.y -= 0.59999996f;
    fighter->mats[fighter->power_form][12].scale.z =
        1.0f / fighter->mats[fighter->power_form][11].scale.y;
    if (--fighter->timer == 0) {
        fighter->timer = 2;
        fighter->step++;
    }
}
