/* @unit 0c07746c-0c07a1e4 @data 0c14f2e0-0c150230 -extra=a=400 -macsave=1 */
/* Gunrock: normal attacks, power attacks (gunrock_spN is attack_kind N), result pose, entrance, throws, and the
   script that makes his hands and feet grow while he strikes. */
#define OWN_fx_spawn_hit_effect
#define OWN_g_cam_yaw16
#define OWN_g_players
#define OWN_pl_get_hit_count_of_opponent
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    char pad0[13];
    signed char f0d;
} Sub72bc;
typedef struct Player Player;
struct Player {
    signed char active, visible;
    char pad2;
    signed char slot;
    signed char chara;
    char pad5[5];
    signed char step, step2;
    char pad12[3];
    signed char sub_state;
    char pad16[12];
    Player *opponent;
    Vec3 pos;
    Rot3 rot;
    Vec3 vel, acc, scale;
    char pad92[236 - 92];
    short timer, count_a, count_b, count_c;
    char pad244[261 - 244];
    signed char f105;
    char pad262[732 - 262];
    unsigned int held;
    char pad736[740 - 736];
    unsigned int pressed;
    char pad744[29086 - 744];
    unsigned short motion_frame;
    char pad29088[29092 - 29088];
    signed char motion_bank;
    unsigned char motion_id;
    char pad29094[29096 - 29094];
    unsigned char motion_dirty_a, motion_dirty_b, key_flags;
    char pad29099[29116 - 29099];
    signed char ground_mode;
    char pad29117[29165 - 29117];
    signed char cpu_controlled;
    char pad29166[29172 - 29166];
    short power_gauge;
    char pad29174[29214 - 29174];
    signed char mode_var;
    signed char move_class;
    char pad29216[29219 - 29216];
    signed char attack_kind;
    char pad29220[0x7238 - 29220];
    signed char move_slot;
    char pad7239[29256 - 0x7239];
    int target_yaw;
    char pad29260[29268 - 29260];
    float move_speed;
    char pad29272[29372 - 29272];
    Sub72bc sub;
};
typedef struct Obj Obj;
typedef struct Pl Pl;
struct Pl {
    char p0000[3];
    signed char slot; /* 0x0003 */
    signed char chara; /* 0x0004 */
    char p0005[3];
    signed char state; /* 0x0008 */
    signed char ctrl; /* 0x0009 */
    signed char step; /* 0x000A */
    signed char step2; /* 0x000B */
    signed char phase; /* 0x000C */
    char p000d[0x1C - 0x0D];
    Pl *opponent; /* 0x001C */
    Vec3 pos; /* 0x0020 */
    Rot3 rot; /* 0x002C */
    Vec3 vel; /* 0x0038 */
    Vec3 acc; /* 0x0044 */
    char p0050[0xEC - 0x50];
    short timer; /* 0x00EC */
    short count_a; /* 0x00EE */
    short count_b; /* 0x00F0 */
    short count_c; /* 0x00F2 */
    char p00f4[0x2D9 - 0xF4];
    signed char special_flag; /* 0x02D9 */
    char p02da[2];
    unsigned int held; /* 0x02DC */
    unsigned int held_prev;
    unsigned int pressed; /* 0x02E4 */
    char p02e8[0x300 - 0x2E8];
    Joint mats[8][20]; /* 0x0300 */
    char p7100[0x710B - 0x7100];
    signed char effect_flag_b; /* 0x710B */
    signed char effect_flag_c;
    char p710d[0x719E - 0x710D];
    unsigned short motion_frame; /* 0x719E */
    char p71a0[0x71A8 - 0x71A0];
    signed char motion_dirty_a; /* 0x71A8 */
    signed char motion_dirty_b;
    char p71aa[0x71BA - 0x71AA];
    signed char state_id; /* 0x71BA */
    char p71bb;
    signed char ground_mode; /* 0x71BC */
    char p71bd[0x71C8 - 0x71BD];
    Obj *near_obj; /* 0x71C8 */
    Obj *held_obj; /* 0x71CC */
    char p71d0[0x71ED - 0x71D0];
    signed char cpu_controlled; /* 0x71ED */
    char p71ee[0x71F1 - 0x71EE];
    signed char power_form; /* 0x71F1 */
    char p71f2[2];
    short power_gauge; /* 0x71F4 */
    char p71f6[0x7207 - 0x71F6];
    signed char cmd_a; /* 0x7207 */
    char p7208[0x720C - 0x7208];
    short throw_protect_timer; /* 0x720C */
    char p720e[0x721B - 0x720E];
    signed char jump_kind; /* 0x721B */
    signed char air_attack_count;
    char p721d[0x7236 - 0x721D];
    signed char held_kind; /* 0x7236 */
    char p7237;
    signed char move_slot; /* 0x7238 */
    char p7239[0x7248 - 0x7239];
    int target_yaw; /* 0x7248 */
    char p724c[0x72B2 - 0x724C];
    unsigned char f72b2; /* 0x72B2 */
    unsigned char f72b3;
    signed char vib_param[5]; /* 0x72B4 */
    char p72b9[0x72D0 - 0x72B9];
};
typedef struct Pl_4 Pl_4;
struct Pl_4 {
    unsigned char active, visible, cls;
    signed char slot;
    signed char chara;
    char p05[4];
    signed char ctrl, step, step2, f0c;
    char p0d[0x1C - 0x0D];
    Pl_4 *opponent;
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
    Pl_4 *hits[10];
    signed char nhits;
    char p145[0x294 - 0x145];
    Pl_4 *contacts[5];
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
    Pl_4 *held_obj;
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
    char p721b[0x721F - 0x721B];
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
typedef struct Pl_5 Pl_5;
struct Pl_5 {
    unsigned char active, visible, cls;
    signed char slot;
    signed char chara;
    char p05[4];
    signed char ctrl, step, step2, f0c;
    char p0d[0x1C - 0x0D];
    Pl_5 *opponent;
    Vec3 pos;
    Rot3 rot;
    Vec3 vel;
    Vec3 acc;
    char p50[0xEC - 0x50];
    short timer, count_a, count_b, count_c;
    char pf4[0x300 - 0xF4];
    Joint mats[8][20];
    char p6e00[0x71A8 - 0x7100];
    signed char motion_dirty_a, motion_dirty_b;
    char p71aa[0x71F1 - 0x71AA];
    signed char power_form;
    char p71f2[0x721E - 0x71F2];
    signed char attack_button;
    char p721f[0x72D0 - 0x721F];
};
/* Mode 11, modes 1 and 3, and the eight power attacks run by pl_gunrock_attack_state_update. */
typedef struct {
    float scale;
    float unk4;
} CharScaleEntry;
extern void (*g_pl_gunrock_start_action_tbl[])(Player *);
extern void (*g_pl_gunrock_update_action_tbl[])(Player *);
extern void pl_gunrock_mode01_03_enter(Player *);
extern void pl_gunrock_mode04_enter(Player *);
extern void pl_gunrock_mode01_03_update(Player *);
extern void pl_gunrock_mode04_update();
extern void pl_gunrock_mode08_09_update();
extern void pl_gunrock_mode11_update(Player *);
extern Pl_5 g_players[2];
extern int g_cam_yaw16;
extern CharScaleEntry k_gunrock_special5_scales[];
extern void pl_set_velocity_forward(Player *, float, int);
extern char hit_probe_step_two_lists(Fighter *, float, void *);
extern void pl_force_grounded_opponent_hit(Player *, int);
static void gunrock_sp5_dispatch(Player *p);
static void gunrock_sp7_dispatch(Player *p);
static void gunrock_sp2_dispatch(Player *p);
static void gunrock_sp4_dispatch(Player *p);
static void gunrock_sp6_dispatch(Player *p);
static void gunrock_sp8_dispatch(Player *p);
static void gunrock_sp1_dispatch(Player *p);
static void gunrock_sp3_dispatch(Player *p);

typedef struct Pl_5_tail Pl_5_tail;
extern int pl_get_hit_count_of_opponent(Player *);
extern void fx_spawn_hit_effect(void *, void *, signed char, int);
void pl_gunrock_start_motion_reset_slots(Pl_5_tail *p, char a, char b);
int pl_gunrock_step_scale_script(Pl_5_tail *p);
#define START_RESET(p, a, b) pl_gunrock_start_motion_reset_slots((Pl_5_tail *)(p), (a), (b))
#define STEP_SCALE(p) pl_gunrock_step_scale_script((Pl_5_tail *)(p))
/* Starts the attack of the current move class: 0 and 2 through the table of the moves, 1, 3, 4 and 11 are
   Gunrock's own, the others share the common enter functions. */
void pl_gunrock_state_enter(Player *fighter)
{
    switch (fighter->move_class) {
    case MOVE_CLASS_GROUND:
    case MOVE_CLASS_RUN:
        fighter->count_b = 0;
        g_pl_gunrock_start_action_tbl[fighter->move_slot](fighter);
        break;
    case MOVE_CLASS_AIR:
    case MOVE_CLASS_AIR_2:
        pl_gunrock_mode01_03_enter(fighter);
        break;
    case MOVE_CLASS_DIVE:
        pl_gunrock_mode04_enter(fighter);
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

/* The functions down to pl_gunrock_start_motion_14 each start the motion of one normal attack. */
void pl_gunrock_start_motion_16(Player *fighter)
{
    pl_gunrock_start_motion_reset_slots((Pl_5_tail *)fighter, 1, 16);
}

void pl_gunrock_start_motion_24(Player *fighter)
{
    pl_gunrock_start_motion_reset_slots((Pl_5_tail *)fighter, 1, 24);
}

/* Starts motion 19 with a push forward that dies down in 10 frames. */
void pl_gunrock_start_motion_19(Pl *fighter)
{
    pl_gunrock_start_motion_reset_slots((Pl_5_tail *)fighter, 1, 19);
    fighter->timer = 5;
    fighter->count_a = 13;
    fighter->vel.x = math_cos_angle16(-fighter->rot.y + HEADING_BASE) * 20.0f;
    fighter->vel.y = 0.0f;
    fighter->vel.z = math_sin_angle16(-fighter->rot.y + HEADING_BASE) * 20.0f;
    fighter->acc.x = -(math_cos_angle16(-fighter->rot.y + HEADING_BASE) * 2.0f);
    fighter->acc.y = 0.0f;
    fighter->acc.z = -(math_sin_angle16(-fighter->rot.y + HEADING_BASE) * 2.0f);
}

void pl_gunrock_start_motion_25(Pl *fighter)
{
    pl_gunrock_start_motion_reset_slots((Pl_5_tail *)fighter, 1, 25);
}

void pl_gunrock_start_motion_20(Pl *fighter)
{
    pl_gunrock_start_motion_reset_slots((Pl_5_tail *)fighter, 1, 20);
}

void pl_gunrock_start_motion_1(Pl *fighter)
{
    pl_gunrock_start_motion_reset_slots((Pl_5_tail *)fighter, 1, 1);
}

void pl_gunrock_start_motion_26(Pl *fighter)
{
    pl_gunrock_start_motion_reset_slots((Pl_5_tail *)fighter, 1, 26);
}

void pl_gunrock_start_motion_17(Pl *fighter)
{
    pl_gunrock_start_motion_reset_slots((Pl_5_tail *)fighter, 1, 17);
}

void pl_gunrock_start_motion_15(Pl *fighter)
{
    pl_gunrock_start_motion_reset_slots((Pl_5_tail *)fighter, 1, 15);
}

void pl_gunrock_start_motion_28(Pl *fighter)
{
    pl_gunrock_start_motion_reset_slots((Pl_5_tail *)fighter, 1, 28);
}

void pl_gunrock_start_motion_18(Pl *fighter)
{
    pl_gunrock_start_motion_reset_slots((Pl_5_tail *)fighter, 1, 18);
}

void pl_gunrock_start_motion_14(Pl *fighter)
{
    pl_gunrock_start_motion_reset_slots((Pl_5_tail *)fighter, 1, 14);
}

/* Runs the current attack by move class, in the same way as the start function. */
void pl_gunrock_state_update(Player *fighter)
{
    switch (fighter->move_class) {
    case MOVE_CLASS_GROUND:
    case MOVE_CLASS_RUN:
        g_pl_gunrock_update_action_tbl[fighter->move_slot](fighter);
        break;
    case MOVE_CLASS_AIR:
    case MOVE_CLASS_AIR_2:
        pl_gunrock_mode01_03_update(fighter);
        break;
    case MOVE_CLASS_DIVE:
        pl_gunrock_mode04_update(fighter);
        break;
    case MOVE_CLASS_THROW_OBJECT:
        pl_mode05_update((Fighter *)fighter);
        break;
    case MOVE_CLASS_KICK_OBJECT:
        pl_mode06_update((Fighter *)fighter);
        break;
    case MOVE_CLASS_POLE_JUMP:
        pl_mode07_update((Fighter *)fighter);
        break;
    case MOVE_CLASS_EDGE:
    case MOVE_CLASS_BAR:
        pl_gunrock_mode08_09_update(fighter);
        break;
    case MOVE_CLASS_POLE:
        pl_mode10_update((Fighter *)fighter);
        break;
    case MOVE_CLASS_WALL_RUN:
        pl_gunrock_mode11_update(fighter);
        break;
    case MOVE_CLASS_WALL_AIR:
        pl_mode12_update((Fighter *)fighter);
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
void pl_gunrock_update_action_default(Player *fighter)
{
    STEP_SCALE(fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->key_flags) {
        pl_end_action_choose_state((Fighter *)fighter);
    }
}

/* Same for the move with motion 19, which also has a speed of its own. */
void pl_gunrock_update_action_2(Player *fighter)
{
    STEP_SCALE(fighter);
    if (fighter->count_a) {
        fighter->count_a--;
    } else if (--fighter->timer >= 0) {
        pl_apply_velocity((Fighter *)fighter);
        pl_apply_acceleration((Fighter *)fighter);
    }
    if (fighter->key_flags) {
        pl_end_action_choose_state((Fighter *)fighter);
    }
}

/* Mode 4: a hop up before the dive. */
void pl_gunrock_mode04_enter(Player *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, MOT_DIVE);
    fighter->vel.x = fighter->vel.z = fighter->acc.x = fighter->acc.z = 0.0f;
    fighter->vel.y = 40.0f;
    fighter->acc.y = -2.8f;
    fighter->timer = 18;
}

/* Gunrock mode 4 phase 0: rises, then drops straight down */
void pl_gunrock_mode04_phase0(Pl_4 *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
    if (--fighter->timer == 0) {
        fighter->vel.x = fighter->vel.z = fighter->acc.x = fighter->acc.z = 0.0f;
        fighter->vel.y = -20.0f;
        fighter->acc.y = -2.0f;
        fighter->timer = 10;
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        snd_play_side_se(fighter->slot, 9);
        snd_play_char_voice((Fighter *)fighter, 4);
        fighter->step++;
    }
}

/* Dive: drifts toward an opponent within 200 units. A hit or the ground ends it. */
void pl_gunrock_mode04_phase1(Pl_4 *fighter)
{
    pl_step_motion((Fighter *)fighter);
    if (g_fighter_distance < 200.0f) {
        fighter->pos.x += (fighter->opponent->pos.x - fighter->pos.x) / 8.0f;
        fighter->pos.z += (fighter->opponent->pos.z - fighter->pos.z) / 8.0f;
    }
    if (fighter->hit_count) {
        if ((signed char)pl_get_hit_count_of_opponent((Player *)fighter)) {
            fighter->step++;
            return;
        }
    }
    if (pl_landed((Fighter *)fighter, 0.0f)) {
        fighter->step++;
        return;
    }
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
}

/* Falls the rest of the way. The landing shakes the camera. */
void pl_gunrock_mode04_phase2(Pl_4 *fighter)
{
    pl_step_motion((Fighter *)fighter);
    if (fighter->vel.y < 0.0f && pl_landed((Fighter *)fighter, 0.0f)) {
        cam_set_shake_ramp(30, 20);
        pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, MOT_DIVE_NEXT);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        pl_spawn_floor_impact(fighter);
        fighter->step++;
        return;
    }
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
}

/* Impact motion, then rolls forward. */
void pl_gunrock_mode04_phase3(Pl_4 *fighter)
{
    if (pl_step_motion((Fighter *)fighter)) {
        fighter->vel.x = math_cos_angle16(HEADING_BASE - fighter->rot.y) * 8.0f;
        fighter->vel.y = 0.0f;
        fighter->vel.z = math_sin_angle16(HEADING_BASE - fighter->rot.y) * 8.0f;
        pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, MOT_DIVE_END);
        fighter->step++;
    }
}

/* Rolls to the end of the motion. */
void pl_gunrock_mode04_phase4(Pl_4 *fighter)
{
    if (pl_step_motion((Fighter *)fighter)) {
        pl_end_action_choose_state((Fighter *)fighter);
        return;
    }
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
}

/* Gunrock mode 4 phase dispatcher */
void pl_gunrock_mode04_update(Pl_4 *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_gunrock_mode04_phase0(fighter);
        break;
    case 1:
        pl_gunrock_mode04_phase1(fighter);
        break;
    case 2:
        pl_gunrock_mode04_phase2(fighter);
        break;
    case 3:
        pl_gunrock_mode04_phase3(fighter);
        break;
    case 4:
        pl_gunrock_mode04_phase4(fighter);
        break;
    }
}

/* End of the wind-up: moves to the place the body has reached in the motion and drops from there. */
void pl_gunrock_mode08_09_update_v0(Pl_5 *fighter)
{
    if (pl_step_motion((Fighter *)fighter)) {
        float dist = g_fighter_distance;
        if (dist >= 200.0f) {
            dist = 200.0f;
        }
        if (dist == 0.0f) {
            dist = 0.01f;
        }
        fighter->vel.x = fighter->vel.z = 0.0f;
        fighter->acc.x = fighter->acc.z = 0.0f;
        fighter->vel.y = -20.0f;
        fighter->acc.y = -2.0f;
        pl_start_motion((Fighter *)fighter, 1, (signed char)163);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        thunk_math_mat_get_translate(
            &g_players[fighter->slot].mats[g_players[fighter->slot].power_form][2], &fighter->pos);
        fighter->timer = 40;
        fighter->count_a = 4;
        fighter->step++;
    }
}

/* Falls. Both arms grow by 30 percent after 4 frames, and the landing shakes the camera. */
void pl_gunrock_mode08_09_update_v1(Pl_5 *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
    if (--fighter->count_a == 0) {
        fighter->mats[fighter->power_form][6].scale.x *= 1.3f;
        fighter->mats[fighter->power_form][6].scale.y *= 1.3f;
        fighter->mats[fighter->power_form][6].scale.z *= 1.3f;
        fighter->mats[fighter->power_form][10].scale.x *= 1.3f;
        fighter->mats[fighter->power_form][10].scale.y *= 1.3f;
        fighter->mats[fighter->power_form][10].scale.z *= 1.3f;
    }
    if (pl_landed((Fighter *)fighter, 0.0f)) {
        pl_start_motion((Fighter *)fighter, 1, (signed char)164);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        cam_set_shake_ramp(20, 20);
        pl_spawn_floor_impact(fighter);
        fighter->count_a = 0;
        fighter->step++;
    }
}

/* Gunrock modes 8 and 9: shrinks both arms back while the motion ends */
void pl_gunrock_mode08_09_shrink_arms(Pl_5 *fighter)
{
    if (++fighter->count_a > 19 && fighter->count_a < 25) {
        fighter->mats[fighter->power_form][6].scale.x -= 0.049999997f;
        fighter->mats[fighter->power_form][6].scale.y -= 0.049999997f;
        fighter->mats[fighter->power_form][6].scale.z -= 0.049999997f;
        fighter->mats[fighter->power_form][10].scale.x -= 0.049999997f;
        fighter->mats[fighter->power_form][10].scale.y -= 0.049999997f;
        fighter->mats[fighter->power_form][10].scale.z -= 0.049999997f;
    }
    if (pl_step_motion((Fighter *)fighter)) {
        pl_end_action_choose_state((Fighter *)fighter);
        return;
    }
    pl_apply_motion_translation((Fighter *)fighter);
}

/* Gunrock modes 8 and 9: phase dispatcher of variant 0 */
void pl_gunrock_mode08_09_phase_dispatch(Pl_5 *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_gunrock_mode08_09_update_v0(fighter);
        break;
    case 1:
        pl_gunrock_mode08_09_update_v1(fighter);
        break;
    case 2:
        pl_gunrock_mode08_09_shrink_arms(fighter);
        break;
    }
}

