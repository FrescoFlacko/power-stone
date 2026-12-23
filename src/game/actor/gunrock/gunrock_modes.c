/* @unit 0c07746c-0c07a1e4 @data 0c14f2e0-0c150230 -extra=a=400 -macsave=1 */
#define OWN_fx_spawn_hit_effect
#define OWN_g_cam_yaw16
#define OWN_g_players
#define OWN_pl_get_hit_count_of_opponent
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    char pad0[13];
    signed char f0d;
} Sub72bc;
typedef struct Player Player;
struct Player {
    signed char tag, active;
    char pad2;
    signed char id;
    signed char char_id;
    char pad5[5];
    signed char step, phase;
    char pad12[3];
    signed char sub_state;
    char pad16[12];
    Player *opponent;
    Vec3 position;
    Rot3 rot;
    Vec3 velocity, acceleration, scale;
    char pad92[236 - 92];
    short t0, t1, t2, t3;
    char pad244[261 - 244];
    signed char f105;
    char pad262[732 - 262];
    unsigned int buttons_hold;
    char pad736[740 - 736];
    unsigned int buttons_trg;
    char pad744[29086 - 744];
    unsigned short f719e;
    char pad29088[29092 - 29088];
    signed char f71a4;
    unsigned char f71a5;
    char pad29094[29096 - 29094];
    unsigned char no_turn, no_guard, motion_done;
    char pad29099[29116 - 29099];
    signed char attack_kind;
    char pad29117[29165 - 29117];
    signed char f71ed;
    char pad29166[29172 - 29166];
    short gauge;
    char pad29174[29214 - 29174];
    signed char mode_var;
    signed char f721f;
    char pad29216[29219 - 29216];
    signed char special;
    char pad29220[0x7238 - 29220];
    signed char f7238;
    char pad7239[29256 - 0x7239];
    int target_heading;
    char pad29260[29268 - 29260];
    float floor_offset;
    char pad29272[29372 - 29272];
    Sub72bc sub;
};
typedef struct Obj Obj;
typedef struct Pl Pl;
struct Pl {
    char p0000[3];
    signed char id; /* 0x0003 */
    signed char kind; /* 0x0004 */
    char p0005[3];
    signed char state; /* 0x0008 */
    signed char sub; /* 0x0009 */
    signed char step; /* 0x000A */
    signed char step2; /* 0x000B */
    signed char phase; /* 0x000C */
    char p000d[0x1C - 0x0D];
    Pl *owner; /* 0x001C */
    Vec3 pos; /* 0x0020 */
    Rot3 rot; /* 0x002C */
    Vec3 vel; /* 0x0038 */
    Vec3 acc; /* 0x0044 */
    char p0050[0xEC - 0x50];
    short timer; /* 0x00EC */
    short fee; /* 0x00EE */
    short ff0; /* 0x00F0 */
    short ff2; /* 0x00F2 */
    char p00f4[0x2D9 - 0xF4];
    signed char f2d9; /* 0x02D9 */
    char p02da[2];
    unsigned int buttons; /* 0x02DC */
    unsigned int f2e0;
    unsigned int pressed; /* 0x02E4 */
    char p02e8[0x300 - 0x2E8];
    Joint mats[8][20]; /* 0x0300 */
    char p7100[0x710B - 0x7100];
    signed char f710b; /* 0x710B */
    signed char f710c;
    char p710d[0x719E - 0x710D];
    unsigned short motion_frame; /* 0x719E */
    char p71a0[0x71A8 - 0x71A0];
    signed char f71a8; /* 0x71A8 */
    signed char f71a9;
    char p71aa[0x71BA - 0x71AA];
    signed char state_id; /* 0x71BA */
    char p71bb;
    signed char f71bc; /* 0x71BC */
    char p71bd[0x71C8 - 0x71BD];
    Obj *near_obj; /* 0x71C8 */
    Obj *held; /* 0x71CC */
    char p71d0[0x71ED - 0x71D0];
    signed char f71ed; /* 0x71ED */
    char p71ee[0x71F1 - 0x71EE];
    signed char form; /* 0x71F1 */
    char p71f2[2];
    short f71f4; /* 0x71F4 */
    char p71f6[0x7207 - 0x71F6];
    signed char f7207; /* 0x7207 */
    char p7208[0x720C - 0x7208];
    short f720c; /* 0x720C */
    char p720e[0x721B - 0x720E];
    signed char f721b; /* 0x721B */
    signed char f721c;
    char p721d[0x7236 - 0x721D];
    signed char f7236; /* 0x7236 */
    char p7237;
    signed char f7238; /* 0x7238 */
    char p7239[0x7248 - 0x7239];
    int turn; /* 0x7248 */
    char p724c[0x72B2 - 0x724C];
    unsigned char f72b2; /* 0x72B2 */
    unsigned char f72b3;
    signed char f72b4[5]; /* 0x72B4 */
    char p72b9[0x72D0 - 0x72B9];
};
typedef struct Pl_4 Pl_4;
struct Pl_4 {
    unsigned char active, visible, f2;
    signed char id;
    signed char kind;
    char p05[4];
    signed char f9, fa, fb, fc;
    char p0d[0x1C - 0x0D];
    Pl_4 *owner;
    Vec3 pos;
    Rot3 rot;
    Vec3 vel;
    Vec3 acc;
    char p50[0xEC - 0x50];
    short fec, fee, ff0, ff2;
    char pf4[4];
    HitRecord *hit;
    char pfc[0x106 - 0xFC];
    signed char f106, f107, f108;
    char p109;
    signed char f10a, f10b;
    char p10c[0x11C - 0x10C];
    Pl_4 *hits[10];
    signed char nhits;
    char p145[0x294 - 0x145];
    Pl_4 *targets[5];
    signed char ntargets;
    char p2a9[0x2D4 - 0x2A9];
    float ground;
    char p2d8[0x2DC - 0x2D8];
    int held;
    int f2e0, pressed, f2e8;
    char p2ec[0x300 - 0x2EC];
    Joint mats[8][20];
    char p6e00[0x710B - 0x7100];
    signed char f710b, f710c;
    char p710d[0x7118 - 0x710D];
    float f7118;
    char p711c[0x719E - 0x711C];
    unsigned short f719e;
    char p71a0[4];
    signed char f71a4;
    unsigned char f71a5;
    char p71a6[2];
    signed char f71a8, f71a9, f71aa;
    char p71ab[0x71BA - 0x71AB];
    signed char state;
    char p71bb;
    signed char f71bc;
    char p71bd[0x71C8 - 0x71BD];
    int f71c8;
    Pl_4 *f71cc;
    char p71d0[0x71DD - 0x71D0];
    signed char f71dd;
    char p71de[0x71F1 - 0x71DE];
    signed char f71f1;
    char p71f2[0x7209 - 0x71F2];
    signed char special, f720a, f720b;
    char p720c[0x720E - 0x720C];
    signed char f720e;
    char p720f[0x7213 - 0x720F];
    signed char f7213;
    char p7214[0x721A - 0x7214];
    signed char f721a;
    char p721b[0x721F - 0x721B];
    signed char f721f;
    char p7220[0x7223 - 0x7220];
    signed char f7223;
    char p7224;
    signed char f7225;
    signed char f7226;
    char p7227;
    short f7228;
    char p722a[0x7236 - 0x722A];
    signed char f7236, f7237, f7238;
    char p7239[0x7240 - 0x7239];
    signed char f7240;
    char p7241;
    signed char f7242;
    char p7243[0x7248 - 0x7243];
    int f7248;
    char p724c[0x728C - 0x724C];
    float f728c;
    char p7290[0x72A4 - 0x7290];
    short f72a4;
    char p72a6[0x72A8 - 0x72A6];
    int f72a8;
    signed char f72ac, f72ad, f72ae, f72af;
    char p72b0[0x72D0 - 0x72B0];
};
typedef struct Pl_5 Pl_5;
struct Pl_5 {
    unsigned char active, visible, f2;
    signed char id;
    signed char kind;
    char p05[4];
    signed char f9, fa, fb, fc;
    char p0d[0x1C - 0x0D];
    Pl_5 *owner;
    Vec3 pos;
    Rot3 rot;
    Vec3 vel;
    Vec3 acc;
    char p50[0xEC - 0x50];
    short fec, fee, ff0, ff2;
    char pf4[0x300 - 0xF4];
    Joint mats[8][20];
    char p6e00[0x71A8 - 0x7100];
    signed char f71a8, f71a9;
    char p71aa[0x71F1 - 0x71AA];
    signed char f71f1;
    char p71f2[0x721E - 0x71F2];
    signed char f721e;
    char p721f[0x72D0 - 0x721F];
};
/* Gunrock: mode 11 and mode 1/3 attacks, and the eight special moves run by pl_gunrock_attack_state_update. */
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
void pl_gunrock_state_enter(Player *p)
{
    switch (p->f721f) {
    case 0:
    case 2:
        p->t2 = 0;
        g_pl_gunrock_start_action_tbl[p->f7238](p);
        break;
    case 1:
    case 3:
        pl_gunrock_mode01_03_enter(p);
        break;
    case 4:
        pl_gunrock_mode04_enter(p);
        break;
    case 5:
        pl_mode05_enter((Fighter *)p);
        break;
    case 6:
        pl_mode06_enter((Fighter *)p);
        break;
    case 7:
        pl_mode07_enter((Fighter *)p);
        break;
    case 8:
        pl_mode08_enter((Fighter *)p);
        break;
    case 9:
        pl_mode09_enter((Fighter *)p);
        break;
    case 10:
        pl_mode10_enter((Fighter *)p);
        break;
    case 11:
        pl_mode11_enter((Fighter *)p);
        break;
    case 12:
        pl_mode12_enter((Fighter *)p);
        break;
    case 13:
        pl_mode13_enter((Fighter *)p);
        break;
    case 14:
        pl_mode14_enter((Fighter *)p);
        break;
    case 15:
        pl_mode15_enter((Fighter *)p);
        break;
    }
    p->no_turn = p->no_guard = 1;
}

