/* @unit 0c094a58-0c094fb8 */
#include "game/game.h"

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
    signed char id; /* 0x0003 */
    signed char kind; /* 0x0004 */
    char p0005[0x8 - 0x5];
    signed char state; /* 0x0008 */
    signed char sub; /* 0x0009 */
    signed char step; /* 0x000A */
    signed char phase; /* 0x000B */
    signed char fc; /* 0x000C */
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
    short fee; /* 0x00EE */
    short ff0; /* 0x00F0 */
    short ff2; /* 0x00F2 */
    char p00f4[0xF8 - 0xF4];
    Hit *hit; /* 0x00F8 */
    char p00fc[0x106 - 0xFC];
    signed char f106; /* 0x0106 */
    signed char f107; /* 0x0107 */
    signed char f108; /* 0x0108 */
    char p0109[0x10B - 0x109];
    signed char f10b; /* 0x010B */
    char p010c[0x274 - 0x10C];
    float f274; /* 0x0274 */
    char p0278[0x27C - 0x278];
    signed char f27c; /* 0x027C */
    char p027d[0x2D4 - 0x27D];
    float ground; /* 0x02D4 */
    char p02d8[0x2D9 - 0x2D8];
    signed char f2d9; /* 0x02D9 */
    char p02da[0x2DC - 0x2DA];
    int held; /* 0x02DC */
    char p02e0[0x2E4 - 0x2E0];
    int pressed; /* 0x02E4 */
    char p02e8[0x2FC - 0x2E8];
    short f2fc; /* 0x02FC */
    unsigned short f2fe; /* 0x02FE */
    Mat mats[8][20]; /* 0x0300 */
    char p7100[0x7198 - 0x7100];
    unsigned short f7198; /* 0x7198 */
    char p719a[0x719C - 0x719A];
    signed char f719c; /* 0x719C */
    char p719d[0x719E - 0x719D];
    unsigned short motion_frame; /* 0x719E */
    char p71a0[0x71A4 - 0x71A0];
    signed char f71a4; /* 0x71A4 */
    unsigned char f71a5; /* 0x71A5 */
    char p71a6[0x71A8 - 0x71A6];
    signed char f71a8; /* 0x71A8 */
    signed char f71a9; /* 0x71A9 */
    char p71aa[0x71BA - 0x71AA];
    signed char state_id; /* 0x71BA */
    char p71bb[0x71BC - 0x71BB];
    signed char f71bc; /* 0x71BC */
    char p71bd[0x71D4 - 0x71BD];
    short f71d4; /* 0x71D4 */
    char p71d6[0x71E0 - 0x71D6];
    float f71e0; /* 0x71E0 */
    float f71e4; /* 0x71E4 */
    float f71e8; /* 0x71E8 */
    char p71ec[0x71ED - 0x71EC];
    signed char f71ed; /* 0x71ED */
    char p71ee[0x71EF - 0x71EE];
    signed char f71ef; /* 0x71EF */
    char p71f0[0x71F1 - 0x71F0];
    signed char form; /* 0x71F1 */
    char p71f2[0x7204 - 0x71F2];
    signed char f7204; /* 0x7204 */
    signed char f7205; /* 0x7205 */
    char p7206[0x720C - 0x7206];
    short f720c; /* 0x720C */
    char p720e[0x7214 - 0x720E];
    signed char f7214; /* 0x7214 */
    char p7215[0x7219 - 0x7215];
    signed char f7219; /* 0x7219 */
    char p721a[0x721B - 0x721A];
    signed char f721b; /* 0x721B */
    signed char f721c; /* 0x721C */
    char p721d[0x721E - 0x721D];
    signed char f721e; /* 0x721E */
    char p721f[0x7236 - 0x721F];
    signed char f7236; /* 0x7236 */
    char p7237[0x7243 - 0x7237];
    signed char f7243; /* 0x7243 */
    char p7244[0x7248 - 0x7244];
    int turn; /* 0x7248 */
    char p724c[0x7254 - 0x724C];
    float speed; /* 0x7254 */
    char p7258[0x729C - 0x7258];
    float f729c; /* 0x729C */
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
#define NORM16(a)        \
    if (a & 0x8000) {    \
        a |= 0xFFFF0000; \
    }

void pl_state_fall_update(Pl *pl)
{
    pl_apply_gravity(pl);
    pl_apply_velocity(pl);
    pl_step_motion(pl);
    if (pl->vel.y < 0.0f && pl_landed(pl, 0.0f)) {
        pl_change_state(pl, 6, 0);
    }
}

void pl_state15_update(Pl *pl)
{
    pl->f106 = 1;
    if (pl_no_ground(pl)) {
        pl->pos.y += pl->vel.y;
        pl->vel.y += pl->acc.y;
    } else {
        pl->vel.y = 0.0f;
    }
    if (pl->f71d4 >= 0 && --pl->timer <= 0) {
        pl_change_state(pl, 16, 0);
        return;
    }
    pl_step_motion(pl);
}