/* Gunrock modes 8 and 9: picks the update variant */
void pl_gunrock_mode08_09_update(Pl_5 *fighter)
{
    switch (fighter->attack_button) {
    case ATTACK_BUTTON_X:
        pl_gunrock_mode08_09_phase_dispatch(fighter);
        break;
    case ATTACK_BUTTON_Y:
        pl_mode08_09_update_v1((Fighter *)fighter);
        break;
    }
}

/* End of the push off the wall: turns around and flies forward. */
void pl_gunrock_mode11_phase0(Player *fighter)
{
    if (pl_step_motion((Fighter *)fighter)) {
        pl_start_motion((Fighter *)fighter, 1, -99);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->rot.y = (unsigned short)(fighter->rot.y + ANGLE_180);
        pl_turn_to_opponent((Fighter *)fighter, 0x1555);
        pl_set_velocity_forward(fighter, 40.0f, 44);
        fighter->step++;
    }
}

/* Flies until the timer or the motion ends. */
void pl_gunrock_mode11_phase1(Player *fighter)
{
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
    if (pl_step_motion((Fighter *)fighter) || --fighter->timer == 0) {
        fighter->step++;
    }
}

/* Waits for the end of the motion. */
void pl_gunrock_wait_anim_end(Player *fighter)
{
    if (pl_step_motion((Fighter *)fighter)) {
        pl_end_action_choose_state((Fighter *)fighter);
    }
}