void pl_gunrock_start_motion_16(Player *p)
{
    pl_gunrock_start_motion_reset_slots((Pl_5_tail *)p, 1, 16);
}

void pl_gunrock_start_motion_24(Player *p)
{
    pl_gunrock_start_motion_reset_slots((Pl_5_tail *)p, 1, 24);
}

void pl_gunrock_start_motion_19(Pl *p)
{
    pl_gunrock_start_motion_reset_slots((Pl_5_tail *)p, 1, 19);
    p->timer = 5;
    p->fee = 13;
    p->vel.x = math_cos_angle16(-p->rot.y + 0x14000) * 20.0f;
    p->vel.y = 0.0f;
    p->vel.z = math_sin_angle16(-p->rot.y + 0x14000) * 20.0f;
    p->acc.x = -(math_cos_angle16(-p->rot.y + 0x14000) * 2.0f);
    p->acc.y = 0.0f;
    p->acc.z = -(math_sin_angle16(-p->rot.y + 0x14000) * 2.0f);
}

void pl_gunrock_start_motion_25(Pl *p)
{
    pl_gunrock_start_motion_reset_slots((Pl_5_tail *)p, 1, 25);
}

void pl_gunrock_start_motion_20(Pl *p)
{
    pl_gunrock_start_motion_reset_slots((Pl_5_tail *)p, 1, 20);
}

void pl_gunrock_start_motion_1(Pl *p)
{
    pl_gunrock_start_motion_reset_slots((Pl_5_tail *)p, 1, 1);
}

void pl_gunrock_start_motion_26(Pl *p)
{
    pl_gunrock_start_motion_reset_slots((Pl_5_tail *)p, 1, 26);
}

void pl_gunrock_start_motion_17(Pl *p)
{
    pl_gunrock_start_motion_reset_slots((Pl_5_tail *)p, 1, 17);
}

void pl_gunrock_start_motion_15(Pl *p)
{
    pl_gunrock_start_motion_reset_slots((Pl_5_tail *)p, 1, 15);
}

void pl_gunrock_start_motion_28(Pl *p)
{
    pl_gunrock_start_motion_reset_slots((Pl_5_tail *)p, 1, 28);
}

void pl_gunrock_start_motion_18(Pl *p)
{
    pl_gunrock_start_motion_reset_slots((Pl_5_tail *)p, 1, 18);
}

void pl_gunrock_start_motion_14(Pl *p)
{
    pl_gunrock_start_motion_reset_slots((Pl_5_tail *)p, 1, 14);
}

void pl_gunrock_state_update(Player *p)
{
    switch (p->f721f) {
    case 0:
    case 2:
        g_pl_gunrock_update_action_tbl[p->f7238](p);
        break;
    case 1:
    case 3:
        pl_gunrock_mode01_03_update(p);
        break;
    case 4:
        pl_gunrock_mode04_update(p);
        break;
    case 5:
        pl_mode05_update((Fighter *)p);
        break;
    case 6:
        pl_mode06_update((Fighter *)p);
        break;
    case 7:
        pl_mode07_update((Fighter *)p);
        break;
    case 8:
    case 9:
        pl_gunrock_mode08_09_update(p);
        break;
    case 10:
        pl_mode10_update((Fighter *)p);
        break;
    case 11:
        pl_gunrock_mode11_update(p);
        break;
    case 12:
        pl_mode12_update((Fighter *)p);
        break;
    case 13:
        pl_mode13_update((Fighter *)p);
        break;
    case 14:
        pl_mode14_update(p);
        break;
    case 15:
        pl_mode15_update((Fighter *)p);
        break;
    }
}

void pl_gunrock_update_action_default(Player *p)
{
    STEP_SCALE(p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->motion_done) {
        pl_end_action_choose_state((Fighter *)p);
    }
}

void pl_gunrock_update_action_2(Player *p)
{
    STEP_SCALE(p);
    if (p->t1) {
        p->t1--;
    } else if (--p->t0 >= 0) {
        pl_apply_velocity((Fighter *)p);
        pl_apply_acceleration((Fighter *)p);
    }
    if (p->motion_done) {
        pl_end_action_choose_state((Fighter *)p);
    }
}

void pl_gunrock_mode04_enter(Player *p)
{
    pl_start_motion((Fighter *)p, 1, 54);
    p->velocity.x = p->velocity.z = p->acceleration.x = p->acceleration.z = 0.0f;
    p->velocity.y = 40.0f;
    p->acceleration.y = -2.8f;
    p->t0 = 18;
}

void pl_gunrock_mode04_phase0(Pl_4 *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
    if (--p->fec == 0) {
        p->vel.x = p->vel.z = p->acc.x = p->acc.z = 0.0f;
        p->vel.y = -20.0f;
        p->acc.y = -2.0f;
        p->fec = 10;
        p->f71a8 = p->f71a9 = 1;
        snd_play_side_se(p->id, 9);
        snd_play_char_voice((Fighter *)p, 4);
        p->fa++;
    }
}

void pl_gunrock_mode04_phase1(Pl_4 *p)
{
    pl_step_motion((Fighter *)p);
    if (g_fighter_distance < 200.0f) {
        p->pos.x += (p->owner->pos.x - p->pos.x) / 8.0f;
        p->pos.z += (p->owner->pos.z - p->pos.z) / 8.0f;
    }
    if (p->f108) {
        if ((signed char)pl_get_hit_count_of_opponent((Player *)p)) {
            p->fa++;
            return;
        }
    }
    if (pl_landed((Fighter *)p, 0.0f)) {
        p->fa++;
        return;
    }
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
}

void pl_gunrock_mode04_phase2(Pl_4 *p)
{
    pl_step_motion((Fighter *)p);
    if (p->vel.y < 0.0f && pl_landed((Fighter *)p, 0.0f)) {
        cam_set_shake_ramp(30, 20);
        pl_start_motion((Fighter *)p, 1, 55);
        p->f71a8 = p->f71a9 = 1;
        pl_spawn_floor_impact(p);
        p->fa++;
        return;
    }
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
}

void pl_gunrock_mode04_phase3(Pl_4 *p)
{
    if (pl_step_motion((Fighter *)p)) {
        p->vel.x = math_cos_angle16(0x14000 - p->rot.y) * 8.0f;
        p->vel.y = 0.0f;
        p->vel.z = math_sin_angle16(0x14000 - p->rot.y) * 8.0f;
        pl_start_motion((Fighter *)p, 1, 56);
        p->fa++;
    }
}

