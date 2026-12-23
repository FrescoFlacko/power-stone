/* @unit 0c07282c-0c073814 -extra=a=400 -macsave=1 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct Pl Pl;
struct Pl {
    unsigned char active, visible, f2;
    signed char id;
    signed char kind;
    char p05[4];
    signed char f9, fa, fb, fc;
    char p0d[0x1C - 0x0D];
    Pl *owner;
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
    Pl *hits[10];
    signed char nhits;
    char p145[0x294 - 0x145];
    Pl *targets[5];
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
    Pl *f71cc;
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
    char p721b[0x721E - 0x721B];
    signed char f721e;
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
typedef struct Player {
    char p0[0xA];
    signed char phase;
    char pb[0xF0 - 0xB];
    short ff0;
    char pf2[0x300 - 0xF2];
    Joint mats[2][20];
    char p1e80[0x71AA - 0x1E80];
    signed char f71aa;
    char p71ab[0x71F1 - 0x71AB];
    signed char f71f1;
} Player;
typedef struct Pl_3 Pl_3;
struct Pl_3 {
    char p0[3];
    signed char id; /* 0x003 */
    signed char kind; /* 0x004 */
    char p5[0xA - 5];
    signed char phase; /* 0x00A */
    signed char f0b;
    char p0c[0x1C - 0xC];
    Pl_3 *link; /* 0x01C */
    Vec3 pos; /* 0x020 */
    Rot3 rot; /* 0x02C */
    Vec3 vel; /* 0x038 */
    Vec3 acc; /* 0x044 */
    char p50[0xEC - 0x50];
    short fec;
    short fee;
    short ff0;
    short ff2;
    char pf4[0x106 - 0xF4];
    signed char f106;
    char p107;
    signed char f108;
    char p109[0x27C - 0x109];
    signed char f27c;
    char p27d[0x2D9 - 0x27D];
    signed char f2d9;
    char p2da[0x2DC - 0x2DA];
    int f2dc;
    char p2e0[0x300 - 0x2E0];
    Joint mats[8][20]; /* 0x300 */
    char p7100[0x710A - 0x300 - 8 * 20 * 0xB0];
    signed char f710a;
    signed char f710b;
    signed char f710c;
    char p710d[0x719E - 0x710D];
    unsigned short f719e;
    char p71a0[0x71A8 - 0x71A0];
    signed char f71a8;
    signed char f71a9;
    signed char f71aa;
    char p71ab[0x71BA - 0x71AB];
    signed char state; /* 0x71BA */
    char p71bb;
    signed char f71bc;
    char p71bd[0x71DF - 0x71BD];
    signed char f71df;
    char p71e0[0x71F1 - 0x71E0];
    signed char f71f1;
    char p71f2[2];
    short f71f4;
    char p71f6[0x7205 - 0x71F6];
    signed char f7205;
    char p7206[3];
    signed char f7209;
    signed char f720a;
    signed char f720b;
    char p720c[0x7214 - 0x720C];
    signed char f7214;
    char p7215[0x721E - 0x7215];
    signed char f721e;
    signed char f721f;
    char p7220[0x7223 - 0x7220];
    signed char f7223;
    char p7224[0x722C - 0x7224];
    float f722c;
    char p7230[0x7238 - 0x7230];
    signed char f7238;
    char p7239[0x7243 - 0x7239];
    signed char f7243;
    char p7244[0x7250 - 0x7244];
    float f7250;
    float f7254[2];
};
#define FABS(x) _builtin_fabsf(x)
extern void (*g_pl_jack_update_action_tbl[])(Pl_3 *);
void pl_jack_mode01_03_update(Pl_3 *p);
void pl_jack_mode04_update(Pl_3 *p);
void pl_jack_mode12_update(Pl_3 *p);
void pl_jack_mode01_03_enter(Pl_3 *p);
extern void (*g_pl_jack_start_action_tbl[])(Pl *p);