/* Gunrock mode 11 phase dispatcher */
void pl_gunrock_mode11_update(Player *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_gunrock_mode11_phase0(fighter);
        break;
    case 1:
        pl_gunrock_mode11_phase1(fighter);
        break;
    case 2:
        pl_gunrock_wait_anim_end(fighter);
        break;
    }
}

/* Modes 1 and 3, variant 0: a blow in the air. */
void pl_gunrock_mode01_03_enter_v0(Player *fighter)
{
    START_RESET(fighter, 1, 10);
}

/* Strikes while the jump goes on, until the motion or the landing ends it. */
void pl_gunrock_mode01_03_update_v0(Player *fighter)
{
    if (fighter->vel.y <= 0.0f && pl_landed((Fighter *)fighter, 0.0f)) {
        pl_change_state((Fighter *)fighter, PL_STATE_LAND, 0);
        return;
    }
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
    if (STEP_SCALE(fighter)) {
        pl_end_action_choose_state((Fighter *)fighter);
    }
}

/* Modes 1 and 3, variant 1: the dive. */
void pl_gunrock_mode01_03_enter_v1(Player *fighter)
{
    START_RESET(fighter, 1, 12);
    fighter->timer = 8;
}

/* Dive from a jump. After 8 frames he shoots forward and down (class 3 keeps the speed of the jump on top). A wall throws him back, and a hit count of 2 would as well; both end in a fall to the ground. */
void pl_gunrock_mode01_03_update_v1(Player *fighter)
{
    int hit;

    switch (fighter->step) {
    case 0:
        STEP_SCALE(fighter);
        if (--fighter->timer == 0) {
            fighter->vel.y = -20.0f;
            fighter->acc.y = 0.0f;
            if (fighter->move_class == MOVE_CLASS_AIR_2) {
                fighter->vel.x += math_cos_angle16(HEADING_BASE - fighter->rot.y) * 20.0f;
                fighter->vel.z += math_sin_angle16(HEADING_BASE - fighter->rot.y) * 20.0f;
            } else {
                fighter->vel.x = math_cos_angle16(HEADING_BASE - fighter->rot.y) * 20.0f;
                fighter->vel.z = math_sin_angle16(HEADING_BASE - fighter->rot.y) * 20.0f;
            }
            fighter->step++;
        }
        break;
    case 1:
        STEP_SCALE(fighter);
        hit = pl_get_hit_count_of_opponent(fighter);
        if (!(char)hit) {
            if (hit_probe_step_two_lists((Fighter *)fighter, 0.0f, &fighter->move_speed)) {
                pl_start_motion((Fighter *)fighter, 2, -51);
                fighter->timer = 3;
                fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
                fighter->vel.x = -(math_cos_angle16(HEADING_BASE - fighter->rot.y) * 6.0f);
                fighter->vel.z = -(math_sin_angle16(HEADING_BASE - fighter->rot.y) * 6.0f);
                fighter->vel.y = 15.0f;
                fighter->acc.y = -1.2249999f;
                fighter->acc.x = fighter->acc.z = 0.0f;
                fighter->step++;
                break;
            }
        }
        if ((char)hit == 2) {
            pl_start_motion((Fighter *)fighter, MOT_BANK_BASIC, MOT_FALL_AFTER_MOVE);
            fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
            fighter->vel.x = -(math_cos_angle16(HEADING_BASE - fighter->rot.y) * 4.5f);
            fighter->vel.z = -(math_sin_angle16(HEADING_BASE - fighter->rot.y) * 4.5f);
            fighter->vel.y = 14.0f;
            fighter->acc.y = -2.5f;
            fighter->acc.x = fighter->acc.z = 0.0f;
            fighter->step = 3;
            return;
        }
        if (pl_landed((Fighter *)fighter, 0.0f)) {
            pl_change_state((Fighter *)fighter, PL_STATE_LAND, 0);
            return;
        }
        pl_apply_velocity((Fighter *)fighter);
        pl_apply_acceleration((Fighter *)fighter);
        break;
    case 2:
        if (STEP_SCALE(fighter) || --fighter->timer == 0) {
            fighter->step++;
        }
        break;
    case 3:
        STEP_SCALE(fighter);
        if (fighter->vel.y < 0.0f && pl_landed((Fighter *)fighter, 0.0f)) {
            pl_change_state((Fighter *)fighter, PL_STATE_LAND, 0);
            return;
        }
        pl_apply_velocity((Fighter *)fighter);
        pl_apply_acceleration((Fighter *)fighter);
        break;
    }
}

/* Modes 1 and 3: picks the start by variant. */
void pl_gunrock_mode01_03_enter(Player *fighter)
{
    switch (fighter->mode_var) {
    case 0:
        pl_gunrock_mode01_03_enter_v0(fighter);
        break;
    case 1:
        pl_gunrock_mode01_03_enter_v1(fighter);
        break;
    }
}

/* Gunrock modes 1 and 3: picks the update variant */
void pl_gunrock_mode01_03_update(Player *fighter)
{
    switch (fighter->mode_var) {
    case 0:
        pl_gunrock_mode01_03_update_v0(fighter);
        break;
    case 1:
        pl_gunrock_mode01_03_update_v1(fighter);
        break;
    }
}

/* The power attacks: runs the step machine of the attack kind. 1 and 3 are the spark on the ground and in the air,
   2 and 4 the quake, 5 and 7 the giant run, 6 and 8 the quake with a rain of rocks. */
void pl_gunrock_attack_state_update(Player *fighter)
{
    switch (fighter->attack_kind) {
    case POWER_ATTACK_GROUND_X:
        gunrock_sp1_dispatch(fighter);
        break;
    case POWER_ATTACK_GROUND_Y:
        gunrock_sp2_dispatch(fighter);
        break;
    case POWER_ATTACK_AIR_X:
        gunrock_sp3_dispatch(fighter);
        break;
    case POWER_ATTACK_AIR_Y:
        gunrock_sp4_dispatch(fighter);
        break;
    case POWER_CHORD_GROUND_X:
        gunrock_sp5_dispatch(fighter);
        break;
    case POWER_CHORD_GROUND_Y:
        gunrock_sp6_dispatch(fighter);
        break;
    case POWER_CHORD_AIR_X:
        gunrock_sp7_dispatch(fighter);
        break;
    case POWER_CHORD_AIR_Y:
        gunrock_sp8_dispatch(fighter);
        break;
    }
}

/* Starts the pose. The three counters are the frames of the next steps. */
static void gunrock_sp5_p0(Player *fighter)
{
    Sub72bc *sub = &fighter->sub;
    signed char one;

    fighter->step2++;
    fighter->vel.x = fighter->vel.z = fighter->vel.y = 0.0f;
    fighter->acc.x = fighter->acc.z = fighter->acc.y = 0.0f;
    fighter->ground_mode = GROUND_STAND;
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 96);
    fighter->motion_dirty_a = fighter->motion_dirty_b = (one = 1);
    sub->f0d = one;
    fighter->timer = 48;
    fighter->count_a = 58;
    fighter->count_b = 65;
    fighter->count_c = 111;
    fighter->sub_state = 0;
}

/* Both fighters freeze after 48 frames. */
static void gunrock_sp5_p1(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (--fighter->timer == 0) {
        pl_start_hit_freeze(fighter, 0);
        fx_spawn_18((GameObject *)fighter, 0);
        snd_play_char_voice((Fighter *)fighter, 28);
        fighter->step2++;
    }
    fighter->count_a--;
    fighter->count_b--;
    fighter->count_c--;
}