void pl_gunrock_mode04_phase4(Pl_4 *p)
{
    if (pl_step_motion((Fighter *)p)) {
        pl_end_action_choose_state((Fighter *)p);
        return;
    }
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
}

void pl_gunrock_mode04_update(Pl_4 *p)
{
    switch (p->fa) {
    case 0:
        pl_gunrock_mode04_phase0(p);
        break;
    case 1:
        pl_gunrock_mode04_phase1(p);
        break;
    case 2:
        pl_gunrock_mode04_phase2(p);
        break;
    case 3:
        pl_gunrock_mode04_phase3(p);
        break;
    case 4:
        pl_gunrock_mode04_phase4(p);
        break;
    }
}

void pl_gunrock_mode08_09_update_v0(Pl_5 *p)
{
    if (pl_step_motion((Fighter *)p)) {
        float d = g_fighter_distance;
        if (d >= 200.0f) {
            d = 200.0f;
        }
        if (d == 0.0f) {
            d = 0.01f;
        }
        p->vel.x = p->vel.z = 0.0f;
        p->acc.x = p->acc.z = 0.0f;
        p->vel.y = -20.0f;
        p->acc.y = -2.0f;
        pl_start_motion((Fighter *)p, 1, (signed char)163);
        p->f71a8 = p->f71a9 = 1;
        thunk_math_mat_get_translate(&g_players[p->id].mats[g_players[p->id].f71f1][2], &p->pos);
        p->fec = 40;
        p->fee = 4;
        p->fa++;
    }
}

void pl_gunrock_mode08_09_update_v1(Pl_5 *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
    if (--p->fee == 0) {
        p->mats[p->f71f1][6].scale.x *= 1.3f;
        p->mats[p->f71f1][6].scale.y *= 1.3f;
        p->mats[p->f71f1][6].scale.z *= 1.3f;
        p->mats[p->f71f1][10].scale.x *= 1.3f;
        p->mats[p->f71f1][10].scale.y *= 1.3f;
        p->mats[p->f71f1][10].scale.z *= 1.3f;
    }
    if (pl_landed((Fighter *)p, 0.0f)) {
        pl_start_motion((Fighter *)p, 1, (signed char)164);
        p->f71a8 = p->f71a9 = 1;
        cam_set_shake_ramp(20, 20);
        pl_spawn_floor_impact(p);
        p->fee = 0;
        p->fa++;
    }
}

void pl_gunrock_mode08_09_shrink_arms(Pl_5 *p)
{
    if (++p->fee > 19 && p->fee < 25) {
        p->mats[p->f71f1][6].scale.x -= 0.049999997f;
        p->mats[p->f71f1][6].scale.y -= 0.049999997f;
        p->mats[p->f71f1][6].scale.z -= 0.049999997f;
        p->mats[p->f71f1][10].scale.x -= 0.049999997f;
        p->mats[p->f71f1][10].scale.y -= 0.049999997f;
        p->mats[p->f71f1][10].scale.z -= 0.049999997f;
    }
    if (pl_step_motion((Fighter *)p)) {
        pl_end_action_choose_state((Fighter *)p);
        return;
    }
    pl_apply_motion_translation((Fighter *)p);
}

void pl_gunrock_mode08_09_phase_dispatch(Pl_5 *p)
{
    switch (p->fa) {
    case 0:
        pl_gunrock_mode08_09_update_v0(p);
        break;
    case 1:
        pl_gunrock_mode08_09_update_v1(p);
        break;
    case 2:
        pl_gunrock_mode08_09_shrink_arms(p);
        break;
    }
}

void pl_gunrock_mode08_09_update(Pl_5 *p)
{
    switch (p->f721e) {
    case 0:
        pl_gunrock_mode08_09_phase_dispatch(p);
        break;
    case 1:
        pl_mode08_09_update_v1((Fighter *)p);
        break;
    }
}

void pl_gunrock_mode11_phase0(Player *p)
{
    if (pl_step_motion((Fighter *)p)) {
        pl_start_motion((Fighter *)p, 1, -99);
        p->no_turn = p->no_guard = 1;
        p->rot.y = (unsigned short)(p->rot.y + 0x8000);
        pl_turn_to_opponent((Fighter *)p, 0x1555);
        pl_set_velocity_forward(p, 40.0f, 44);
        p->step++;
    }
}

void pl_gunrock_mode11_phase1(Player *p)
{
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
    if (pl_step_motion((Fighter *)p) || --p->t0 == 0) {
        p->step++;
    }
}

void pl_gunrock_wait_anim_end(Player *p)
{
    if (pl_step_motion((Fighter *)p)) {
        pl_end_action_choose_state((Fighter *)p);
    }
}

void pl_gunrock_mode11_update(Player *p)
{
    switch (p->step) {
    case 0:
        pl_gunrock_mode11_phase0(p);
        break;
    case 1:
        pl_gunrock_mode11_phase1(p);
        break;
    case 2:
        pl_gunrock_wait_anim_end(p);
        break;
    }
}

void pl_gunrock_mode01_03_enter_v0(Player *p)
{
    START_RESET(p, 1, 10);
}

void pl_gunrock_mode01_03_update_v0(Player *p)
{
    if (p->velocity.y <= 0.0f && pl_landed((Fighter *)p, 0.0f)) {
        pl_change_state((Fighter *)p, 6, 0);
        return;
    }
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
    if (STEP_SCALE(p)) {
        pl_end_action_choose_state((Fighter *)p);
    }
}

void pl_gunrock_mode01_03_enter_v1(Player *p)
{
    START_RESET(p, 1, 12);
    p->t0 = 8;
}

void pl_gunrock_mode01_03_update_v1(Player *p)
{
    int hit;

    switch (p->step) {
    case 0:
        STEP_SCALE(p);
        if (--p->t0 == 0) {
            p->velocity.y = -20.0f;
            p->acceleration.y = 0.0f;
            if (p->f721f == 3) {
                p->velocity.x += math_cos_angle16(0x14000 - p->rot.y) * 20.0f;
                p->velocity.z += math_sin_angle16(0x14000 - p->rot.y) * 20.0f;
            } else {
                p->velocity.x = math_cos_angle16(0x14000 - p->rot.y) * 20.0f;
                p->velocity.z = math_sin_angle16(0x14000 - p->rot.y) * 20.0f;
            }
            p->step++;
        }
        break;
    case 1:
        STEP_SCALE(p);
        hit = pl_get_hit_count_of_opponent(p);
        if (!(char)hit) {
            if (hit_probe_step_two_lists((Fighter *)p, 0.0f, &p->floor_offset)) {
                pl_start_motion((Fighter *)p, 2, -51);
                p->t0 = 3;
                p->no_turn = p->no_guard = 1;
                p->velocity.x = -(math_cos_angle16(0x14000 - p->rot.y) * 6.0f);
                p->velocity.z = -(math_sin_angle16(0x14000 - p->rot.y) * 6.0f);
                p->velocity.y = 15.0f;
                p->acceleration.y = -1.2249999f;
                p->acceleration.x = p->acceleration.z = 0.0f;
                p->step++;
                break;
            }
        }
        if ((char)hit == 2) {
            pl_start_motion((Fighter *)p, 0, 8);
            p->no_turn = p->no_guard = 1;
            p->velocity.x = -(math_cos_angle16(0x14000 - p->rot.y) * 4.5f);
            p->velocity.z = -(math_sin_angle16(0x14000 - p->rot.y) * 4.5f);
            p->velocity.y = 14.0f;
            p->acceleration.y = -2.5f;
            p->acceleration.x = p->acceleration.z = 0.0f;
            p->step = 3;
            return;
        }
        if (pl_landed((Fighter *)p, 0.0f)) {
            pl_change_state((Fighter *)p, 6, 0);
            return;
        }
        pl_apply_velocity((Fighter *)p);
        pl_apply_acceleration((Fighter *)p);
        break;
    case 2:
        if (STEP_SCALE(p) || --p->t0 == 0) {
            p->step++;
        }
        break;
    case 3:
        STEP_SCALE(p);
        if (p->velocity.y < 0.0f && pl_landed((Fighter *)p, 0.0f)) {
            pl_change_state((Fighter *)p, 6, 0);
            return;
        }
        pl_apply_velocity((Fighter *)p);
        pl_apply_acceleration((Fighter *)p);
        break;
    }
}