void pl_state16_turn_and_wait(Pl *pl)
{
    int a;

    if (pl->timer <= 16) {
        a = (pl->rot.y - pl_angle_to_opponent(pl)) & 0xFFFF;
        NORM16(a)
        if (a <= -1820 || a >= 1820) {
            if (a < 0) {
                pl->rot.y += 1820;
            } else {
                pl->rot.y -= 1820;
            }
            pl->rot.y &= 0xFFFF;
        }
    }
    if (!pl->fee && pl_step_motion(pl)) {
        pl_start_motion(pl, 0, 0);
        pl->f71a8 = 0;
        pl->f71a9 = pl->timer;
        pl->fee = 1;
    }
    if (--pl->timer <= 0 || (pl->pressed & 4)) {
        if (pl->f7214) {
            pl->f71bc = 0;
            pl_end_action_choose_state(pl);
        } else {
            pl_change_state(pl, 13, 0);
        }
    }
}

signed char pl_state16_walk_step(Pl *pl)
{
    float speed;
    int a;

    if (hit_probe_step_max(pl, 60.0f, &pl->speed) == 2) {
        if (--pl->f7243 == 0) {
            pl->pos.y += pl->speed;
            pl->f7243 = 4;
        }
    } else {
        pl->f7243 = 4;
    }
    if ((pl->held & 0xF0) || pl->fee) {
        if (pl->fee == 0) {
            a = pl_stick_dir_angle(pl) + g_cam_yaw16;
            a = (a - pl->rot.y) & 0xFFFF;
            NORM16(a)
            if (a <= -1456) {
                pl->rot.y -= 1456;
            } else if (a >= 1456) {
                pl->rot.y += 1456;
            } else {
                pl->rot.y += a / 2;
            }
            pl->rot.y &= 0xFFFF;
        }
        if (pl->phase == 0) {
            speed = 12.0f;
        } else {
            speed = 8.0f;
        }
        pl->vel.x = math_cos_angle16(0x14000 - pl->rot.y) * speed;
        pl->vel.z = math_sin_angle16(0x14000 - pl->rot.y) * speed;
        pl_apply_velocity(pl);
        pl->ff0 = 4;
    } else {
        if (--pl->ff0 <= 0) {
            pl_start_motion(pl, 2, 159);
            pl->f71a8 = pl->f71a9 = 1;
            pl->phase = 2;
            return 1;
        }
    }
    if (pl->fee) {
        pl->fee--;
    }
    return 0;
}

void pl_state16_phase0(Pl *pl)
{
    if (!pl_state16_walk_step(pl) && pl_step_motion(pl)) {
        pl_start_motion(pl, 2, 158);
        pl->phase++;
    }
}

void pl_state16_phase1(Pl *pl)
{
    if (!pl_state16_walk_step(pl)) {
        pl_step_motion(pl);
        if (--pl->timer == 0 || (pl->pressed & 0x600)) {
            pl_start_motion(pl, 2, 159);
            pl->f71a8 = pl->f71a9 = 1;
            pl->timer = 10;
            pl->phase++;
            return;
        }
        if (pl->pressed & 4) {
            pl_change_state(pl, 5, 0);
        }
    }
}

void pl_state16_phase2(Pl *pl)
{
    int a;

    if (pl->timer) {
        a = pl_angle_to_opponent(pl) - pl->rot.y;
        NORM16(a)
        a /= pl->timer;
        pl->rot.y = (pl->rot.y + a) & 0xFFFF;
        pl->timer--;
    }
    pl_apply_velocity(pl);
    if (pl_step_motion(pl)) {
        pl->f71bc = 0;
        pl_end_action_choose_state(pl);
    }
}

void pl_state16_phase_dispatch(Pl *pl)
{
    if (pl_check_dual_button_input(pl) && pl_try_dual_button_action(pl)) {
        return;
    }
    if (pl->f71bc != 2 && !(pl->f274 > 0.0f) && pl->f2d9 != 2) {
        pl->f71e8 += pl->f71e4;
        pl->pos.y += pl->f71e8;
        if (++pl->ff2 > 10) {
            pl_change_state(pl, 5, 6);
            return;
        }
    } else {
        pl->f71e8 = 0.0f;
        pl->ff2 = 0;
    }
    switch (pl->phase) {
    case 0:
        pl_state16_phase0(pl);
        break;
    case 1:
        pl_state16_phase1(pl);
        break;
    case 2:
        pl_state16_phase2(pl);
        break;
    }
}

void pl_state16_update(Pl *pl)
{
    pl->f106 = 1;
    pl->f720c = 5;
    switch (pl->step) {
    case 0:
        pl_state16_turn_and_wait(pl);
        break;
    case 1:
        pl_state16_phase_dispatch(pl);
        break;
    }
}