void pl_jack_state_enter(Pl *p)
{
    switch (p->f721f) {
    case 0:
    case 2:
        p->ff0 = 0;
        g_pl_jack_start_action_tbl[p->f7238](p);
        break;
    case 1:
    case 3:
        switch (p->f721e) {
        case 0:
            pl_jack_mode01_03_enter((Pl_3 *)p);
            break;
        default:
            pl_mode01_03_enter((Fighter *)p);
            break;
        }
        break;
    case 4:
        pl_mode04_enter((Fighter *)p);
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
        p->fec = 20;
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
    p->f71a8 = p->f71a9 = 1;
}

void pl_jack_start_motion_16(Pl *p)
{
    pl_start_motion((Fighter *)p, 1, 16);
}

void pl_jack_start_motion_24(Pl *p)
{
    pl_start_motion((Fighter *)p, 1, 24);
}

void pl_jack_start_motion_17(Pl *p)
{
    pl_start_motion((Fighter *)p, 1, 17);
}

void pl_jack_start_motion_25(Pl *p)
{
    pl_start_motion((Fighter *)p, 1, 25);
}

void pl_jack_start_motion_18(Pl *p)
{
    pl_start_motion((Fighter *)p, 1, 18);
}

void pl_jack_start_motion_27(Pl *p)
{
    pl_start_motion((Fighter *)p, 1, 27);
}

void pl_jack_start_motion_20(Pl *p)
{
    pl_start_motion((Fighter *)p, 1, 20);
}

void pl_jack_start_motion_26(Pl *p)
{
    pl_start_motion((Fighter *)p, 1, 26);
}

void pl_jack_start_motion_19(Pl *p)
{
    pl_start_motion((Fighter *)p, 1, 19);
}

void pl_jack_start_motion_26_b(Pl *p)
{
    pl_start_motion((Fighter *)p, 1, 26);
}

void pl_jack_start_motion_2(Pl *p)
{
    pl_start_motion((Fighter *)p, 1, 2);
}

void pl_jack_start_motion_28(Pl *p)
{
    pl_start_motion((Fighter *)p, 1, 28);
}

void pl_jack_start_motion_0(Pl *p)
{
    pl_start_motion((Fighter *)p, 1, 0);
}

void pl_jack_start_motion_3(Pl *p)
{
    pl_start_motion((Fighter *)p, 1, 3);
}

void pl_jack_start_motion_0_b(Pl *p)
{
    pl_start_motion((Fighter *)p, 1, 0);
}

void pl_jack_start_motion_1(Pl *p)
{
    pl_start_motion((Fighter *)p, 1, 1);
}

void pl_jack_start_motion_2_b(Pl *p)
{
    pl_start_motion((Fighter *)p, 1, 2);
}

void pl_jack_start_motion_3_b(Pl *p)
{
    pl_start_motion((Fighter *)p, 1, 3);
}

void pl_jack_start_motion_4(Pl *p)
{
    pl_start_motion((Fighter *)p, 1, 4);
    p->fa = 0;
}

void pl_jack_start_motion_5(Pl *p)
{
    pl_start_motion((Fighter *)p, 1, 5);
    p->fa = 0;
}

void pl_jack_start_motion_14(Pl *p)
{
    pl_start_motion((Fighter *)p, 1, 14);
}

void pl_jack_start_motion_48(Pl *p)
{
    pl_start_motion((Fighter *)p, 1, 48);
}

void pl_jack_start_motion_49(Pl *p)
{
    pl_start_motion((Fighter *)p, 1, 49);
}

void pl_jack_update_action_18(Pl *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    switch (p->fa) {
    case 0:
        p->fa = 1;
        p->ff0 = 18;
    case 1:
        if (--p->ff0 == 0) {
            p->fa = 2;
            p->ff0 = 4;
        }
        break;
    case 2:
        p->mats[p->f71f1][11].scale.y += 1.5f;
        p->mats[p->f71f1][7].scale.y += 1.5f;
        p->mats[p->f71f1][12].scale.z = 1.0f / p->mats[p->f71f1][11].scale.y;
        p->mats[p->f71f1][8].scale.z = 1.0f / p->mats[p->f71f1][7].scale.y;
        if (--p->ff0 == 0) {
            p->fa = 3;
            p->ff0 = 10;
        }
        break;
    case 3:
        if (--p->ff0 == 0) {
            p->fa = 4;
            p->ff0 = 4;
        }
        break;
    case 4:
        p->mats[p->f71f1][11].scale.y -= 1.5f;
        p->mats[p->f71f1][7].scale.y -= 1.5f;
        p->mats[p->f71f1][12].scale.z = 1.0f / p->mats[p->f71f1][11].scale.y;
        p->mats[p->f71f1][8].scale.z = 1.0f / p->mats[p->f71f1][7].scale.y;
        if (--p->ff0 == 0)
            p->fa = 5;
        break;
    case 5:
        if (p->f71aa)
            pl_end_action_choose_state((Fighter *)p);
        break;
    }
}

void pl_jack_update_action_19(Player *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    switch (p->phase) {
    case 0:
        p->phase = 1;
        p->ff0 = 3;
    case 1:
        if (--p->ff0 == 0) {
            p->phase = 2;
            p->ff0 = 5;
        }
        break;
    case 2:
        if (--p->ff0 == 0) {
            p->phase = 3;
            p->ff0 = 4;
        }
        break;
    case 3:
        if (--p->ff0 == 0) {
            p->phase = 4;
            p->ff0 = 3;
        }
        break;
    case 4:
        if (--p->ff0 == 0) {
            p->phase = 5;
            p->ff0 = 3;
        }
        break;
    case 5:
        p->mats[p->f71f1][14].scale.y += 1.0f;
        p->mats[p->f71f1][15].scale.z = 1.0f / p->mats[p->f71f1][14].scale.y;
        if (--p->ff0 == 0) {
            p->phase = 6;
            p->ff0 = 6;
        }
        break;
    case 6:
        if (--p->ff0 == 0) {
            p->phase = 7;
            p->ff0 = 3;
        }
        break;
    case 7:
        p->mats[p->f71f1][14].scale.y -= 1.0f;
        p->mats[p->f71f1][15].scale.z = 1.0f / p->mats[p->f71f1][14].scale.y;
        if (--p->ff0 == 0) {
            p->phase = 8;
            p->ff0 = 4;
        }
        break;
    case 8:
        if (--p->ff0 == 0) {
            p->phase = 9;
            p->ff0 = 10;
        }
        break;
    case 9:
        if (--p->ff0 == 0) {
            p->phase = 10;
        }
        break;
    case 10:
        if (p->f71aa) {
            pl_end_action_choose_state((Fighter *)p);
        }
        break;
    }
}

void pl_jack_update_action_14(Player *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->f71aa) {
        pl_end_action_choose_state((Fighter *)p);
    }
}