void pl_gunrock_mode01_03_enter(Player *p)
{
    switch (p->mode_var) {
    case 0:
        pl_gunrock_mode01_03_enter_v0(p);
        break;
    case 1:
        pl_gunrock_mode01_03_enter_v1(p);
        break;
    }
}

void pl_gunrock_mode01_03_update(Player *p)
{
    switch (p->mode_var) {
    case 0:
        pl_gunrock_mode01_03_update_v0(p);
        break;
    case 1:
        pl_gunrock_mode01_03_update_v1(p);
        break;
    }
}

void pl_gunrock_attack_state_update(Player *p)
{
    switch (p->special) {
    case 1:
        gunrock_sp1_dispatch(p);
        break;
    case 2:
        gunrock_sp2_dispatch(p);
        break;
    case 3:
        gunrock_sp3_dispatch(p);
        break;
    case 4:
        gunrock_sp4_dispatch(p);
        break;
    case 5:
        gunrock_sp5_dispatch(p);
        break;
    case 6:
        gunrock_sp6_dispatch(p);
        break;
    case 7:
        gunrock_sp7_dispatch(p);
        break;
    case 8:
        gunrock_sp8_dispatch(p);
        break;
    }
}

static void gunrock_sp5_p0(Player *p)
{
    Sub72bc *sub = &p->sub;
    signed char one;

    p->phase++;
    p->velocity.x = p->velocity.z = p->velocity.y = 0.0f;
    p->acceleration.x = p->acceleration.z = p->acceleration.y = 0.0f;
    p->attack_kind = 0;
    pl_start_motion((Fighter *)p, 1, 96);
    p->no_turn = p->no_guard = (one = 1);
    sub->f0d = one;
    p->t0 = 48;
    p->t1 = 58;
    p->t2 = 65;
    p->t3 = 111;
    p->sub_state = 0;
}

static void gunrock_sp5_p1(Player *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (--p->t0 == 0) {
        pl_start_hit_freeze(p, 0);
        fx_spawn_18((GameObject *)p, 0);
        snd_play_char_voice((Fighter *)p, 28);
        p->phase++;
    }
    p->t1--;
    p->t2--;
    p->t3--;
}

static void gunrock_sp5_p2(Player *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    p->scale.x += 0.099999994f;
    p->scale.y += 0.099999994f;
    p->scale.z += 0.099999994f;
    if (--p->t1 == 0) {
        p->phase++;
    }
    p->t2--;
    p->t3--;
}

static void gunrock_sp5_p3(Player *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    p->scale.x -= 0.0099999998f;
    p->scale.y -= 0.0099999998f;
    p->scale.z -= 0.0099999998f;
    if (--p->t2 == 0) {
        p->phase++;
    }
    p->t3--;
}

static void gunrock_sp5_p4(Player *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (--p->t3 == 0) {
        obj_set_record_char((GameObject *)p, 112);
        snd_play_char_voice((Fighter *)p, 48);
        p->velocity.x = math_cos_angle16(0x14000 - p->rot.y) * 20.0f;
        p->velocity.y = 0.0f;
        p->velocity.z = math_sin_angle16(0x14000 - p->rot.y) * 20.0f;
        p->t0 = 126;
        p->t1 = 10;
        p->t3 = 10;
        p->phase++;
    }
}

static void gunrock_sp5_p5(Player *p)
{
    p->t0--;
    pl_step_motion((Fighter *)p);
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
    if (--p->t1 == 0) {
        p->t1 = 10;
        obj_set_record_char((GameObject *)p, 112);
    }
    switch (p->sub_state) {
    case 16:
        p->velocity.y = 38.699997f;
        p->acceleration.y = -2.0f;
        p->sub_state++;
        p->attack_kind = 2;
    case 17:
        if (p->velocity.y < 0.0f && pl_landed((Fighter *)p, 0.0f)) {
            cam_set_shake_ramp(20, 10);
            p->velocity.y = 0.0f;
            p->attack_kind = 0;
            p->sub_state = 0;
        }
        break;
    default:
        if (p->buttons_trg & 4) {
            p->sub_state = 16;
        }
        if (pl_no_ground((Fighter *)p)) {
            pl_apply_gravity((Fighter *)p);
            break;
        }
        fx_spawn_17((GameObject *)p, 1);
        if (--p->t3 == 0) {
            p->t3 = 10;
            cam_set_shake_ramp(10, 10);
            fx_spawn_double_ring(p->id, &p->position);
        }
        if (hit_probe_step_by_velocity(p, 60.0f, &p->floor_offset) == 2) {
            p->position.y += p->floor_offset;
        }
        if (p->buttons_hold & 0xf0) {
            p->target_heading = pl_stick_dir_angle((Fighter *)p) + g_cam_yaw16;
            p->rot.y = p->target_heading;
        }
        if (p->f71ed) {
            int x;
            p->rot.y = pl_angle_to_opponent((Fighter *)p);
            x = p->t0;
            if ((unsigned char)(x & 31) == 0) {
                p->sub_state = 16;
            }
        }
        p->velocity.x = math_cos_angle16(0x14000 - p->rot.y) * 16.0f;
        p->velocity.y = 0.0f;
        p->velocity.z = math_sin_angle16(0x14000 - p->rot.y) * 16.0f;
        if (game_is_battle_active() == 0) {
            p->t0 = 0;
        }
        if (p->t0 <= 0) {
            pl_start_motion((Fighter *)p, 1, 97);
            p->phase++;
        }
        break;
    }
}

static void gunrock_sp5_p6(Player *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->scale.x <= k_gunrock_special5_scales[p->char_id].scale) {
        pl_reset_scale((Fighter *)p);
    } else {
        p->scale.x -= 0.099999994f;
        p->scale.y -= 0.099999994f;
        p->scale.z -= 0.099999994f;
    }
    if (p->motion_done) {
        p->phase++;
    }
}

static void gunrock_sp5_p7(Player *p)
{
    p->special = 0;
    pl_end_action_choose_state((Fighter *)p);
}

static void gunrock_sp5_dispatch(Player *p)
{
    switch (p->phase) {
    case 0:
        gunrock_sp5_p0(p);
        break;
    case 1:
        gunrock_sp5_p1(p);
        break;
    case 2:
        gunrock_sp5_p2(p);
        break;
    case 3:
        gunrock_sp5_p3(p);
        break;
    case 4:
        gunrock_sp5_p4(p);
        break;
    case 5:
        gunrock_sp5_p5(p);
        break;
    case 6:
        gunrock_sp5_p6(p);
        break;
    case 7:
        gunrock_sp5_p7(p);
        break;
    }
}

static void gunrock_sp7_p0(Player *p)
{
    p->phase++;
    p->velocity.x = p->velocity.z = p->velocity.y = 0.0f;
    p->acceleration.x = p->acceleration.z = p->acceleration.y = 0.0f;
    p->attack_kind = 2;
    pl_start_motion((Fighter *)p, 1, 96);
    p->no_turn = p->no_guard = 1;
    p->t0 = 48;
    p->t1 = 58;
    p->t2 = 65;
    p->t3 = 111;
    p->sub_state = 16;
}

static void gunrock_sp7_dispatch(Player *p)
{
    switch (p->phase) {
    case 0:
        gunrock_sp7_p0(p);
        break;
    case 1:
        gunrock_sp5_p1(p);
        break;
    case 2:
        gunrock_sp5_p2(p);
        break;
    case 3:
        gunrock_sp5_p3(p);
        break;
    case 4:
        gunrock_sp5_p4(p);
        break;
    case 5:
        gunrock_sp5_p5(p);
        break;
    case 6:
        gunrock_sp5_p6(p);
        break;
    case 7:
        gunrock_sp5_p7(p);
        break;
    }
}

static void gunrock_sp2_p0(Player *p)
{
    p->phase++;
    p->velocity.x = p->velocity.z = p->velocity.y = 0.0f;
    p->acceleration.x = p->acceleration.z = p->acceleration.y = 0.0f;
    p->attack_kind = 0;
    pl_start_motion((Fighter *)p, 1, -112);
    p->no_turn = p->no_guard = 1;
    if ((p->gauge -= 480.0f) < 0)
        p->gauge = 0;
}