/* Grows by 0.1 per frame for 10 frames. */
static void gunrock_sp5_p2(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    fighter->scale.x += 0.099999994f;
    fighter->scale.y += 0.099999994f;
    fighter->scale.z += 0.099999994f;
    if (--fighter->count_a == 0) {
        fighter->step2++;
    }
    fighter->count_b--;
    fighter->count_c--;
}

/* Settles a little smaller for 7 frames. */
static void gunrock_sp5_p3(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    fighter->scale.x -= 0.0099999998f;
    fighter->scale.y -= 0.0099999998f;
    fighter->scale.z -= 0.0099999998f;
    if (--fighter->count_b == 0) {
        fighter->step2++;
    }
    fighter->count_c--;
}

/* End of the pose: starts to run, for 126 frames. */
static void gunrock_sp5_p4(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (--fighter->count_c == 0) {
        obj_set_record_char((GameObject *)fighter, 112);
        snd_play_char_voice((Fighter *)fighter, 48);
        fighter->vel.x = math_cos_angle16(HEADING_BASE - fighter->rot.y) * 20.0f;
        fighter->vel.y = 0.0f;
        fighter->vel.z = math_sin_angle16(HEADING_BASE - fighter->rot.y) * 20.0f;
        fighter->timer = 126;
        fighter->count_a = 10;
        fighter->count_c = 10;
        fighter->step2++;
    }
}

/* The giant run. The stick steers, A jumps, and each step makes dust and shakes the camera. The hit record is
   renewed every 10 frames, so that he can hit again and again. A CPU player runs at the opponent and jumps every
   32 frames. sub_state 16 starts a jump, 17 is in the air, 0 on the ground. */
static void gunrock_sp5_p5(Player *fighter)
{
    fighter->timer--;
    pl_step_motion((Fighter *)fighter);
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
    if (--fighter->count_a == 0) {
        fighter->count_a = 10;
        obj_set_record_char((GameObject *)fighter, 112);
    }
    switch (fighter->sub_state) {
    case 16:
        fighter->vel.y = 38.699997f;
        fighter->acc.y = -2.0f;
        fighter->sub_state++;
        fighter->ground_mode = GROUND_AIR;
    case 17:
        if (fighter->vel.y < 0.0f && pl_landed((Fighter *)fighter, 0.0f)) {
            cam_set_shake_ramp(20, 10);
            fighter->vel.y = 0.0f;
            fighter->ground_mode = GROUND_STAND;
            fighter->sub_state = 0;
        }
        break;
    default:
        if (fighter->pressed & BTN_A) {
            fighter->sub_state = 16;
        }
        if (pl_no_ground((Fighter *)fighter)) {
            pl_apply_gravity((Fighter *)fighter);
            break;
        }
        fx_spawn_17((GameObject *)fighter, 1);
        if (--fighter->count_c == 0) {
            fighter->count_c = 10;
            cam_set_shake_ramp(10, 10);
            fx_spawn_double_ring(fighter->slot, &fighter->pos);
        }
        if (hit_probe_step_by_velocity(fighter, 60.0f, &fighter->move_speed) == 2) {
            fighter->pos.y += fighter->move_speed;
        }
        if (fighter->held & BTN_DIRS) {
            fighter->target_yaw = pl_stick_dir_angle((Fighter *)fighter) + g_cam_yaw16;
            fighter->rot.y = fighter->target_yaw;
        }
        if (fighter->cpu_controlled) {
            int x;
            fighter->rot.y = pl_angle_to_opponent((Fighter *)fighter);
            x = fighter->timer;
            if ((unsigned char)(x & 31) == 0) {
                fighter->sub_state = 16;
            }
        }
        fighter->vel.x = math_cos_angle16(HEADING_BASE - fighter->rot.y) * 16.0f;
        fighter->vel.y = 0.0f;
        fighter->vel.z = math_sin_angle16(HEADING_BASE - fighter->rot.y) * 16.0f;
        if (game_is_battle_active() == 0) {
            fighter->timer = 0;
        }
        if (fighter->timer <= 0) {
            pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 97);
            fighter->step2++;
        }
        break;
    }
}

/* Shrinks back to the normal size. */
static void gunrock_sp5_p6(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->scale.x <= k_gunrock_special5_scales[fighter->chara].scale) {
        pl_reset_scale((Fighter *)fighter);
    } else {
        fighter->scale.x -= 0.099999994f;
        fighter->scale.y -= 0.099999994f;
        fighter->scale.z -= 0.099999994f;
    }
    if (fighter->key_flags) {
        fighter->step2++;
    }
}

/* Ends the attack. */
static void gunrock_sp5_p7(Player *fighter)
{
    fighter->attack_kind = 0;
    pl_end_action_choose_state((Fighter *)fighter);
}

/* Power attack 5, the giant run: phase dispatcher. */
static void gunrock_sp5_dispatch(Player *fighter)
{
    switch (fighter->step2) {
    case 0:
        gunrock_sp5_p0(fighter);
        break;
    case 1:
        gunrock_sp5_p1(fighter);
        break;
    case 2:
        gunrock_sp5_p2(fighter);
        break;
    case 3:
        gunrock_sp5_p3(fighter);
        break;
    case 4:
        gunrock_sp5_p4(fighter);
        break;
    case 5:
        gunrock_sp5_p5(fighter);
        break;
    case 6:
        gunrock_sp5_p6(fighter);
        break;
    case 7:
        gunrock_sp5_p7(fighter);
        break;
    }
}

/* Same start as attack 5, but in the air: sub_state 16 makes the run begin with a jump. */
static void gunrock_sp7_p0(Player *fighter)
{
    fighter->step2++;
    fighter->vel.x = fighter->vel.z = fighter->vel.y = 0.0f;
    fighter->acc.x = fighter->acc.z = fighter->acc.y = 0.0f;
    fighter->ground_mode = GROUND_AIR;
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 96);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->timer = 48;
    fighter->count_a = 58;
    fighter->count_b = 65;
    fighter->count_c = 111;
    fighter->sub_state = 16;
}

/* Power attack 7: attack 5 started in the air. Only the first phase differs. */
static void gunrock_sp7_dispatch(Player *fighter)
{
    switch (fighter->step2) {
    case 0:
        gunrock_sp7_p0(fighter);
        break;
    case 1:
        gunrock_sp5_p1(fighter);
        break;
    case 2:
        gunrock_sp5_p2(fighter);
        break;
    case 3:
        gunrock_sp5_p3(fighter);
        break;
    case 4:
        gunrock_sp5_p4(fighter);
        break;
    case 5:
        gunrock_sp5_p5(fighter);
        break;
    case 6:
        gunrock_sp5_p6(fighter);
        break;
    case 7:
        gunrock_sp5_p7(fighter);
        break;
    }
}

/* Crouches and spends 480 gauge. */
static void gunrock_sp2_p0(Player *fighter)
{
    fighter->step2++;
    fighter->vel.x = fighter->vel.z = fighter->vel.y = 0.0f;
    fighter->acc.x = fighter->acc.z = fighter->acc.y = 0.0f;
    fighter->ground_mode = GROUND_STAND;
    pl_start_motion((Fighter *)fighter, 1, -112);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    if ((fighter->power_gauge -= 480.0f) < 0)
        fighter->power_gauge = 0;
}

/* Jumps high. */
static void gunrock_sp2_p1(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->key_flags) {
        fighter->vel.y = 77.399994f;
        fighter->acc.y = -4.0f;
        pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 100);
        fighter->ground_mode = GROUND_AIR;
        snd_play_char_voice((Fighter *)fighter, 25);
        fighter->step2++;
    }
}

/* Lands with a quake that hits the opponent anywhere on the stage, if on the ground. */
static void gunrock_sp2_p2(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
    if (fighter->vel.y < 0.0f && pl_landed((Fighter *)fighter, 0.0f)) {
        cam_set_shake_ramp(60, 60);
        fx_spawn_19((GameObject *)fighter, 0);
        fighter->vel.y = 0.0f;
        fighter->acc.y = 0.0f;
        fighter->ground_mode = GROUND_STAND;
        pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 101);
        pl_force_grounded_opponent_hit(fighter, 115);
        fighter->timer = 20;
        fighter->step2++;
    }
}

/* Second wave after 20 frames, and dust under an opponent who is thrown up by the quake (motion 173 of bank 2). */
static void gunrock_sp2_p3(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->motion_frame == 1) {
        pl_spawn_floor_impact(fighter);
    }
    if (--fighter->timer == 0) {
        fx_spawn_19((GameObject *)fighter, 1);
    }
    if (((fighter->opponent->motion_bank << 8) + fighter->opponent->motion_id) ==
        MOTION(MOT_BANK_COMMON, MOT_LAUNCH_UP_FRONT)) {
        fx_spawn_17((GameObject *)fighter, 3);
        fx_spawn_hit_effect(&fighter->opponent->pos, &fighter->rot, 1 - fighter->slot, 1);
    }
    if (fighter->key_flags) {
        pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 103);
        fighter->step2++;
    }
}

/* Gets up. */
static void gunrock_sp2_p4(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->key_flags) {
        fighter->step2++;
    }
}

/* Ends the attack. */
static void gunrock_sp2_p5(Player *fighter)
{
    fighter->attack_kind = 0;
    pl_end_action_choose_state((Fighter *)fighter);
}

/* Rises higher from the air, without the crouch, and spends 480 gauge. */
static void gunrock_sp4_p0(Player *fighter)
{
    fighter->step2++;
    fighter->vel.y = 77.399994f;
    fighter->acc.y = -4.0f;
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 100);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    if ((fighter->power_gauge -= 480.0f) < 0)
        fighter->power_gauge = 0;
    snd_play_char_voice((Fighter *)fighter, 25);
}