void pl_jack_state_update(Pl_3 *p)
{
    switch (p->f721f) {
    case 0:
    case 2:
        g_pl_jack_update_action_tbl[p->f7238](p);
        break;
    case 1:
    case 3:
        switch (p->f721e) {
        case 0:
            pl_jack_mode01_03_update(p);
            break;
        default:
            pl_mode01_03_update((Fighter *)p);
            break;
        }
        break;
    case 4:
        pl_jack_mode04_update(p);
        break;
    case 5:
        pl_mode05_update((Fighter *)p);
        break;
    case 6:
        pl_mode06_update((Fighter *)p);
        break;
    case 7:
        pl_jack_mode12_update(p);
        break;
    case 8:
        pl_mode08_update((Fighter *)p);
        break;
    case 9:
        pl_mode09_update((Fighter *)p);
        break;
    case 10:
        pl_mode10_update((Fighter *)p);
        break;
    case 11:
        pl_jack_mode11_update((Fighter *)p);
        break;
    case 12:
        pl_jack_mode12_update(p);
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

void pl_jack_update_action_default(Pl_3 *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->f71aa)
        pl_end_action_choose_state((Fighter *)p);
}

void pl_jack_mode01_03_enter(Pl_3 *p)
{
    pl_start_motion((Fighter *)p, 1, 10);
    p->vel.y = -5.0f;
    p->acc.y = 0.5f;
}

void pl_jack_mode01_03_update(Pl_3 *p)
{
    if (p->vel.y <= 0.0f && pl_landed((Fighter *)p, 0.0f)) {
        pl_change_state((Fighter *)p, 6, 0);
        return;
    }
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
    pl_step_motion((Fighter *)p);
    switch (p->phase) {
    case 0:
        p->ff0 = 30;
        p->phase = 1;
    case 1:
        if (--p->ff0 == 0) {
            p->acc.y = -0.5f;
            p->ff0 = 30;
            p->phase = 2;
        }
        break;
    case 2:
        break;
    case 3:
        pl_end_action_choose_state((Fighter *)p);
        break;
    }
}

void pl_jack_mode04_phase0(Pl_3 *p)
{
    if (pl_step_motion((Fighter *)p)) {
        pl_start_motion((Fighter *)p, 1, 54);
        p->f71a8 = p->f71a9 = 1;
        p->vel.x = p->acc.x = p->vel.z = p->acc.z = 0.0f;
        p->vel.y = -10.0f;
        p->acc.y = -1.0f;
        p->f108 = 0;
        p->phase++;
    }
}

void pl_jack_mode04_phase1(Pl_3 *p)
{
    pl_step_motion((Fighter *)p);
    if (g_fighter_distance < 200.0f) {
        p->pos.x += (p->link->pos.x - p->pos.x) / 8.0f;
        p->pos.z += (p->link->pos.z - p->pos.z) / 8.0f;
    }
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
    if (pl_landed((Fighter *)p, 0.0f)) {
        pl_start_motion((Fighter *)p, 1, 56);
        p->phase = 3;
    }
    if (p->f108 && pl_get_hit_count_of_opponent(p) == 1) {
        p->f108 = 0;
        p->phase = 2;
    }
}

void pl_jack_mode04_phase2(Pl_3 *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
    if (pl_landed((Fighter *)p, 0.0f)) {
        pl_start_motion((Fighter *)p, 1, 55);
        p->phase++;
    }
}

void pl_jack_wait_anim_end(Pl_3 *p)
{
    if (pl_step_motion((Fighter *)p))
        pl_end_action_choose_state((Fighter *)p);
}

void pl_jack_mode04_update(Pl_3 *p)
{
    switch (p->phase) {
    case 0:
        pl_jack_mode04_phase0(p);
        break;
    case 1:
        pl_jack_mode04_phase1(p);
        break;
    case 2:
        pl_jack_mode04_phase2(p);
        break;
    case 3:
        pl_jack_wait_anim_end(p);
        break;
    }
}

void pl_jack_mode12_phase0(Pl_3 *p, float vy, float ay)
{
    float d;
    float t;
    float h;

    d = g_fighter_distance;
    if (d <= 1.0f)
        d = 1.0f;
    if (d >= 800.0f)
        d = 800.0f;
    t = -(vy / ay);
    h = (vy * t - ay * t * t) / 2.0f;
    h += FABS(p->pos.y - p->link->pos.y);
    p->f7254[0] = h;
    p->f7254[1] = math_signed_sqrt(p->f7254[0] * 2.0f / -ay) + t;
    d /= p->f7254[1];
    p->vel.x = math_cos_angle16(-p->rot.y + 0x14000) * d;
    p->vel.z = math_sin_angle16(-p->rot.y + 0x14000) * d;
    p->vel.y = vy;
    p->acc.y = ay;
    p->acc.x = p->acc.z = 0.0f;
}

void pl_jack_mode12_jump_at_opponent(Pl_3 *p)
{
    p->f2d9 = 2;
    pl_step_motion((Fighter *)p);
    if (--p->fec <= 0) {
        p->f71bc = 2;
        p->rot.y = pl_angle_to_opponent((Fighter *)p);
        pl_jack_mode12_phase0(p, 35.0f, -3.5f);
        pl_start_motion((Fighter *)p, 1, -105);
        p->f71a8 = p->f71a9 = 1;
        p->fec = 10;
        p->phase++;
    }
}

void pl_jack_mode12_phase1(Pl_3 *p)
{
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
    pl_step_motion((Fighter *)p);
    if (p->f108 && pl_get_hit_count_of_opponent(p) == 1) {
        p->f108 = 0;
        pl_start_motion((Fighter *)p, 1, -91);
        p->f71a8 = p->f71a9 = 1;
        p->phase++;
    } else if (p->vel.y < 0.0f && pl_landed((Fighter *)p, 0.0f)) {
        pl_change_state((Fighter *)p, 6, 0);
        p->phase++;
        p->phase++;
        p->phase++;
    }
}

void pl_jack_mode12_phase2(Pl_3 *p)
{
    if (pl_step_motion((Fighter *)p)) {
        pl_start_motion((Fighter *)p, 1, -90);
        p->f71a8 = p->f71a9 = 1;
        p->vel.x = -(math_cos_angle16(-p->rot.y + 0x14000) * 5.0f);
        p->vel.z = -(math_sin_angle16(-p->rot.y + 0x14000) * 5.0f);
        p->vel.y = 20.0f;
        p->acc.y = -1.0f;
        p->acc.x = p->acc.z = 0.0f;
        p->phase++;
    }
}

void pl_jack_mode12_phase3(Pl_3 *p)
{
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
    pl_step_motion((Fighter *)p);
    if (p->vel.y < 0.0f && pl_landed((Fighter *)p, 0.0f)) {
        pl_change_state((Fighter *)p, 6, 0);
        p->phase++;
    }
}

void pl_jack_wait_anim_end_b(Pl_3 *p)
{
    if (pl_step_motion((Fighter *)p))
        pl_end_action_choose_state((Fighter *)p);
}

void pl_jack_mode12_update(Pl_3 *p)
{
    switch (p->phase) {
    case 0:
        pl_jack_mode12_jump_at_opponent(p);
        break;
    case 1:
        pl_jack_mode12_phase1(p);
        break;
    case 2:
        pl_jack_mode12_phase2(p);
        break;
    case 3:
        pl_jack_mode12_phase3(p);
        break;
    case 4:
        pl_jack_wait_anim_end_b(p);
        break;
    }
}

void pl_jack_stretch_combo_start(Pl_3 *p)
{
    p->f71bc = 2;
    pl_apply_motion_translation((Fighter *)p);
    if (pl_step_motion((Fighter *)p)) {
        pl_start_motion((Fighter *)p, 1, -99);
        p->f71a8 = p->f71a9 = 1;
        p->f710b = (p->f710b, 1);
        p->f710c = (p->f710c, 1);
        p->rot.y = (unsigned short)(p->rot.y + 0x8000);
        pl_turn_to_opponent((Fighter *)p, 0x1555);
        p->rot.y = pl_angle_to_opponent((Fighter *)p);
        p->f7250 = p->f722c;
        if (p->f7250 <= 100.0f)
            p->f7250 = 100.0f;
        if (p->f7250 >= 500.0f)
            p->f7250 = 500.0f;
        p->f7250 = p->f7250 - (200.0f - p->f7250) / 4.0f;
        p->f7250 = p->f7250 / 20.0f;
        p->vel.x = math_cos_angle16(-p->rot.y + 0x14000) * 10.0f;
        p->vel.y = 0.0f;
        p->vel.z = math_sin_angle16(-p->rot.y + 0x14000) * 10.0f;
        p->acc.x = p->acc.y = p->acc.z = 0.0f;
        p->fec = 5;
        p->phase++;
    }
}

void pl_jack_stretch_combo_approach(Pl_3 *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
    if (--p->fec == 0) {
        p->fec = 3;
        p->phase++;
    }
}

void pl_jack_stretch_combo_stretch_a(Pl_3 *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
    p->mats[p->f71f1][11].scale.y += 1.0f;
    p->mats[p->f71f1][12].scale.z = 1.0f / p->mats[p->f71f1][11].scale.y;
    if (--p->fec == 0) {
        p->fec = 3;
        p->phase++;
    }
}

void pl_jack_stretch_combo_hold_a(Pl_3 *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
    if (--p->fec == 0) {
        p->fec = 3;
        p->phase++;
    }
}

void pl_jack_stretch_combo_retract_a(Pl_3 *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
    p->mats[p->f71f1][11].scale.y -= 0.59999996f;
    p->mats[p->f71f1][12].scale.z = 1.0f / p->mats[p->f71f1][11].scale.y;
    if (--p->fec == 0) {
        p->fec = 2;
        p->phase++;
    }
}