static void gunrock_sp2_p1(Player *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->motion_done) {
        p->velocity.y = 77.399994f;
        p->acceleration.y = -4.0f;
        pl_start_motion((Fighter *)p, 1, 100);
        p->attack_kind = 2;
        snd_play_char_voice((Fighter *)p, 25);
        p->phase++;
    }
}

static void gunrock_sp2_p2(Player *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
    if (p->velocity.y < 0.0f && pl_landed((Fighter *)p, 0.0f)) {
        cam_set_shake_ramp(60, 60);
        fx_spawn_19((GameObject *)p, 0);
        p->velocity.y = 0.0f;
        p->acceleration.y = 0.0f;
        p->attack_kind = 0;
        pl_start_motion((Fighter *)p, 1, 101);
        pl_force_grounded_opponent_hit(p, 115);
        p->t0 = 20;
        p->phase++;
    }
}

static void gunrock_sp2_p3(Player *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->f719e == 1) {
        pl_spawn_floor_impact(p);
    }
    if (--p->t0 == 0) {
        fx_spawn_19((GameObject *)p, 1);
    }
    if (((p->opponent->f71a4 << 8) + p->opponent->f71a5) == 0x2ad) {
        fx_spawn_17((GameObject *)p, 3);
        fx_spawn_hit_effect(&p->opponent->position, &p->rot, 1 - p->id, 1);
    }
    if (p->motion_done) {
        pl_start_motion((Fighter *)p, 1, 103);
        p->phase++;
    }
}

static void gunrock_sp2_p4(Player *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->motion_done) {
        p->phase++;
    }
}

static void gunrock_sp2_p5(Player *p)
{
    p->special = 0;
    pl_end_action_choose_state((Fighter *)p);
}

static void gunrock_sp4_p0(Player *p)
{
    p->phase++;
    p->velocity.y = 77.399994f;
    p->acceleration.y = -4.0f;
    pl_start_motion((Fighter *)p, 1, 100);
    p->no_turn = p->no_guard = 1;
    if ((p->gauge -= 480.0f) < 0)
        p->gauge = 0;
    snd_play_char_voice((Fighter *)p, 25);
}

static void gunrock_sp2_dispatch(Player *p)
{
    switch (p->phase) {
    case 0:
        gunrock_sp2_p0(p);
        break;
    case 1:
        gunrock_sp2_p1(p);
        break;
    case 2:
        gunrock_sp2_p2(p);
        break;
    case 3:
        gunrock_sp2_p3(p);
        break;
    case 4:
        gunrock_sp2_p4(p);
        break;
    case 5:
        gunrock_sp2_p5(p);
        break;
    }
}

static void gunrock_sp4_dispatch(Player *p)
{
    switch (p->phase) {
    case 0:
        gunrock_sp4_p0(p);
        break;
    case 1:
        gunrock_sp2_p2(p);
        break;
    case 2:
        gunrock_sp2_p3(p);
        break;
    case 3:
        gunrock_sp2_p4(p);
        break;
    case 4:
        gunrock_sp2_p5(p);
        break;
    }
}

static void gunrock_sp6_p0(Player *p)
{
    p->phase++;
    p->velocity.x = p->velocity.z = p->velocity.y = 0.0f;
    p->acceleration.x = p->acceleration.z = p->acceleration.y = 0.0f;
    p->attack_kind = 0;
    pl_start_motion((Fighter *)p, 1, -112);
    p->no_turn = p->no_guard = 1;
    snd_play_char_voice((Fighter *)p, 27);
}

static void gunrock_sp6_p1(Player *p)
{
    p->f105 = 2;
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->motion_done) {
        p->velocity.y = 77.399994f;
        p->acceleration.y = -4.0f;
        pl_start_motion((Fighter *)p, 1, 100);
        p->attack_kind = 2;
        p->phase++;
    }
}

static void gunrock_sp6_p2(Player *p)
{
    p->f105 = 2;
    pl_step_motion((Fighter *)p);
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
    if (p->velocity.y < 0.0f) {
        pl_start_motion((Fighter *)p, 1, 99);
        p->t0 = 24;
        p->phase++;
    }
}

static void gunrock_sp6_p3(Player *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (--p->t0 == 0) {
        pl_start_hit_freeze(p, 0);
    }
    if (p->motion_done) {
        pl_start_motion((Fighter *)p, 1, 100);
        p->phase++;
    }
}

static void gunrock_sp6_p4(Player *p)
{
    Vec3 pos;

    pl_step_motion((Fighter *)p);
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
    if (p->velocity.y < 0.0f && pl_landed((Fighter *)p, 0.0f)) {
        cam_set_shake_ramp(60, 60);
        pos = p->position;
        pos.y += 50.0f;
        fx_spawn_spark_rings(p->id, &pos, 2.0f, 150.0f);
        fx_spawn_19((GameObject *)p, 0);
        p->velocity.y = 0.0f;
        p->acceleration.y = 0.0f;
        p->attack_kind = 0;
        pl_start_motion((Fighter *)p, 1, 101);
        pl_force_grounded_opponent_hit(p, 115);
        p->t0 = 20;
        p->phase++;
    }
}

static void gunrock_sp6_p5(Player *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->f719e == 1) {
        pl_spawn_floor_impact(p);
    }
    if (--p->t0 == 0) {
        p->t0 = 20;
        fx_spawn_19((GameObject *)p, 1);
    }
    if (((p->opponent->f71a4 << 8) + p->opponent->f71a5) == 0x2ad) {
        fx_spawn_17((GameObject *)p, 3);
        fx_spawn_hit_effect(&p->opponent->position, &p->rot, 1 - p->id, 1);
    }
    if (p->motion_done) {
        pl_start_motion((Fighter *)p, 1, 102);
        snd_play_char_voice((Fighter *)p, 26);
        fx_spawn_gunrock_rock((Fighter *)p, 127);
        p->t0 = 90;
        p->t1 = 10;
        p->t2 = 12;
        p->t3 = 0;
        p->phase++;
    }
}

static void gunrock_sp6_p6(Player *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (--p->t2 == 0) {
        cam_set_shake_ramp(10, 10);
        pl_spawn_floor_impact(p);
        p->t2 = 12;
    }
    if (--p->t1 == 0) {
        switch (p->t3) {
        case 4:
        case 9:
        case 13:
        case 18:
        case 23:
            fx_spawn_gunrock_rock((Fighter *)p, 127);
            break;
        default:
            fx_spawn_gunrock_rock((Fighter *)p, p->t3);
            break;
        }
        p->t3++;
        p->t1 = 4;
    }
    if (--p->t0 == 0) {
        pl_start_motion((Fighter *)p, 1, 103);
        p->phase++;
    }
}

static void gunrock_sp6_p7(Player *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->motion_done) {
        p->phase++;
    }
}

static void gunrock_sp6_p8(Player *p)
{
    p->special = 0;
    pl_end_action_choose_state((Fighter *)p);
}

static void gunrock_sp8_p0(Player *p)
{
    p->phase++;
    p->velocity.y = 77.399994f;
    p->acceleration.y = -4.0f;
    pl_start_motion((Fighter *)p, 1, 100);
    p->no_turn = p->no_guard = 1;
    snd_play_char_voice((Fighter *)p, 27);
}

static void gunrock_sp6_dispatch(Player *p)
{
    switch (p->phase) {
    case 0:
        gunrock_sp6_p0(p);
        break;
    case 1:
        gunrock_sp6_p1(p);
        break;
    case 2:
        gunrock_sp6_p2(p);
        break;
    case 3:
        gunrock_sp6_p3(p);
        break;
    case 4:
        gunrock_sp6_p4(p);
        break;
    case 5:
        gunrock_sp6_p5(p);
        break;
    case 6:
        gunrock_sp6_p6(p);
        break;
    case 7:
        gunrock_sp6_p7(p);
        break;
    case 8:
        gunrock_sp6_p8(p);
        break;
    }
}

static void gunrock_sp8_dispatch(Player *p)
{
    switch (p->phase) {
    case 0:
        gunrock_sp8_p0(p);
        break;
    case 1:
        gunrock_sp6_p2(p);
        break;
    case 2:
        gunrock_sp6_p3(p);
        break;
    case 3:
        gunrock_sp6_p4(p);
        break;
    case 4:
        gunrock_sp6_p5(p);
        break;
    case 5:
        gunrock_sp6_p6(p);
        break;
    case 6:
        gunrock_sp6_p7(p);
        break;
    case 7:
        gunrock_sp6_p8(p);
        break;
    }
}