/* Power attack 2, the quake: phase dispatcher. */
static void gunrock_sp2_dispatch(Player *fighter)
{
    switch (fighter->step2) {
    case 0:
        gunrock_sp2_p0(fighter);
        break;
    case 1:
        gunrock_sp2_p1(fighter);
        break;
    case 2:
        gunrock_sp2_p2(fighter);
        break;
    case 3:
        gunrock_sp2_p3(fighter);
        break;
    case 4:
        gunrock_sp2_p4(fighter);
        break;
    case 5:
        gunrock_sp2_p5(fighter);
        break;
    }
}

/* Power attack 4: attack 2 started in the air. */
static void gunrock_sp4_dispatch(Player *fighter)
{
    switch (fighter->step2) {
    case 0:
        gunrock_sp4_p0(fighter);
        break;
    case 1:
        gunrock_sp2_p2(fighter);
        break;
    case 2:
        gunrock_sp2_p3(fighter);
        break;
    case 3:
        gunrock_sp2_p4(fighter);
        break;
    case 4:
        gunrock_sp2_p5(fighter);
        break;
    }
}

/* Crouches. */
static void gunrock_sp6_p0(Player *fighter)
{
    fighter->step2++;
    fighter->vel.x = fighter->vel.z = fighter->vel.y = 0.0f;
    fighter->acc.x = fighter->acc.z = fighter->acc.y = 0.0f;
    fighter->ground_mode = GROUND_STAND;
    pl_start_motion((Fighter *)fighter, 1, -112);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    snd_play_char_voice((Fighter *)fighter, 27);
}

/* Jumps high. */
static void gunrock_sp6_p1(Player *fighter)
{
    fighter->f105 = 2;
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->key_flags) {
        fighter->vel.y = 77.399994f;
        fighter->acc.y = -4.0f;
        pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 100);
        fighter->ground_mode = GROUND_AIR;
        fighter->step2++;
    }
}

/* Rises to the top of the jump. */
static void gunrock_sp6_p2(Player *fighter)
{
    fighter->f105 = 2;
    pl_step_motion((Fighter *)fighter);
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
    if (fighter->vel.y < 0.0f) {
        pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 99);
        fighter->timer = 24;
        fighter->step2++;
    }
}

/* Poses in the air; both fighters freeze after 24 frames. */
static void gunrock_sp6_p3(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (--fighter->timer == 0) {
        pl_start_hit_freeze(fighter, 0);
    }
    if (fighter->key_flags) {
        pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 100);
        fighter->step2++;
    }
}

/* Falls and lands with a quake that hits the opponent anywhere on the ground. */
static void gunrock_sp6_p4(Player *fighter)
{
    Vec3 pos;

    pl_step_motion((Fighter *)fighter);
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
    if (fighter->vel.y < 0.0f && pl_landed((Fighter *)fighter, 0.0f)) {
        cam_set_shake_ramp(60, 60);
        pos = fighter->pos;
        pos.y += 50.0f;
        fx_spawn_spark_rings(fighter->slot, &pos, 2.0f, 150.0f);
        fx_spawn_19((GameObject *)fighter, 0);
        fighter->vel.y = 0.0f;
        fighter->acc.y = 0.0f;
        fighter->ground_mode = GROUND_STAND;
        pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 101);
        pl_force_grounded_opponent_hit(fighter, 115);
        fighter->timer = 20;
        fighter->step2++;
    }
}

/* A wave every 20 frames until the motion ends, then the first rock. */
static void gunrock_sp6_p5(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->motion_frame == 1) {
        pl_spawn_floor_impact(fighter);
    }
    if (--fighter->timer == 0) {
        fighter->timer = 20;
        fx_spawn_19((GameObject *)fighter, 1);
    }
    if (((fighter->opponent->motion_bank << 8) + fighter->opponent->motion_id) ==
        MOTION(MOT_BANK_COMMON, MOT_LAUNCH_UP_FRONT)) {
        fx_spawn_17((GameObject *)fighter, 3);
        fx_spawn_hit_effect(&fighter->opponent->pos, &fighter->rot, 1 - fighter->slot, 1);
    }
    if (fighter->key_flags) {
        pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 102);
        snd_play_char_voice((Fighter *)fighter, 26);
        fx_spawn_gunrock_rock((Fighter *)fighter, 127);
        fighter->timer = 90;
        fighter->count_a = 10;
        fighter->count_b = 12;
        fighter->count_c = 0;
        fighter->step2++;
    }
}

/* Rain of rocks for 90 frames, one every 4 frames. Most fall at random places around Gunrock; every fourth or fifth (number 127) comes down on an opponent within 500 units. */
static void gunrock_sp6_p6(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (--fighter->count_b == 0) {
        cam_set_shake_ramp(10, 10);
        pl_spawn_floor_impact(fighter);
        fighter->count_b = 12;
    }
    if (--fighter->count_a == 0) {
        switch (fighter->count_c) {
        case 4:
        case 9:
        case 13:
        case 18:
        case 23:
            fx_spawn_gunrock_rock((Fighter *)fighter, 127);
            break;
        default:
            fx_spawn_gunrock_rock((Fighter *)fighter, fighter->count_c);
            break;
        }
        fighter->count_c++;
        fighter->count_a = 4;
    }
    if (--fighter->timer == 0) {
        pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 103);
        fighter->step2++;
    }
}

/* Waits for the end of the motion. */
static void gunrock_sp6_p7(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->key_flags) {
        fighter->step2++;
    }
}

/* Ends the attack. */
static void gunrock_sp6_p8(Player *fighter)
{
    fighter->attack_kind = 0;
    pl_end_action_choose_state((Fighter *)fighter);
}

/* Rises higher from the air, without the crouch. */
static void gunrock_sp8_p0(Player *fighter)
{
    fighter->step2++;
    fighter->vel.y = 77.399994f;
    fighter->acc.y = -4.0f;
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 100);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    snd_play_char_voice((Fighter *)fighter, 27);
}

/* Power attack 6, quake and rocks: phase dispatcher. */
static void gunrock_sp6_dispatch(Player *fighter)
{
    switch (fighter->step2) {
    case 0:
        gunrock_sp6_p0(fighter);
        break;
    case 1:
        gunrock_sp6_p1(fighter);
        break;
    case 2:
        gunrock_sp6_p2(fighter);
        break;
    case 3:
        gunrock_sp6_p3(fighter);
        break;
    case 4:
        gunrock_sp6_p4(fighter);
        break;
    case 5:
        gunrock_sp6_p5(fighter);
        break;
    case 6:
        gunrock_sp6_p6(fighter);
        break;
    case 7:
        gunrock_sp6_p7(fighter);
        break;
    case 8:
        gunrock_sp6_p8(fighter);
        break;
    }
}

/* Power attack 8: attack 6 started in the air. */
static void gunrock_sp8_dispatch(Player *fighter)
{
    switch (fighter->step2) {
    case 0:
        gunrock_sp8_p0(fighter);
        break;
    case 1:
        gunrock_sp6_p2(fighter);
        break;
    case 2:
        gunrock_sp6_p3(fighter);
        break;
    case 3:
        gunrock_sp6_p4(fighter);
        break;
    case 4:
        gunrock_sp6_p5(fighter);
        break;
    case 5:
        gunrock_sp6_p6(fighter);
        break;
    case 6:
        gunrock_sp6_p7(fighter);
        break;
    case 7:
        gunrock_sp6_p8(fighter);
        break;
    }
}

/* Spends 240 gauge and turns to the opponent. */
static void gunrock_sp1_p0(Player *fighter)
{
    fighter->step2++;
    fighter->vel.x = fighter->vel.z = fighter->vel.y = 0.0f;
    fighter->acc.x = fighter->acc.z = fighter->acc.y = 0.0f;
    fighter->ground_mode = GROUND_STAND;
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 105);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    if ((fighter->power_gauge -= 240.0f) < 0)
        fighter->power_gauge = 0;
    fighter->rot.y = pl_angle_to_opponent((Fighter *)fighter);
    fighter->timer = 13;
    fighter->count_a = 23;
}

/* Fires the spark after 23 frames. */
static void gunrock_sp1_p1(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (--fighter->timer == 0) {
    }
    if (--fighter->count_a == 0) {
        fx_spawn_gunrock_spark((GameObject *)fighter, 0);
        snd_play_char_voice((Fighter *)fighter, 25);
    }
    if (fighter->key_flags) {
        fighter->step2++;
    }
}

/* Ends the attack. */
static void gunrock_sp1_p2(Player *fighter)
{
    fighter->attack_kind = 0;
    pl_end_action_choose_state((Fighter *)fighter);
}

/* Power attack 1, the spark from the ground: phase dispatcher. */
static void gunrock_sp1_dispatch(Player *fighter)
{
    switch (fighter->step2) {
    case 0:
        gunrock_sp1_p0(fighter);
        break;
    case 1:
        gunrock_sp1_p1(fighter);
        break;
    case 2:
        gunrock_sp1_p2(fighter);
        break;
    }
}

/* Stops in the air, spends 240 gauge and turns to the opponent. */
static void gunrock_sp3_p0(Player *fighter)
{
    fighter->step2++;
    fighter->vel.x = fighter->vel.z = fighter->vel.y = 0.0f;
    fighter->acc.x = fighter->acc.z = fighter->acc.y = 0.0f;
    pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, 104);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    if ((fighter->power_gauge -= 240.0f) < 0)
        fighter->power_gauge = 0;
    fighter->rot.y = pl_angle_to_opponent((Fighter *)fighter);
    fighter->timer = 5;
    fighter->count_a = 19;
    fighter->count_b = 37;
}

/* Fires the spark after 19 frames and starts to fall after 37. */
static void gunrock_sp3_p1(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (--fighter->timer == 0) {
    }
    if (--fighter->count_a == 0) {
        fx_spawn_gunrock_spark((GameObject *)fighter, 1);
        snd_play_char_voice((Fighter *)fighter, 25);
    }
    if (--fighter->count_b == 0) {
        fighter->vel.y = -12.0f;
        fighter->acc.y = -1.1999999f;
        fighter->step2++;
    }
}