static void gunrock_sp1_p0(Player *p)
{
    p->phase++;
    p->velocity.x = p->velocity.z = p->velocity.y = 0.0f;
    p->acceleration.x = p->acceleration.z = p->acceleration.y = 0.0f;
    p->attack_kind = 0;
    pl_start_motion((Fighter *)p, 1, 105);
    p->no_turn = p->no_guard = 1;
    if ((p->gauge -= 240.0f) < 0)
        p->gauge = 0;
    p->rot.y = pl_angle_to_opponent((Fighter *)p);
    p->t0 = 13;
    p->t1 = 23;
}

static void gunrock_sp1_p1(Player *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (--p->t0 == 0) {
    }
    if (--p->t1 == 0) {
        fx_spawn_gunrock_spark((GameObject *)p, 0);
        snd_play_char_voice((Fighter *)p, 25);
    }
    if (p->motion_done) {
        p->phase++;
    }
}

static void gunrock_sp1_p2(Player *p)
{
    p->special = 0;
    pl_end_action_choose_state((Fighter *)p);
}

static void gunrock_sp1_dispatch(Player *p)
{
    switch (p->phase) {
    case 0:
        gunrock_sp1_p0(p);
        break;
    case 1:
        gunrock_sp1_p1(p);
        break;
    case 2:
        gunrock_sp1_p2(p);
        break;
    }
}

static void gunrock_sp3_p0(Player *p)
{
    p->phase++;
    p->velocity.x = p->velocity.z = p->velocity.y = 0.0f;
    p->acceleration.x = p->acceleration.z = p->acceleration.y = 0.0f;
    pl_start_motion((Fighter *)p, 1, 104);
    p->no_turn = p->no_guard = 1;
    if ((p->gauge -= 240.0f) < 0)
        p->gauge = 0;
    p->rot.y = pl_angle_to_opponent((Fighter *)p);
    p->t0 = 5;
    p->t1 = 19;
    p->t2 = 37;
}

static void gunrock_sp3_p1(Player *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (--p->t0 == 0) {
    }
    if (--p->t1 == 0) {
        fx_spawn_gunrock_spark((GameObject *)p, 1);
        snd_play_char_voice((Fighter *)p, 25);
    }
    if (--p->t2 == 0) {
        p->velocity.y = -12.0f;
        p->acceleration.y = -1.1999999f;
        p->phase++;
    }
}

static void gunrock_sp3_p2(Player *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
    if (p->velocity.y < 0.0f && pl_landed((Fighter *)p, 0.0f)) {
        p->velocity.y = 0.0f;
        p->acceleration.y = 0.0f;
        p->attack_kind = 0;
        pl_change_state((Fighter *)p, 6, 0);
    }
}