/* Falls and lands. */
static void gunrock_sp3_p2(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
    if (fighter->vel.y < 0.0f && pl_landed((Fighter *)fighter, 0.0f)) {
        fighter->vel.y = 0.0f;
        fighter->acc.y = 0.0f;
        fighter->ground_mode = GROUND_STAND;
        pl_change_state((Fighter *)fighter, PL_STATE_LAND, 0);
    }
}

/* Power attack 3, the spark from the air: phase dispatcher. */
static void gunrock_sp3_dispatch(Player *fighter)
{
    switch (fighter->step2) {
    case 0:
        gunrock_sp3_p0(fighter);
        break;
    case 1:
        gunrock_sp3_p1(fighter);
        break;
    case 2:
        gunrock_sp3_p2(fighter);
        break;
    }
}

typedef struct {
    char p00[0x70];
    float len, inv; /* 0x70 */
    char p78[0xB0 - 0x78];
} Mat_g;
typedef struct Obj_g Obj_g;
typedef struct Pl_g Pl_g;
struct Pl_g {
    char p0000[3];
    signed char slot; /* 0x0003 */
    signed char chara; /* 0x0004 */
    char p0005[3];
    signed char state; /* 0x0008 */
    signed char ctrl; /* 0x0009 */
    signed char step; /* 0x000A */
    signed char step2; /* 0x000B */
    signed char phase; /* 0x000C */
    char p000d[0x1C - 0x0D];
    Pl_g *opponent; /* 0x001C */
    Vec3 pos; /* 0x0020 */
    Rot3 rot; /* 0x002C */
    Vec3 vel; /* 0x0038 */
    Vec3 acc; /* 0x0044 */
    char p0050[0xEC - 0x50];
    short timer; /* 0x00EC */
    short count_a; /* 0x00EE */
    short count_b; /* 0x00F0 */
    short count_c; /* 0x00F2 */
    char p00f4[0x2D9 - 0xF4];
    signed char special_flag; /* 0x02D9 */
    char p02da[2];
    unsigned int held; /* 0x02DC */
    unsigned int held_prev;
    unsigned int pressed; /* 0x02E4 */
    char p02e8[0x300 - 0x2E8];
    Mat_g mats[8][20]; /* 0x0300 */
    char p7100[0x710B - 0x7100];
    signed char effect_flag_b; /* 0x710B */
    signed char effect_flag_c;
    char p710d[0x719E - 0x710D];
    unsigned short motion_frame; /* 0x719E */
    char p71a0[0x71A8 - 0x71A0];
    signed char motion_dirty_a; /* 0x71A8 */
    signed char motion_dirty_b;
    char p71aa[0x71BA - 0x71AA];
    signed char state_id; /* 0x71BA */
    char p71bb;
    signed char ground_mode; /* 0x71BC */
    char p71bd[0x71C8 - 0x71BD];
    Obj_g *near_obj; /* 0x71C8 */
    Obj_g *held_obj; /* 0x71CC */
    char p71d0[0x71ED - 0x71D0];
    signed char cpu_controlled; /* 0x71ED */
    char p71ee[0x71F1 - 0x71EE];
    signed char power_form; /* 0x71F1 */
    char p71f2[2];
    short power_gauge; /* 0x71F4 */
    char p71f6[0x7207 - 0x71F6];
    signed char cmd_a; /* 0x7207 */
    char p7208;
    signed char special_index; /* 0x7209 */
    char p720a[0x720C - 0x720A];
    short throw_protect_timer; /* 0x720C */
    char p720e[0x721B - 0x720E];
    signed char jump_kind; /* 0x721B */
    signed char air_attack_count;
    char p721d[0x7236 - 0x721D];
    signed char held_kind; /* 0x7236 */
    char p7237;
    signed char move_slot; /* 0x7238 */
    char p7239[0x7248 - 0x7239];
    int target_yaw; /* 0x7248 */
    char p724c[0x72B2 - 0x724C];
    unsigned char f72b2; /* 0x72B2 */
    unsigned char f72b3;
    signed char vib_param[5]; /* 0x72B4 */
    char p72b9[0x72D0 - 0x72B9];
};
typedef struct Pl_3 Pl_3;
struct Pl_3 {
    unsigned char active, visible, cls;
    signed char slot;
    signed char chara;
    char p05[4];
    signed char ctrl, step, step2, f0c;
    char p0d[0x1C - 0x0D];
    Pl_3 *opponent;
    Vec3 pos;
    Rot3 rot;
    Vec3 vel;
    Vec3 acc;
    char p50[0xEC - 0x50];
    short timer, count_a, count_b, count_c;
    char pf4[0x300 - 0xF4];
    Joint mats[8][20];
    char p6e00[0x710A - 0x7100];
    signed char effect_flag_a, effect_flag_b, effect_flag_c;
    char p710d[0x71A8 - 0x710D];
    signed char motion_dirty_a, motion_dirty_b, key_flags;
    char p71ab[0x71F1 - 0x71AB];
    signed char power_form;
    char p71f2[0x72D0 - 0x71F2];
};
typedef struct {
    float m[16];
    char pad40[176 - 64];
} PlForm_g;
typedef struct Player_g {
    char pad0[0x3 - 0x0];
    char slot;
    char pad4[0x9 - 0x4];
    char ctrl;
    char step;
    char step2;
    char f0c;
    char padd[0x1c - 0xd];
    struct Player_g *opponent;
    Vec3 pos;
    int f2c;
    int angle;
    char pad34[0x38 - 0x34];
    Vec3 vel;
    Vec3 acc;
    char pad50[0xec - 0x50];
    short timer;
    short count_a;
    char padf0[0x300 - 0xf0];
    PlForm_g body[2][20];
    char pad1e80[0x710a - 0x1e80];
    char effect_flag_a;
    char effect_flag_b;
    char effect_flag_c;
    char pad710d[0x71a8 - 0x710d];
    char motion_dirty_a;
    char motion_dirty_b;
    char pad71aa[0x71f1 - 0x71aa];
    char power_form;
    char pad71f2[0x72d0 - 0x71f2];
} Player_g;
typedef struct {
    char m[0xB0];
} Mat_4_tail;
typedef struct Pl_4_tail Pl_4_tail;
struct Pl_4_tail {
    unsigned char active, visible, cls;
    signed char slot;
    signed char chara;
    char p05[5];
    signed char step, step2, f0c;
    char p0d[0x1C - 0x0D];
    Pl_4_tail *opponent;
    Vec3 pos;
    Rot3 rot;
    Vec3 vel;
    Vec3 acc;
    char p50[0x300 - 0x50];
    Mat_4_tail mats[8][20];
    char p7100[0x71A8 - 0x300 - 8 * 20 * 0xB0];
    signed char motion_dirty_a, motion_dirty_b, key_flags;
    char p71ab[0x71F1 - 0x71AB];
    signed char power_form;
    char p71f2[0x72D0 - 0x71F2];
};
typedef struct {
    char p0[0x6C];
    float x, y, z;
    char p78[0xB0 - 0x78];
} Mat_5_tail;
typedef struct {
    char p0[2];
    signed char frame;
    signed char phase[5];
    signed char timer[5];
} ScaleCtrl_g;
struct Pl_5_tail {
    char p0[0x50];
    float x, y, z;
    char p5c[0x300 - 0x5C];
    Mat_5_tail mats[8][20];
    char p7100[0x71F1 - 0x300 - 8 * 20 * 0xB0];
    signed char power_form;
    char p71f2[0x72BC - 0x71F2];
    ScaleCtrl_g sc;
};
extern void (*g_pl_gunrock_special_tbl[])(Pl_g *p);

/* Result pose: starts one of four motions of bank 3 by step2 and holds it. (It is state 21, not 11.) */
void pl_gunrock_state11_update(Pl_g *fighter)
{
    switch (fighter->step) {
    case 0:
        switch (fighter->step2) {
        case 0:
            pl_start_motion((Fighter *)fighter, MOT_BANK_SCENE, MOT_RESULT_A);
            break;
        case 1:
            pl_start_motion((Fighter *)fighter, MOT_BANK_SCENE, MOT_RESULT_B);
            break;
        case 2:
            pl_start_motion((Fighter *)fighter, MOT_BANK_SCENE, MOT_RESULT_A_NEXT);
            break;
        case 3:
            pl_start_motion((Fighter *)fighter, MOT_BANK_SCENE, MOT_RESULT_B_NEXT);
            break;
        }
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step++;
        break;
    case 1:
        pl_step_motion((Fighter *)fighter);
        break;
    }
}

/* Gunrock entrance (state 22): starts motion bank 3 */
void pl_gunrock_state12_phase0(Pl_g *fighter)
{
    pl_start_motion((Fighter *)fighter, 3, fighter->step2 == 0 ? 1 : 0);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->step++;
}

/* Gunrock entrance (state 22): waits for the end of the motion */
void pl_gunrock_state12_phase1(Pl_g *fighter)
{
    if (pl_step_motion((Fighter *)fighter)) {
        pl_end_action_choose_state((Fighter *)fighter);
        pl_timer_arm_forever((Fighter *)fighter);
    }
}

/* Entrance. (It is state 22, not 12.) */
void pl_gunrock_state12_update(Pl_g *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_gunrock_state12_phase0(fighter);
        break;
    case 1:
        pl_gunrock_state12_phase1(fighter);
        break;
    }
}

/* Gunrock character action (state 33): starts motion 7 of bank 3 */
void pl_gunrock_state31_phase0(Pl_g *fighter)
{
    pl_gunrock_start_motion_reset_slots((Pl_5_tail *)fighter, 3, 7);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->step2++;
}

/* Waits for the end of the motion. */
void pl_gunrock_state31_phase1(Pl_g *fighter)
{
    if (pl_gunrock_step_scale_script((Pl_5_tail *)fighter)) {
        fighter->step++;
    }
}

/* Character action (state 33). */
void pl_gunrock_state31_update(Pl_g *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_gunrock_state31_phase0(fighter);
        break;
    case 1:
        pl_gunrock_state31_phase1(fighter);
        break;
    }
}

/* Reads the throw command. The tests go from the most special one down; 99 means no throw. */
int pl_gunrock_check_special_input(Pl_g *fighter)
{
    if (pl_detect_special_input(fighter, k_gunrock_check_special_input_commands[1])) {
        return 1;
    }
    if (pl_detect_special_input(fighter, k_gunrock_check_special_input_commands[0])) {
        return 0;
    }
    if (pl_detect_special_input(fighter, k_gunrock_check_special_input_commands[2])) {
        return 2;
    }
    return 99;
}

/* State 28, the thrower's side: runs the throw of special_index. */
void pl_gunrock_special_move_dispatch(Pl_g *fighter)
{
    g_pl_gunrock_special_tbl[fighter->special_index](fighter);
}

/* Gunrock throw 0, phase 0: grabs the opponent */
void pl_gunrock_special0_phase0(Pl_3 *fighter)
{
    Vec3 pos;

    pl_start_motion((Fighter *)fighter, MOT_BANK_POWER, 3);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    pl_start_motion_owner((Fighter *)fighter->opponent, MOT_BANK_POWER, 51);
    fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
    if (!fighter->opponent->power_form) {
        fighter->opponent->effect_flag_a = 1;
    }
    fighter->opponent->pos = fighter->pos;
    obj_place_linked_ahead((Fighter *)fighter, 0, 150.0f);
    fighter->opponent->step = 1;
    thunk_math_mat_get_translate(
        &g_players[fighter->slot].mats[g_players[fighter->slot].power_form][8], &pos);
    fx_spawn_hit_effect(&pos, &fighter->rot, fighter->slot, 1);
    fighter->timer = 0;
    fighter->count_a = 99;
    fighter->count_b = 82;
    fighter->step++;
}

/* Gunrock throw 0, phase 1: starts the lift motions */
void pl_gunrock_special0_phase1(Pl_3 *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    pl_step_motion_owner((Fighter *)fighter->opponent);
    pl_apply_motion_translation((Fighter *)fighter->opponent);
    if (--fighter->count_b == 0) {
        pl_start_motion((Fighter *)fighter, MOT_BANK_POWER, 4);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        pl_start_motion_owner((Fighter *)fighter->opponent, MOT_BANK_POWER, 52);
        fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
        if (!fighter->opponent->power_form) {
            fighter->opponent->effect_flag_a = 1;
        }
        fighter->opponent->pos = fighter->pos;
        fighter->step++;
    }
}

/* Gunrock throw 0, phase 2: slams the opponent */
void pl_gunrock_special0_phase2(Pl_3 *fighter)
{
    Vec3 pos;

    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    pl_step_motion_owner((Fighter *)fighter->opponent);
    pl_apply_motion_translation((Fighter *)fighter->opponent);
    if (fighter->key_flags) {
        pl_start_motion((Fighter *)fighter, MOT_BANK_POWER, 5);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        pl_start_motion_owner((Fighter *)fighter->opponent, MOT_BANK_POWER, 53);
        fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
        if (!fighter->opponent->power_form) {
            fighter->opponent->effect_flag_a = 1;
        }
        fighter->effect_flag_b = 0;
        fighter->effect_flag_c = 0;
        cam_set_shake_ramp(20, 20);
        pl_spawn_floor_impact(fighter);
        snd_play_side_se(fighter->slot, 16);
        snd_play_char_voice((Fighter *)fighter->opponent, 12);
        thunk_math_mat_get_translate(
            &g_players[fighter->slot].mats[g_players[fighter->slot].power_form][4], &pos);
        fx_spawn_hit_effect(&pos, &fighter->rot, fighter->slot, 3);
        fighter->opponent->pos = fighter->pos;
        fighter->step++;
    }
}

/* Gunrock throw 0, phase 3: deals the damage and ends */
void pl_gunrock_special0_phase3(Pl_3 *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    pl_step_motion_owner((Fighter *)fighter->opponent);
    pl_apply_motion_translation((Fighter *)fighter->opponent);
    if (fighter->opponent->key_flags) {
        if (!fighter->timer) {
            fighter->timer = 1;
            obj_set_owner_hit_record((Fighter *)fighter, 48);
            obj_force_owner_state27((Fighter *)fighter, 48);
        }
    }
    if (fighter->key_flags) {
        fighter->rot.y = (unsigned short)(fighter->rot.y + ANGLE_180);
        pl_end_action_choose_state((Fighter *)fighter);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    }
}

/* Throw 0: phase dispatcher. */
void pl_gunrock_special0_dispatch(Pl_3 *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_gunrock_special0_phase0(fighter);
        break;
    case 1:
        pl_gunrock_special0_phase1(fighter);
        break;
    case 2:
        pl_gunrock_special0_phase2(fighter);
        break;
    case 3:
        pl_gunrock_special0_phase3(fighter);
        break;
    }
}

/* Gunrock throw 2, phase 0: grabs the opponent */
void pl_gunrock_special2_phase0(Player_g *fighter)
{
    Vec3 pos;

    fighter->opponent->pos = fighter->pos;
    fighter->opponent->angle = (unsigned short)(fighter->angle + ANGLE_180);
    pl_start_motion((Fighter *)fighter, MOT_BANK_POWER, 2);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    pl_start_motion_owner((Fighter *)fighter->opponent, MOT_BANK_POWER, 55);
    fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
    fighter->opponent->effect_flag_b = 1;
    fighter->opponent->effect_flag_c = 1;
    if (!fighter->opponent->power_form) {
        fighter->opponent->effect_flag_a = 1;
    }
    thunk_math_mat_get_translate(
        g_players[1 - fighter->slot].mats[g_players[1 - fighter->slot].power_form], &pos);
    fx_spawn_hit_effect(&pos, &fighter->f2c, fighter->slot, 1);
    fighter->timer = 67;
    fighter->count_a = 85;
    fighter->step++;
    fighter->opponent->step2 = 2;
    fighter->opponent->f0c = 0;
}

/* Gunrock throw 2, phase 1: drops the opponent */
void pl_gunrock_special2_phase1(Player_g *fighter)
{
    pl_step_motion((Fighter *)fighter);
    if (fighter->timer-- <= 0) {
        fighter->opponent->vel.y = -10.0f;
        fighter->opponent->acc.y = -6.3999996f;
        fighter->opponent->vel.x = fighter->opponent->vel.z = 0.0f;
        fighter->opponent->acc.x = fighter->opponent->acc.z = 0.0f;
        fighter->step++;
        fighter->opponent->f0c++;
    }
    fighter->count_a--;
}

/* Gunrock throw 2, phase 2: starts his own fall */
void pl_gunrock_special2_phase2(Player_g *fighter)
{
    pl_step_motion((Fighter *)fighter);
    if (fighter->count_a-- <= 0) {
        fighter->vel.y = -1.0f;
        fighter->acc.y = -1.1999999f;
        fighter->vel.x = fighter->vel.z = 0.0f;
        fighter->acc.x = fighter->acc.z = 0.0f;
        fighter->step++;
    }
}

/* Gunrock throw 2, phase 3: falls and lands */
void pl_gunrock_special2_phase3(Player_g *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
    if (pl_landed((Fighter *)fighter, 0.0f)) {
        pl_spawn_hit_effect_with_se((Fighter *)fighter);
        pl_start_motion((Fighter *)fighter, MOT_BANK_BASIC, MOT_LAND);
        fighter->step++;
    }
}

/* Gunrock throw 2, phase 4: waits for the end of the motion */
void pl_gunrock_special2_phase4(Player_g *fighter)
{
    pl_apply_motion_translation((Fighter *)fighter);
    if (pl_step_motion((Fighter *)fighter)) {
        pl_end_action_choose_state((Fighter *)fighter);
    }
}

/* Throw 2: phase dispatcher. */
void pl_gunrock_special2_dispatch(Player_g *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_gunrock_special2_phase0(fighter);
        break;
    case 1:
        pl_gunrock_special2_phase1(fighter);
        break;
    case 2:
        pl_gunrock_special2_phase2(fighter);
        break;
    case 3:
        pl_gunrock_special2_phase3(fighter);
        break;
    case 4:
        pl_gunrock_special2_phase4(fighter);
        break;
    }
}

/* Gunrock throw victim, phase 0: waits until the thrower lets go */
void pl_gunrock_victim_phase0(Player_g *fighter)
{
    if (fighter->opponent->ctrl != PL_CTRL_THROWING) {
        pl_end_action_choose_state((Fighter *)fighter);
    }
}