static void gunrock_sp3_dispatch(Player *p)
{
    switch (p->phase) {
    case 0:
        gunrock_sp3_p0(p);
        break;
    case 1:
        gunrock_sp3_p1(p);
        break;
    case 2:
        gunrock_sp3_p2(p);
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
    signed char id; /* 0x0003 */
    signed char kind; /* 0x0004 */
    char p0005[3];
    signed char state; /* 0x0008 */
    signed char sub; /* 0x0009 */
    signed char step; /* 0x000A */
    signed char step2; /* 0x000B */
    signed char phase; /* 0x000C */
    char p000d[0x1C - 0x0D];
    Pl_g *owner; /* 0x001C */
    Vec3 pos; /* 0x0020 */
    Rot3 rot; /* 0x002C */
    Vec3 vel; /* 0x0038 */
    Vec3 acc; /* 0x0044 */
    char p0050[0xEC - 0x50];
    short timer; /* 0x00EC */
    short fee; /* 0x00EE */
    short ff0; /* 0x00F0 */
    short ff2; /* 0x00F2 */
    char p00f4[0x2D9 - 0xF4];
    signed char f2d9; /* 0x02D9 */
    char p02da[2];
    unsigned int buttons; /* 0x02DC */
    unsigned int f2e0;
    unsigned int pressed; /* 0x02E4 */
    char p02e8[0x300 - 0x2E8];
    Mat_g mats[8][20]; /* 0x0300 */
    char p7100[0x710B - 0x7100];
    signed char f710b; /* 0x710B */
    signed char f710c;
    char p710d[0x719E - 0x710D];
    unsigned short motion_frame; /* 0x719E */
    char p71a0[0x71A8 - 0x71A0];
    signed char f71a8; /* 0x71A8 */
    signed char f71a9;
    char p71aa[0x71BA - 0x71AA];
    signed char state_id; /* 0x71BA */
    char p71bb;
    signed char f71bc; /* 0x71BC */
    char p71bd[0x71C8 - 0x71BD];
    Obj_g *near_obj; /* 0x71C8 */
    Obj_g *held; /* 0x71CC */
    char p71d0[0x71ED - 0x71D0];
    signed char f71ed; /* 0x71ED */
    char p71ee[0x71F1 - 0x71EE];
    signed char form; /* 0x71F1 */
    char p71f2[2];
    short f71f4; /* 0x71F4 */
    char p71f6[0x7207 - 0x71F6];
    signed char f7207; /* 0x7207 */
    char p7208;
    signed char f7209; /* 0x7209 */
    char p720a[0x720C - 0x720A];
    short f720c; /* 0x720C */
    char p720e[0x721B - 0x720E];
    signed char f721b; /* 0x721B */
    signed char f721c;
    char p721d[0x7236 - 0x721D];
    signed char f7236; /* 0x7236 */
    char p7237;
    signed char f7238; /* 0x7238 */
    char p7239[0x7248 - 0x7239];
    int turn; /* 0x7248 */
    char p724c[0x72B2 - 0x724C];
    unsigned char f72b2; /* 0x72B2 */
    unsigned char f72b3;
    signed char f72b4[5]; /* 0x72B4 */
    char p72b9[0x72D0 - 0x72B9];
};
typedef struct Pl_3 Pl_3;
struct Pl_3 {
    unsigned char active, visible, f2;
    signed char id;
    signed char kind;
    char p05[4];
    signed char f9, fa, fb, fc;
    char p0d[0x1C - 0x0D];
    Pl_3 *owner;
    Vec3 pos;
    Rot3 rot;
    Vec3 vel;
    Vec3 acc;
    char p50[0xEC - 0x50];
    short fec, fee, ff0, ff2;
    char pf4[0x300 - 0xF4];
    Joint mats[8][20];
    char p6e00[0x710A - 0x7100];
    signed char f710a, f710b, f710c;
    char p710d[0x71A8 - 0x710D];
    signed char f71a8, f71a9, f71aa;
    char p71ab[0x71F1 - 0x71AB];
    signed char f71f1;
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
    char phase;
    char f0c;
    char padd[0x1c - 0xd];
    struct Player_g *partner;
    Vec3 pos;
    int f2c;
    int angle;
    char pad34[0x38 - 0x34];
    Vec3 vel;
    Vec3 acc;
    char pad50[0xec - 0x50];
    short fec;
    short fee;
    char padf0[0x300 - 0xf0];
    PlForm_g form[2][20];
    char pad1e80[0x710a - 0x1e80];
    char f710a;
    char f710b;
    char f710c;
    char pad710d[0x71a8 - 0x710d];
    char f71a8;
    char f71a9;
    char pad71aa[0x71f1 - 0x71aa];
    char f71f1;
    char pad71f2[0x72d0 - 0x71f2];
} Player_g;
typedef struct {
    char m[0xB0];
} Mat_4_tail;
typedef struct Pl_4_tail Pl_4_tail;
struct Pl_4_tail {
    unsigned char active, visible, f2;
    signed char id;
    signed char kind;
    char p05[5];
    signed char fa, fb, fc;
    char p0d[0x1C - 0x0D];
    Pl_4_tail *owner;
    Vec3 pos;
    Rot3 rot;
    Vec3 vel;
    Vec3 acc;
    char p50[0x300 - 0x50];
    Mat_4_tail mats[8][20];
    char p7100[0x71A8 - 0x300 - 8 * 20 * 0xB0];
    signed char f71a8, f71a9, f71aa;
    char p71ab[0x71F1 - 0x71AB];
    signed char f71f1;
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
    signed char f71f1;
    char p71f2[0x72BC - 0x71F2];
    ScaleCtrl_g sc;
};
extern void (*g_pl_gunrock_special_tbl[])(Pl_g *p);

void pl_gunrock_state11_update(Pl_g *p)
{
    switch (p->step) {
    case 0:
        switch (p->step2) {
        case 0:
            pl_start_motion((Fighter *)p, 3, 2);
            break;
        case 1:
            pl_start_motion((Fighter *)p, 3, 3);
            break;
        case 2:
            pl_start_motion((Fighter *)p, 3, 5);
            break;
        case 3:
            pl_start_motion((Fighter *)p, 3, 6);
            break;
        }
        p->f71a8 = p->f71a9 = 1;
        p->step++;
        break;
    case 1:
        pl_step_motion((Fighter *)p);
        break;
    }
}

void pl_gunrock_state12_phase0(Pl_g *p)
{
    pl_start_motion((Fighter *)p, 3, p->step2 == 0 ? 1 : 0);
    p->f71a8 = p->f71a9 = 1;
    p->step++;
}

void pl_gunrock_state12_phase1(Pl_g *p)
{
    if (pl_step_motion((Fighter *)p)) {
        pl_end_action_choose_state((Fighter *)p);
        pl_timer_arm_forever((Fighter *)p);
    }
}

void pl_gunrock_state12_update(Pl_g *p)
{
    switch (p->step) {
    case 0:
        pl_gunrock_state12_phase0(p);
        break;
    case 1:
        pl_gunrock_state12_phase1(p);
        break;
    }
}

void pl_gunrock_state31_phase0(Pl_g *p)
{
    pl_gunrock_start_motion_reset_slots((Pl_5_tail *)p, 3, 7);
    p->f71a8 = p->f71a9 = 1;
    p->step2++;
}

void pl_gunrock_state31_phase1(Pl_g *p)
{
    if (pl_gunrock_step_scale_script((Pl_5_tail *)p)) {
        p->step++;
    }
}

void pl_gunrock_state31_update(Pl_g *p)
{
    switch (p->step2) {
    case 0:
        pl_gunrock_state31_phase0(p);
        break;
    case 1:
        pl_gunrock_state31_phase1(p);
        break;
    }
}

int pl_gunrock_check_special_input(Pl_g *p)
{
    if (pl_detect_special_input(p, k_gunrock_check_special_input_commands[1])) {
        return 1;
    }
    if (pl_detect_special_input(p, k_gunrock_check_special_input_commands[0])) {
        return 0;
    }
    if (pl_detect_special_input(p, k_gunrock_check_special_input_commands[2])) {
        return 2;
    }
    return 99;
}

void pl_gunrock_special_move_dispatch(Pl_g *p)
{
    g_pl_gunrock_special_tbl[p->f7209](p);
}

void pl_gunrock_special0_phase0(Pl_3 *p)
{
    Vec3 pos;

    pl_start_motion((Fighter *)p, 4, 3);
    p->f71a8 = p->f71a9 = 1;
    pl_start_motion_owner((Fighter *)p->owner, 4, 51);
    p->owner->f71a8 = p->owner->f71a9 = 1;
    if (!p->owner->f71f1) {
        p->owner->f710a = 1;
    }
    p->owner->pos = p->pos;
    obj_place_linked_ahead((Fighter *)p, 0, 150.0f);
    p->owner->fa = 1;
    thunk_math_mat_get_translate(&g_players[p->id].mats[g_players[p->id].f71f1][8], &pos);
    fx_spawn_hit_effect(&pos, &p->rot, p->id, 1);
    p->fec = 0;
    p->fee = 99;
    p->ff0 = 82;
    p->fa++;
}

void pl_gunrock_special0_phase1(Pl_3 *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    pl_step_motion_owner((Fighter *)p->owner);
    pl_apply_motion_translation((Fighter *)p->owner);
    if (--p->ff0 == 0) {
        pl_start_motion((Fighter *)p, 4, 4);
        p->f71a8 = p->f71a9 = 1;
        pl_start_motion_owner((Fighter *)p->owner, 4, 52);
        p->owner->f71a8 = p->owner->f71a9 = 1;
        if (!p->owner->f71f1) {
            p->owner->f710a = 1;
        }
        p->owner->pos = p->pos;
        p->fa++;
    }
}

void pl_gunrock_special0_phase2(Pl_3 *p)
{
    Vec3 pos;

    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    pl_step_motion_owner((Fighter *)p->owner);
    pl_apply_motion_translation((Fighter *)p->owner);
    if (p->f71aa) {
        pl_start_motion((Fighter *)p, 4, 5);
        p->f71a8 = p->f71a9 = 1;
        pl_start_motion_owner((Fighter *)p->owner, 4, 53);
        p->owner->f71a8 = p->owner->f71a9 = 1;
        if (!p->owner->f71f1) {
            p->owner->f710a = 1;
        }
        p->f710b = 0;
        p->f710c = 0;
        cam_set_shake_ramp(20, 20);
        pl_spawn_floor_impact(p);
        snd_play_side_se(p->id, 16);
        snd_play_char_voice((Fighter *)p->owner, 12);
        thunk_math_mat_get_translate(&g_players[p->id].mats[g_players[p->id].f71f1][4], &pos);
        fx_spawn_hit_effect(&pos, &p->rot, p->id, 3);
        p->owner->pos = p->pos;
        p->fa++;
    }
}

void pl_gunrock_special0_phase3(Pl_3 *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    pl_step_motion_owner((Fighter *)p->owner);
    pl_apply_motion_translation((Fighter *)p->owner);
    if (p->owner->f71aa) {
        if (!p->fec) {
            p->fec = 1;
            obj_set_owner_hit_record((Fighter *)p, 48);
            obj_force_owner_state27((Fighter *)p, 48);
        }
    }
    if (p->f71aa) {
        p->rot.y = (unsigned short)(p->rot.y + 0x8000);
        pl_end_action_choose_state((Fighter *)p);
        p->f71a8 = p->f71a9 = 1;
    }
}

void pl_gunrock_special0_dispatch(Pl_3 *p)
{
    switch (p->fa) {
    case 0:
        pl_gunrock_special0_phase0(p);
        break;
    case 1:
        pl_gunrock_special0_phase1(p);
        break;
    case 2:
        pl_gunrock_special0_phase2(p);
        break;
    case 3:
        pl_gunrock_special0_phase3(p);
        break;
    }
}

void pl_gunrock_special2_phase0(Player_g *p)
{
    Vec3 pos;

    p->partner->pos = p->pos;
    p->partner->angle = (unsigned short)(p->angle + 0x8000);
    pl_start_motion((Fighter *)p, 4, 2);
    p->f71a8 = p->f71a9 = 1;
    pl_start_motion_owner((Fighter *)p->partner, 4, 55);
    p->partner->f71a8 = p->partner->f71a9 = 1;
    p->partner->f710b = 1;
    p->partner->f710c = 1;
    if (!p->partner->f71f1) {
        p->partner->f710a = 1;
    }
    thunk_math_mat_get_translate(g_players[1 - p->slot].mats[g_players[1 - p->slot].f71f1], &pos);
    fx_spawn_hit_effect(&pos, &p->f2c, p->slot, 1);
    p->fec = 67;
    p->fee = 85;
    p->step++;
    p->partner->phase = 2;
    p->partner->f0c = 0;
}

void pl_gunrock_special2_phase1(Player_g *p)
{
    pl_step_motion((Fighter *)p);
    if (p->fec-- <= 0) {
        p->partner->vel.y = -10.0f;
        p->partner->acc.y = -6.3999996f;
        p->partner->vel.x = p->partner->vel.z = 0.0f;
        p->partner->acc.x = p->partner->acc.z = 0.0f;
        p->step++;
        p->partner->f0c++;
    }
    p->fee--;
}

void pl_gunrock_special2_phase2(Player_g *p)
{
    pl_step_motion((Fighter *)p);
    if (p->fee-- <= 0) {
        p->vel.y = -1.0f;
        p->acc.y = -1.1999999f;
        p->vel.x = p->vel.z = 0.0f;
        p->acc.x = p->acc.z = 0.0f;
        p->step++;
    }
}

void pl_gunrock_special2_phase3(Player_g *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
    if (pl_landed((Fighter *)p, 0.0f)) {
        pl_spawn_hit_effect_with_se((Fighter *)p);
        pl_start_motion((Fighter *)p, 0, 9);
        p->step++;
    }
}

void pl_gunrock_special2_phase4(Player_g *p)
{
    pl_apply_motion_translation((Fighter *)p);
    if (pl_step_motion((Fighter *)p)) {
        pl_end_action_choose_state((Fighter *)p);
    }
}

void pl_gunrock_special2_dispatch(Player_g *p)
{
    switch (p->step) {
    case 0:
        pl_gunrock_special2_phase0(p);
        break;
    case 1:
        pl_gunrock_special2_phase1(p);
        break;
    case 2:
        pl_gunrock_special2_phase2(p);
        break;
    case 3:
        pl_gunrock_special2_phase3(p);
        break;
    case 4:
        pl_gunrock_special2_phase4(p);
        break;
    }
}

void pl_gunrock_victim_phase0(Player_g *p)
{
    if (p->partner->ctrl != 2) {
        pl_end_action_choose_state((Fighter *)p);
    }
}

void pl_gunrock_victim_phase1(Pl_4_tail *p)
{
    pl_step_motion_owner((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->f71aa) {
        pl_change_state((Fighter *)p, 15, 0);
    }
}

void pl_gunrock_victim_phase2(Pl_4_tail *p)
{
    Vec3 pos;

    switch (p->fc) {
    case 0:
        pl_step_motion_owner((Fighter *)p);
        pl_apply_motion_translation((Fighter *)p);
        break;
    case 1:
        pl_step_motion_owner((Fighter *)p);
        pl_apply_velocity((Fighter *)p);
        pl_apply_acceleration((Fighter *)p);
        if (pl_landed((Fighter *)p, 0.0f)) {
            pl_start_motion_owner((Fighter *)p, 2, -125);
            p->f71a8 = p->f71a9 = 1;
            p->fc++;
        }
        break;
    case 2:
        cam_set_shake_ramp(10, 10);
        pl_spawn_floor_impact(p);
        thunk_math_mat_get_translate(&g_players[p->id].mats[g_players[p->id].f71f1][2], &pos);
        fx_spawn_hit_effect(&pos, &p->rot, p->id, 1);
        snd_play_side_se(p->id, 3);
        snd_play_char_voice((Fighter *)p, 12);
        obj_set_owner_hit_record((Fighter *)p->owner, 50);
        obj_force_owner_state27((Fighter *)p->owner, 50);
        break;
    }
}

void pl_gunrock_victim_dispatch(Player_g *p)
{
    switch (p->phase) {
    case 0:
        pl_gunrock_victim_phase0(p);
        break;
    case 1:
        pl_gunrock_victim_phase1((Pl_4_tail *)p);
        break;
    case 2:
        pl_gunrock_victim_phase2((Pl_4_tail *)p);
        break;
    }
}

void pl_gunrock_ease_scale(Pl_5_tail *p, int rec_idx, int lower, short tbl_idx)
{
    ScaleCtrl_g *sc = &p->sc;
    float tbl[5][112] = {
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
            if (tbl[tbl_idx][sc->frame] > p->x) {
                p->x += tbl[tbl_idx][sc->frame] / 8.0f;
                p->y = p->z = p->x;
                if (p->x > tbl[tbl_idx][sc->frame]) {
                    p->y = p->z = p->x = tbl[tbl_idx][sc->frame];
                }
            } else {
                p->y = p->z = p->x = tbl[tbl_idx][sc->frame];
            }
        } else {
            if (p->mats[p->f71f1][rec_idx].x < tbl[tbl_idx][sc->frame]) {
                p->mats[p->f71f1][rec_idx].x += tbl[tbl_idx][sc->frame] / 8.0f;
                p->mats[p->f71f1][rec_idx].y = p->mats[p->f71f1][rec_idx].z =
                    p->mats[p->f71f1][rec_idx].x;
                if (p->mats[p->f71f1][rec_idx].x > tbl[tbl_idx][sc->frame]) {
                    p->mats[p->f71f1][rec_idx].y = p->mats[p->f71f1][rec_idx].z =
                        p->mats[p->f71f1][rec_idx].x = tbl[tbl_idx][sc->frame];
                }
            } else {
                p->mats[p->f71f1][rec_idx].y = p->mats[p->f71f1][rec_idx].z =
                    p->mats[p->f71f1][rec_idx].x = tbl[tbl_idx][sc->frame];
            }
        }
    } else {
        if (rec_idx == -1) {
            if (p->x > 1.0f) {
                p->x -= tbl[tbl_idx][sc->frame] / 8.0f;
                p->y = p->z = p->x;
                if (1.0f > p->x) {
                    p->y = p->z = p->x = 1.0f;
                }
            } else {
                p->y = p->z = p->x = 1.0f;
            }
        } else {
            if (p->mats[p->f71f1][rec_idx].x > 1.0f) {
                p->mats[p->f71f1][rec_idx].x -= tbl[tbl_idx][sc->frame] / 8.0f;
                p->mats[p->f71f1][rec_idx].y = p->mats[p->f71f1][rec_idx].z =
                    p->mats[p->f71f1][rec_idx].x;
                if (1.0f > p->mats[p->f71f1][rec_idx].x) {
                    p->mats[p->f71f1][rec_idx].y = p->mats[p->f71f1][rec_idx].z =
                        p->mats[p->f71f1][rec_idx].x = 1.0f;
                }
            } else {
                p->mats[p->f71f1][rec_idx].y = p->mats[p->f71f1][rec_idx].z =
                    p->mats[p->f71f1][rec_idx].x = 1.0f;
            }
        }
    }
}

int pl_gunrock_step_scale_script(Pl_5_tail *p)
{
    ScaleCtrl_g *sc = &p->sc;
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
        switch (sc->phase[i]) {
        case 0:
            if (t_start[i][sc->frame] == -1) {
                break;
            }
            if (++sc->timer[i] == t_start[i][sc->frame]) {
                sc->phase[i]++;
            }
            break;
        case 1:
            switch (t_kind[i][sc->frame]) {
            case 0:
                pl_gunrock_ease_scale(p, 6, 0, i);
                break;
            case 1:
                pl_gunrock_ease_scale(p, 10, 0, i);
                break;
            case 2:
                pl_gunrock_ease_scale(p, 13, 0, i);
                break;
            case 3:
                pl_gunrock_ease_scale(p, 16, 0, i);
                break;
            case 4:
                pl_gunrock_ease_scale(p, 6, 0, i);
                pl_gunrock_ease_scale(p, 10, 0, i);
                break;
            case 5:
                pl_gunrock_ease_scale(p, 13, 0, i);
                pl_gunrock_ease_scale(p, 16, 0, i);
                break;
            case 6:
                pl_gunrock_ease_scale(p, -1, 0, i);
                break;
            }
            if (++sc->timer[i] == t_end[i][sc->frame]) {
                sc->phase[i]++;
            }
            break;
        case 2:
            switch (t_kind[i][sc->frame]) {
            case 0:
                pl_gunrock_ease_scale(p, 6, 1, i);
                break;
            case 1:
                pl_gunrock_ease_scale(p, 10, 1, i);
                break;
            case 2:
                pl_gunrock_ease_scale(p, 13, 1, i);
                break;
            case 3:
                pl_gunrock_ease_scale(p, 16, 1, i);
                break;
            case 4:
                pl_gunrock_ease_scale(p, 6, 1, i);
                pl_gunrock_ease_scale(p, 10, 1, i);
                break;
            case 5:
                pl_gunrock_ease_scale(p, 13, 1, i);
                pl_gunrock_ease_scale(p, 16, 1, i);
                break;
            case 6:
                pl_gunrock_ease_scale(p, -1, 1, i);
                break;
            }
            break;
        }
    }
    return pl_step_motion((Fighter *)p);
}

void pl_gunrock_start_motion_reset_slots(Pl_5_tail *p, char a, char b)
{
    int i;
    ScaleCtrl_g *sc = &p->sc;
    for (i = 0; i < 5; i++) {
        sc->phase[i] = 0;
        sc->timer[i] = 0;
    }
    sc->frame = b;
    pl_reset_scale((Fighter *)p);
    pl_start_motion((Fighter *)p, a, b);
}