/* Gunrock throw victim, phase 1: waits for the motion, then lies down */
void pl_gunrock_victim_phase1(Pl_4_tail *fighter)
{
    pl_step_motion_owner((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->key_flags) {
        pl_change_state((Fighter *)fighter, PL_STATE_DOWN, 0);
    }
}

/* Gunrock throw victim, phase 2: falls, lands and takes the damage */
void pl_gunrock_victim_phase2(Pl_4_tail *fighter)
{
    Vec3 pos;

    switch (fighter->f0c) {
    case 0:
        pl_step_motion_owner((Fighter *)fighter);
        pl_apply_motion_translation((Fighter *)fighter);
        break;
    case 1:
        pl_step_motion_owner((Fighter *)fighter);
        pl_apply_velocity((Fighter *)fighter);
        pl_apply_acceleration((Fighter *)fighter);
        if (pl_landed((Fighter *)fighter, 0.0f)) {
            pl_start_motion_owner((Fighter *)fighter, 2, -125);
            fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
            fighter->f0c++;
        }
        break;
    case 2:
        cam_set_shake_ramp(10, 10);
        pl_spawn_floor_impact(fighter);
        thunk_math_mat_get_translate(
            &g_players[fighter->slot].mats[g_players[fighter->slot].power_form][2], &pos);
        fx_spawn_hit_effect(&pos, &fighter->rot, fighter->slot, 1);
        snd_play_side_se(fighter->slot, 3);
        snd_play_char_voice((Fighter *)fighter, 12);
        obj_set_owner_hit_record((Fighter *)fighter->opponent, 50);
        obj_force_owner_state27((Fighter *)fighter->opponent, 50);
        break;
    }
}

/* Gunrock entry of the throw victim table */
void pl_gunrock_victim_dispatch(Player_g *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_gunrock_victim_phase0(fighter);
        break;
    case 1:
        pl_gunrock_victim_phase1((Pl_4_tail *)fighter);
        break;
    case 2:
        pl_gunrock_victim_phase2((Pl_4_tail *)fighter);
        break;
    }
}

/* Moves the size of one body part (rec_idx; -1 = the whole body) one step. The table holds the largest size for
   each slot and motion, mostly 1.4. With lower = 0 the part grows by an eighth of it per frame until it is
   reached, otherwise it shrinks back to 1. */
void pl_gunrock_ease_scale(Pl_5_tail *fighter, int rec_idx, int lower, short tbl_idx)
{
    ScaleCtrl_g *ctrl = &fighter->sc;
    float scale_keys[5][112] = {
        {1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.0f,        1.39999998f,
         2.19999981f, 1.39999998f, 1.0f,        1.19999993f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.29999995f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.19999993f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f},
        {1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f},
        {1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f},
        {1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f},
        {1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
         1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f}};

    if (lower == 0) {
        if (rec_idx == -1) {
            if (scale_keys[tbl_idx][ctrl->frame] > fighter->x) {
                fighter->x += scale_keys[tbl_idx][ctrl->frame] / 8.0f;
                fighter->y = fighter->z = fighter->x;
                if (fighter->x > scale_keys[tbl_idx][ctrl->frame]) {
                    fighter->y = fighter->z = fighter->x = scale_keys[tbl_idx][ctrl->frame];
                }
            } else {
                fighter->y = fighter->z = fighter->x = scale_keys[tbl_idx][ctrl->frame];
            }
        } else {
            if (fighter->mats[fighter->power_form][rec_idx].x < scale_keys[tbl_idx][ctrl->frame]) {
                fighter->mats[fighter->power_form][rec_idx].x +=
                    scale_keys[tbl_idx][ctrl->frame] / 8.0f;
                fighter->mats[fighter->power_form][rec_idx].y =
                    fighter->mats[fighter->power_form][rec_idx].z =
                        fighter->mats[fighter->power_form][rec_idx].x;
                if (fighter->mats[fighter->power_form][rec_idx].x >
                    scale_keys[tbl_idx][ctrl->frame]) {
                    fighter->mats[fighter->power_form][rec_idx].y =
                        fighter->mats[fighter->power_form][rec_idx].z =
                            fighter->mats[fighter->power_form][rec_idx].x =
                                scale_keys[tbl_idx][ctrl->frame];
                }
            } else {
                fighter->mats[fighter->power_form][rec_idx].y =
                    fighter->mats[fighter->power_form][rec_idx].z =
                        fighter->mats[fighter->power_form][rec_idx].x =
                            scale_keys[tbl_idx][ctrl->frame];
            }
        }
    } else {
        if (rec_idx == -1) {
            if (fighter->x > 1.0f) {
                fighter->x -= scale_keys[tbl_idx][ctrl->frame] / 8.0f;
                fighter->y = fighter->z = fighter->x;
                if (1.0f > fighter->x) {
                    fighter->y = fighter->z = fighter->x = 1.0f;
                }
            } else {
                fighter->y = fighter->z = fighter->x = 1.0f;
            }
        } else {
            if (fighter->mats[fighter->power_form][rec_idx].x > 1.0f) {
                fighter->mats[fighter->power_form][rec_idx].x -=
                    scale_keys[tbl_idx][ctrl->frame] / 8.0f;
                fighter->mats[fighter->power_form][rec_idx].y =
                    fighter->mats[fighter->power_form][rec_idx].z =
                        fighter->mats[fighter->power_form][rec_idx].x;
                if (1.0f > fighter->mats[fighter->power_form][rec_idx].x) {
                    fighter->mats[fighter->power_form][rec_idx].y =
                        fighter->mats[fighter->power_form][rec_idx].z =
                            fighter->mats[fighter->power_form][rec_idx].x = 1.0f;
                }
            } else {
                fighter->mats[fighter->power_form][rec_idx].y =
                    fighter->mats[fighter->power_form][rec_idx].z =
                        fighter->mats[fighter->power_form][rec_idx].x = 1.0f;
            }
        }
    }
}

/* Steps the motion and, with it, the growing hands and feet. Five slots run side by side, each with three tables
   indexed by motion: the frame at which the part starts to grow (-1 = never), the frame at which it shrinks again,
   and the part: 0 or 1 = one arm, 2 or 3 = one leg, 4 = both arms, 5 = both legs, 6 = the whole body. Only slot 0
   is filled in. Returns the result of pl_step_motion. */
int pl_gunrock_step_scale_script(Pl_5_tail *fighter)
{
    ScaleCtrl_g *ctrl = &fighter->sc;
    int i;
    signed char t_start[5][112] = {
        {-1, 10, -1, -1, -1, -1, -1, -1, -1, -1, 1,  -1, 5,  -1, 24, 8,  1,  1,  4,  -1, 4,  -1, -1,
         -1, 1,  4,  24, -1, 10, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
         -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
         -1, -1, -1, -1, -1, 8,  -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
         -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
        {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
         -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
         -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
         -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
         -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
        {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
         -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
         -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
         -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
         -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
        {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
         -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
         -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
         -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
         -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
        {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
         -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
         -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
         -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
         -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1}};
    signed char t_end[5][112] = {
        {32, 26, 20, 26, 16, 16, 16, 16, 16, 16, 24, 20, 32, 16, 41, 16, 16, 16, 26, 16, 45, 16, 36,
         16, 14, 18, 30, 26, 22, 20, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
         16, 16, 16, 18, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 10,
         16, 16, 18, 16, 16, 20, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
         16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16},
        {16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
         16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
         16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
         16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
         16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16},
        {16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
         16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
         16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
         16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
         16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16},
        {16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
         16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
         16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
         16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
         16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16},
        {16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
         16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
         16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
         16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
         16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16}};
    signed char t_kind[5][112] = {
        {4, 2, 1, 5, 0, 0, 0, 0, 0, 0, 4, 4, 3, 0, 0, 0, 0, 1, 0, 0, 4, 0, 4, 0, 3, 2, 5, 5,
         5, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0,
         0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 5, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
         0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
         0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
         0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
         0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
         0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
         0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
         0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
         0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
         0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
         0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
         0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
         0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
         0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};

    for (i = 0; i < 5; i++) {
        switch (ctrl->phase[i]) {
        case 0:
            if (t_start[i][ctrl->frame] == -1) {
                break;
            }
            if (++ctrl->timer[i] == t_start[i][ctrl->frame]) {
                ctrl->phase[i]++;
            }
            break;
        case 1:
            switch (t_kind[i][ctrl->frame]) {
            case 0:
                pl_gunrock_ease_scale(fighter, 6, 0, i);
                break;
            case 1:
                pl_gunrock_ease_scale(fighter, 10, 0, i);
                break;
            case 2:
                pl_gunrock_ease_scale(fighter, 13, 0, i);
                break;
            case 3:
                pl_gunrock_ease_scale(fighter, 16, 0, i);
                break;
            case 4:
                pl_gunrock_ease_scale(fighter, 6, 0, i);
                pl_gunrock_ease_scale(fighter, 10, 0, i);
                break;
            case 5:
                pl_gunrock_ease_scale(fighter, 13, 0, i);
                pl_gunrock_ease_scale(fighter, 16, 0, i);
                break;
            case 6:
                pl_gunrock_ease_scale(fighter, -1, 0, i);
                break;
            }
            if (++ctrl->timer[i] == t_end[i][ctrl->frame]) {
                ctrl->phase[i]++;
            }
            break;
        case 2:
            switch (t_kind[i][ctrl->frame]) {
            case 0:
                pl_gunrock_ease_scale(fighter, 6, 1, i);
                break;
            case 1:
                pl_gunrock_ease_scale(fighter, 10, 1, i);
                break;
            case 2:
                pl_gunrock_ease_scale(fighter, 13, 1, i);
                break;
            case 3:
                pl_gunrock_ease_scale(fighter, 16, 1, i);
                break;
            case 4:
                pl_gunrock_ease_scale(fighter, 6, 1, i);
                pl_gunrock_ease_scale(fighter, 10, 1, i);
                break;
            case 5:
                pl_gunrock_ease_scale(fighter, 13, 1, i);
                pl_gunrock_ease_scale(fighter, 16, 1, i);
                break;
            case 6:
                pl_gunrock_ease_scale(fighter, -1, 1, i);
                break;
            }
            break;
        }
    }
    return pl_step_motion((Fighter *)fighter);
}

/* Starts a motion with all body parts at their normal size and the scale script at its beginning. */
void pl_gunrock_start_motion_reset_slots(Pl_5_tail *fighter, char bank, char motion)
{
    int i;
    ScaleCtrl_g *ctrl = &fighter->sc;
    for (i = 0; i < 5; i++) {
        ctrl->phase[i] = 0;
        ctrl->timer[i] = 0;
    }
    ctrl->frame = motion;
    pl_reset_scale((Fighter *)fighter);
    pl_start_motion((Fighter *)fighter, bank, motion);
}
